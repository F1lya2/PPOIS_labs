namespace lab {

template<class T>
auto WirthGraph<T>::findVertex(const T& label) const -> const_vertex_iterator
{
    return const_vertex_iterator(leaders_, locate(leaders_, label), revision_);
}

template<class T>
auto WirthGraph<T>::findEdge(const T& source, const T& target) const -> const_edge_iterator
{
    const auto leader = locate(leaders_, source);
    if (leader != leaders_.end()) {
        if (const auto* arc = findArc(*leader, target)) {
            return const_edge_iterator(arcs_, arc->position, revision_);
        }
    }
    return edges().end();
}

template<class T>
auto WirthGraph<T>::incident(const T& label)
{
    return range<incident_iterator>(requireLeader(leaders_, label).incident);
}

template<class T>
auto WirthGraph<T>::incident(const T& label) const
{
    return range<const_incident_iterator>(requireLeader(leaders_, label).incident);
}

template<class T>
auto WirthGraph<T>::adjacent(const T& label)
{
    return range<adjacent_iterator>(requireLeader(leaders_, label).successors);
}

template<class T>
auto WirthGraph<T>::adjacent(const T& label) const
{
    return range<const_adjacent_iterator>(requireLeader(leaders_, label).successors);
}

template<class T>
template<class Iterator, class List>
auto WirthGraph<T>::range(const List& list) const
{
    return Range<Iterator>(Iterator(list, list.begin(), revision_), Iterator(list, list.end(), revision_));
}

} // namespace lab
