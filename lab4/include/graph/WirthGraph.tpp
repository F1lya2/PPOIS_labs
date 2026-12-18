namespace lab {

template<class T>
WirthGraph<T>::WirthGraph(const WirthGraph& other)
{
    std::unordered_map<const Leader*, Leader*> copies;
    copies.reserve(other.vertexCount());
    for (const Leader& original : other.leaders_) {
        copies.emplace(&original, &leaders_.emplace_back(original.label));
    }
    for (const Arc& arc : other.arcs_) {
        connect(*copies.at(&arc.source), *copies.at(&arc.target));
    }
}

template<class T>
auto WirthGraph<T>::operator=(const WirthGraph& other) -> WirthGraph&
{
    if (this != &other) {
        WirthGraph copy(other);
        leaders_.swap(copy.leaders_);
        arcs_.swap(copy.arcs_);
        ++revision_;
    }
    return *this;
}

template<class T>
void WirthGraph<T>::clear() noexcept
{
    arcs_.clear();
    leaders_.clear();
    ++revision_;
}

template<class T>
bool WirthGraph<T>::containsEdge(const T& source, const T& target) const
{
    return findEdge(source, target) != edges().end();
}

template<class T>
bool WirthGraph<T>::addVertex(const T& label)
{
    if (containsVertex(label)) {
        return false;
    }
    leaders_.emplace_back(label);
    ++revision_;
    return true;
}

template<class T>
bool WirthGraph<T>::addEdge(const T& source, const T& target)
{
    auto& from = requireLeader(leaders_, source);
    auto& to = requireLeader(leaders_, target);
    if (findArc(from, target)) {
        return false;
    }
    connect(from, to);
    ++revision_;
    return true;
}

template<class T>
auto WirthGraph<T>::eraseVertex(const const_vertex_iterator& where) -> vertex_iterator
{
    const auto current = where.positionIn(leaders_);
    while (!current->incident.empty()) {
        disconnect(*current->incident.front());
    }
    const auto next = leaders_.erase(current);
    ++revision_;
    return vertex_iterator(leaders_, next, revision_);
}

template<class T>
auto WirthGraph<T>::eraseEdge(const const_edge_iterator& where) -> edge_iterator
{
    const auto current = where.positionIn(arcs_);
    const auto next = std::next(current);
    disconnect(*current);
    ++revision_;
    return edge_iterator(arcs_, next, revision_);
}

template<class T>
auto WirthGraph<T>::edgeDegree(const T& source, const T& target) const -> size_type
{
    const auto& from = requireLeader(leaders_, source);
    const auto* selected = findArc(from, target);
    if (!selected) {
        throw GraphError("Arc is absent");
    }
    if (&from == &selected->target) {
        return from.incident.size() - 1;
    }
    const auto& incident = selected->target.incident;
    return from.incident.size() - 1 + std::count_if(incident.begin(), incident.end(),
        [&](const Arc* arc) { return &arc->source != &from && &arc->target != &from; });
}

template<class T>
auto WirthGraph<T>::canonical() const
{
    const auto labels = vertices();
    const auto arcs = edges();
    std::set<T> vertexSet(labels.begin(), labels.end());
    std::set<std::pair<T, T>> edgeSet(arcs.begin(), arcs.end());
    return std::make_pair(std::move(vertexSet), std::move(edgeSet));
}

} // namespace lab
