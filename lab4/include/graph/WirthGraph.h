#pragma once

#include "graph/GraphIterator.h"

#include <algorithm>
#include <cstddef>
#include <list>
#include <ostream>
#include <set>
#include <unordered_map>
#include <utility>

namespace lab {

/** @brief Directed graph with linked leaders and per-leader trailer chains.
 *  @details A shared arc record links its leaders. The incident chain extends
 *  the successor chain to support walks across incoming and outgoing arcs.
 */
template<class T>
class WirthGraph {
public:
    using value_type = T;
    using size_type = std::size_t;
    using edge_type = std::pair<const T&, const T&>;

private:
    struct Arc;
    using ArcList = std::list<Arc>;
    using Links = std::list<const Arc*>;

    struct Leader {
        explicit Leader(const T& value) : label(value) {}
        T label;
        Links successors;
        Links incident;
        size_type incoming{};
    };
    using Leaders = std::list<Leader>;

    struct Arc {
        Arc(Leader& from, Leader& to) : source(from), target(to), ends(from.label, to.label) {}
        Leader& source;
        Leader& target;
        edge_type ends;
        typename ArcList::iterator position{};
    };

    struct VertexProjection {
        using value_type = T;
        const T& operator()(const Leader& leader) const { return leader.label; }
    };
    struct EdgeProjection {
        using value_type = edge_type;
        const edge_type& operator()(const Arc& arc) const { return arc.ends; }
    };
    struct IncidentProjection {
        using value_type = edge_type;
        const edge_type& operator()(const Arc* arc) const { return arc->ends; }
    };
    struct AdjacentProjection {
        using value_type = T;
        const T& operator()(const Arc* arc) const { return arc->target.label; }
    };

    template<class Iterator>
    using Reverse = std::reverse_iterator<Iterator>;

    template<class Iterator>
    class Range {
    public:
        explicit Range(Iterator first, Iterator last) : first_(first), last_(last) {}
        Iterator begin() const { return first_; }
        Iterator end() const { return last_; }
        Reverse<Iterator> rbegin() const { return Reverse<Iterator>(last_); }
        Reverse<Iterator> rend() const { return Reverse<Iterator>(first_); }

    private:
        Iterator first_;
        Iterator last_;
    };

public:
    using vertex_iterator = detail::GraphIterator<Leaders, VertexProjection, false>;
    using const_vertex_iterator = detail::GraphIterator<Leaders, VertexProjection, true>;
    using edge_iterator = detail::GraphIterator<ArcList, EdgeProjection, false>;
    using const_edge_iterator = detail::GraphIterator<ArcList, EdgeProjection, true>;
    using incident_iterator = detail::GraphIterator<Links, IncidentProjection, false>;
    using const_incident_iterator = detail::GraphIterator<Links, IncidentProjection, true>;
    using adjacent_iterator = detail::GraphIterator<Links, AdjacentProjection, false>;
    using const_adjacent_iterator = detail::GraphIterator<Links, AdjacentProjection, true>;

    WirthGraph() = default;
    ~WirthGraph() = default;

    /** @brief Copy leaders and rebuild every arc against the new leaders. */
    WirthGraph(const WirthGraph& other);

    /** @brief Replace this graph with an independent copy. */
    WirthGraph& operator=(const WirthGraph& other);

    /** @brief Return whether the graph has zero vertices. */
    bool empty() const noexcept { return leaders_.empty(); }
    size_type vertexCount() const noexcept { return leaders_.size(); }
    size_type edgeCount() const noexcept { return arcs_.size(); }

    /** @brief Remove all vertices and arcs. */
    void clear() noexcept;

    /** @brief Obtain a read-only iterator to the label, or the vertex end. */
    const_vertex_iterator findVertex(const T& label) const;

    /** @brief Obtain an iterator to an ordered pair of labels, or the edge end. */
    const_edge_iterator findEdge(const T& source, const T& target) const;

    bool containsVertex(const T& label) const { return findVertex(label) != vertices().end(); }

    bool containsEdge(const T& source, const T& target) const;

    /** @brief Add a unique vertex. Return false if the label already exists. */
    bool addVertex(const T& label);

    /** @brief Add an ordered arc between existing vertices, allowing loops. */
    bool addEdge(const T& source, const T& target);

    /** @brief Remove a vertex and all incident arcs. */
    void removeVertex(const T& label) { eraseVertex(findVertex(label)); }

    /** @brief Remove one ordered arc. */
    void removeEdge(const T& source, const T& target) { eraseEdge(findEdge(source, target)); }

    /** @brief Erase a vertex and return an iterator to the following vertex. */
    vertex_iterator eraseVertex(const const_vertex_iterator& where);

    /** @brief Erase an arc and return an iterator to the following arc. */
    edge_iterator eraseEdge(const const_edge_iterator& where);

    size_type inDegree(const T& label) const { return requireLeader(leaders_, label).incoming; }
    size_type outDegree(const T& label) const { return requireLeader(leaders_, label).successors.size(); }

    /** @brief Return the total degree. A self-loop contributes twice. */
    size_type degree(const T& label) const { return inDegree(label) + outDegree(label); }

    /** @brief Count other arcs that share at least one endpoint with this arc. */
    size_type edgeDegree(const T& source, const T& target) const;

    /** @brief Return a bidirectional range of vertices in insertion order. */
    auto vertices() { return range<vertex_iterator>(leaders_); }
    auto vertices() const { return range<const_vertex_iterator>(leaders_); }

    /** @brief Return a bidirectional range of arcs in insertion order. */
    auto edges() { return range<edge_iterator>(arcs_); }
    auto edges() const { return range<const_edge_iterator>(arcs_); }

    /** @brief Return incoming and outgoing arcs, with one entry per loop. */
    auto incident(const T& label);

    auto incident(const T& label) const;

    /** @brief Return destinations of outgoing arcs in insertion order. */
    auto adjacent(const T& label);

    auto adjacent(const T& label) const;

    /** @brief Compare by vertex labels and ordered arcs regardless of insertion order. */
    bool operator==(const WirthGraph& other) const { return canonical() == other.canonical(); }
    bool operator!=(const WirthGraph& other) const { return !(*this == other); }
    bool operator<(const WirthGraph& other) const { return canonical() < other.canonical(); }
    bool operator>(const WirthGraph& other) const { return other < *this; }
    bool operator<=(const WirthGraph& other) const { return !(other < *this); }
    bool operator>=(const WirthGraph& other) const { return !(*this < other); }

    /** @brief Print the complete graph using its public iterator ranges. */
    friend std::ostream& operator<<(std::ostream& out, const WirthGraph& graph)
    {
        out << "Vertices:";
        const auto vertices = graph.vertices();
        std::for_each(vertices.begin(), vertices.end(),
            [&](const T& label) { out << ' ' << label; });
        out << "\nArcs:";
        const auto edges = graph.edges();
        std::for_each(edges.begin(), edges.end(),
            [&](const edge_type& edge) { out << ' ' << edge.first << "->" << edge.second; });
        return out;
    }

private:
    template<class List>
    static auto locate(List& list, const T& label);

    template<class List>
    static auto& requireLeader(List& list, const T& label);

    static const Arc* findArc(const Leader& from, const T& target);

    void connect(Leader& from, Leader& to);

    void disconnect(const Arc& arc);

    template<class Iterator, class List>
    auto range(const List& list) const;

    auto canonical() const;

    Leaders leaders_;
    ArcList arcs_;
    size_type revision_{};
};

} // namespace lab

#include "WirthGraphStorage.tpp"
#include "WirthGraphTraversal.tpp"
#include "WirthGraph.tpp"
