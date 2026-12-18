namespace lab::detail {

template<class List, class Projection, bool IsConst>
auto GraphIterator<List, Projection, IsConst>::operator*() const -> reference
{
    requireCurrent();
    if (position_ == list_->end()) {
        throw GraphError("Cannot dereference a past-the-end iterator");
    }
    return Projection{}(*position_);
}

template<class List, class Projection, bool IsConst>
auto GraphIterator<List, Projection, IsConst>::operator++() -> GraphIterator&
{
    requireCurrent();
    if (position_ == list_->end()) {
        throw GraphError("Cannot advance a past-the-end iterator");
    }
    ++position_;
    return *this;
}

template<class List, class Projection, bool IsConst>
auto GraphIterator<List, Projection, IsConst>::operator++(int) -> GraphIterator
{
    auto previous = *this;
    ++*this;
    return previous;
}

template<class List, class Projection, bool IsConst>
auto GraphIterator<List, Projection, IsConst>::operator--() -> GraphIterator&
{
    requireCurrent();
    if (position_ == list_->begin()) {
        throw GraphError("Cannot move before the first element");
    }
    --position_;
    return *this;
}

template<class List, class Projection, bool IsConst>
auto GraphIterator<List, Projection, IsConst>::operator--(int) -> GraphIterator
{
    auto previous = *this;
    --*this;
    return previous;
}

template<class List, class Projection, bool IsConst>
template<bool OtherConst>
bool GraphIterator<List, Projection, IsConst>::operator==(const GraphIterator<List, Projection, OtherConst>& other) const
{
    if (!revision_ || !other.revision_) {
        return revision_ == other.revision_;
    }
    requireCurrent();
    other.requireCurrent();
    return list_ == other.list_ && position_ == other.position_;
}

template<class List, class Projection, bool IsConst>
template<bool OtherConst>
bool GraphIterator<List, Projection, IsConst>::operator!=(const GraphIterator<List, Projection, OtherConst>& other) const
{
    return !(*this == other);
}

template<class List, class Projection, bool IsConst>
void GraphIterator<List, Projection, IsConst>::requireCurrent() const
{
    if (!revision_ || *revision_ != observedRevision_) {
        throw GraphError("Unbound or invalidated graph iterator");
    }
}

template<class List, class Projection, bool IsConst>
auto GraphIterator<List, Projection, IsConst>::positionIn(const List& list) const -> Position
{
    requireCurrent();
    if (list_ != &list || position_ == list.end()) {
        throw GraphError("Erase requires an element of this graph");
    }
    return position_;
}

} // namespace lab::detail
