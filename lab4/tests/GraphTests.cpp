#include "TestSupport.h"

#include "graph/WirthGraph.h"

#include <array>
#include <random>
#include <sstream>
#include <string>
#include <type_traits>
#include <vector>

namespace {

using Graph = lab::WirthGraph<int>;
using Edge = std::pair<int, int>;

Graph example()
{
    Graph graph;
    for (int label : {10, 20, 30, 40}) {
        CHECK(graph.addVertex(label));
    }
    CHECK(graph.addEdge(20, 10));
    CHECK(graph.addEdge(10, 10));
    CHECK(graph.addEdge(10, 20));
    CHECK(graph.addEdge(30, 10));
    CHECK(graph.addEdge(40, 30));
    return graph;
}

void lookupAndDegrees()
{
    Graph graph;
    CHECK(graph.empty());
    CHECK(!graph.containsEdge(20, 10));
    graph = example();
    CHECK(!graph.addVertex(10));
    CHECK(!graph.addEdge(10, 10));
    CHECK(graph.vertexCount() == 4 && graph.edgeCount() == 5);
    CHECK(*graph.findVertex(40) == 40);
    CHECK(graph.findEdge(20, 10)->first == 20);
    CHECK(!graph.containsEdge(10, 30));
    CHECK(graph.inDegree(10) == 3 && graph.outDegree(10) == 2);
    CHECK(graph.degree(10) == 5);
    CHECK(graph.edgeDegree(10, 10) == 3);
    CHECK(graph.edgeDegree(10, 20) == 3);
    CHECK(graph.edgeDegree(30, 10) == 4);
}

template<class Value, class Range>
void checkWalk(const Range& range, std::vector<Value> expected)
{
    static_assert(std::is_same_v<typename std::iterator_traits<decltype(range.begin())>::iterator_category,
                                std::bidirectional_iterator_tag>);
    CHECK(std::vector<Value>(range.begin(), range.end()) == expected);
    CHECK(std::distance(range.begin(), range.end()) == static_cast<std::ptrdiff_t>(expected.size()));
    auto iterator = range.begin();
    CHECK(Value(*iterator++) == expected.front());
    CHECK(Value(*iterator--) == expected.at(1));
    CHECK(iterator == range.begin());
    std::reverse(expected.begin(), expected.end());
    CHECK(std::vector<Value>(range.rbegin(), range.rend()) == expected);
}

void iteratorVariants()
{
    auto graph = example();
    const auto& view = graph;
    const std::vector<Edge> edges{{20, 10}, {10, 10}, {10, 20}, {30, 10}, {40, 30}};
    const std::vector<Edge> incident(edges.begin(), edges.end() - 1);
    checkWalk<int>(graph.vertices(), {10, 20, 30, 40});
    checkWalk<int>(view.vertices(), {10, 20, 30, 40});
    checkWalk<Edge>(graph.edges(), edges);
    checkWalk<Edge>(view.edges(), edges);
    checkWalk<Edge>(graph.incident(10), incident);
    checkWalk<Edge>(view.incident(10), incident);
    checkWalk<int>(graph.adjacent(10), {10, 20});
    checkWalk<int>(view.adjacent(10), {10, 20});
    CHECK(Graph::const_incident_iterator(graph.incident(10).begin()) == view.incident(10).begin());
    CHECK(Graph::const_adjacent_iterator(graph.adjacent(10).begin()) == view.adjacent(10).begin());
    // GraphIterator compares range identity before comparing the underlying positions.
    const auto endFromTwenty = graph.adjacent(20).end();
    const auto endFromTen = graph.adjacent(10).end();
    CHECK(endFromTwenty != endFromTen);
}

void erasingByIterator()
{
    auto graph = example();
    auto oldVertex = graph.vertices().begin();
    auto nextEdge = graph.eraseEdge(graph.edges().begin());
    CHECK(nextEdge->first == 10 && nextEdge->second == 10);
    CHECK(graph.inDegree(10) == 2 && graph.outDegree(20) == 0);
    expectException<lab::GraphError>([&] { graph.eraseVertex(oldVertex); });
    const auto nextVertex = graph.eraseVertex(graph.vertices().begin());
    CHECK(*nextVertex == 20 && graph.edgeCount() == 1);
    CHECK(graph.inDegree(30) == 1 && graph.outDegree(30) == 0);
    const auto afterLast = graph.eraseEdge(graph.edges().begin());
    CHECK(afterLast == graph.edges().end());
    graph.removeVertex(30);
    CHECK(graph.vertexCount() == 2 && graph.edgeCount() == 0);
}

void copyAndComparison()
{
    auto graph = example();
    Graph copy(graph);
    Graph shuffled;
    for (int vertex : {40, 30, 20, 10}) shuffled.addVertex(vertex);
    for (const auto& arc : std::array<Edge, 5>{{{40, 30}, {30, 10}, {10, 20}, {10, 10}, {20, 10}}}) {
        shuffled.addEdge(arc.first, arc.second);
    }
    CHECK(copy == graph && graph == shuffled);
    CHECK(copy <= graph && copy >= graph && !(copy < graph) && !(copy > graph));
    shuffled.removeEdge(40, 30);
    CHECK(shuffled != graph);
    CHECK(shuffled < graph && graph > shuffled);
    CHECK(!(shuffled >= graph) && !(graph <= shuffled));
    const auto* sameObject = &copy;
    copy = *sameObject;
    graph.clear();
    CHECK(graph.empty() && graph.vertices().rbegin() == graph.vertices().rend());
    CHECK(copy.containsEdge(20, 10) && copy.vertexCount() == 4);
    graph = copy;
    copy.removeVertex(10);
    CHECK(graph.containsEdge(10, 10));
}

void invalidOperations()
{
    using lab::GraphError;
    auto graph = example();
    auto foreign = example();
    Graph::vertex_iterator unbound;
    CHECK(unbound == Graph::vertex_iterator{});
    CHECK(unbound != graph.vertices().end());
    expectException<GraphError>([&] { (void)*unbound; });
    expectException<GraphError>([&] { graph.addEdge(100, 10); });
    expectException<GraphError>([&] { graph.addEdge(10, 100); });
    expectException<GraphError>([&] { graph.edgeDegree(10, 30); });
    expectException<GraphError>([&] { graph.incident(100); });
    expectException<GraphError>([&] { graph.adjacent(100); });
    expectException<GraphError>([&] { graph.removeVertex(100); });
    expectException<GraphError>([&] { graph.removeEdge(20, 40); });
    expectException<GraphError>([&] { graph.eraseEdge(foreign.edges().begin()); });
    expectException<GraphError>([&] { graph.eraseVertex(foreign.vertices().begin()); });
    expectException<GraphError>([&] { (void)*graph.vertices().end(); });
    expectException<GraphError>([&] { auto end = graph.vertices().end(); ++end; });
    expectException<GraphError>([&] { auto start = graph.vertices().begin(); --start; });
}

void genericLabels()
{
    lab::WirthGraph<std::string> graph;
    graph.addVertex("North");
    graph.addVertex("South");
    graph.addEdge("South", "North");
    std::ostringstream out;
    out << graph;
    CHECK(out.str() == "Vertices: North South\nArcs: South->North");
    CHECK(*graph.adjacent("South").begin() == "North");
}

constexpr unsigned modelSize = 7;
using Matrix = std::array<std::array<bool, modelSize>, modelSize>;

void checkModel(const lab::WirthGraph<std::string>& graph, const Matrix& matrix)
{
    std::size_t edges = 0;
    for (unsigned from = 0; from < modelSize; ++from) {
        const auto source = std::to_string(from);
        std::size_t outgoing = 0;
        std::size_t incoming = 0;
        for (unsigned to = 0; to < modelSize; ++to) {
            CHECK(graph.containsEdge(source, std::to_string(to)) == matrix[from][to]);
            outgoing += matrix[from][to];
            incoming += matrix[to][from];
        }
        CHECK(graph.outDegree(source) == outgoing && graph.inDegree(source) == incoming);
        const auto incident = graph.incident(source);
        CHECK(static_cast<std::size_t>(std::distance(incident.begin(), incident.end()))
              == incoming + outgoing - matrix[from][from]);
        edges += outgoing;
    }
    CHECK(graph.edgeCount() == edges);
}

void compareWithMatrix()
{
    lab::WirthGraph<std::string> graph;
    Matrix matrix{};
    for (unsigned vertex = 0; vertex < modelSize; ++vertex) {
        graph.addVertex(std::to_string(vertex));
    }
    std::mt19937 engine(841);
    std::uniform_int_distribution<unsigned> endpoint(0, modelSize - 1);
    for (int step = 0; step < 600; ++step) {
        const auto from = endpoint(engine);
        const auto to = endpoint(engine);
        if (matrix[from][to]) graph.removeEdge(std::to_string(from), std::to_string(to));
        else graph.addEdge(std::to_string(from), std::to_string(to));
        matrix[from][to] = !matrix[from][to];
        checkModel(graph, matrix);
    }
}

} // namespace

int main()
{
    return runTestSuite([] {
        lookupAndDegrees();
        iteratorVariants();
        erasingByIterator();
        copyAndComparison();
        invalidOperations();
        genericLabels();
        compareWithMatrix();
    });
}
