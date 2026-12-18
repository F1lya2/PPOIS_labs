namespace lab {

template<class T>
template<class List>
auto WirthGraph<T>::locate(List& list, const T& label)
{
    return std::find_if(list.begin(), list.end(),
        [&](const Leader& leader) { return leader.label == label; });
}

template<class T>
template<class List>
auto& WirthGraph<T>::requireLeader(List& list, const T& label)
{
    const auto found = locate(list, label);
    if (found == list.end()) {
        throw GraphError("Vertex is absent");
    }
    return *found;
}

template<class T>
auto WirthGraph<T>::findArc(const Leader& from, const T& target) -> const Arc*
{
    const auto found = std::find_if(from.successors.begin(), from.successors.end(),
        [&](const Arc* arc) { return arc->target.label == target; });
    return found == from.successors.end() ? nullptr : *found;
}

template<class T>
void WirthGraph<T>::connect(Leader& from, Leader& to)
{
    // Stage all allocating operations before linking anything to the graph.
    ArcList pending;
    auto& arc = pending.emplace_back(from, to);
    Links successorLink{&arc};
    Links sourceLink{&arc};
    Links targetLink;
    if (&from != &to) {
        targetLink.push_back(&arc);
    }
    arc.position = pending.begin();
    arcs_.splice(arcs_.end(), pending);
    from.successors.splice(from.successors.end(), successorLink);
    from.incident.splice(from.incident.end(), sourceLink);
    to.incident.splice(to.incident.end(), targetLink);
    ++to.incoming;
}

template<class T>
void WirthGraph<T>::disconnect(const Arc& arc)
{
    arc.source.successors.remove(&arc);
    arc.source.incident.remove(&arc);
    if (&arc.source != &arc.target) {
        arc.target.incident.remove(&arc);
    }
    --arc.target.incoming;
    arcs_.erase(arc.position);
}

} // namespace lab
