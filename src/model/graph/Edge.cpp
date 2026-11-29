#include "model/graph/Edge.hpp"

namespace cc::model {

Edge::Edge(Node::Id source, Node::Id target, double weight,
           bool directed) noexcept
    : source_(source), target_(target), weight_(weight), directed_(directed) {}

bool Edge::connects(Node::Id u, Node::Id v) const noexcept {
  if (directed_) {
    return source_ == u && target_ == v;
  }
  return (source_ == u && target_ == v) || (source_ == v && target_ == u);
}

bool Edge::operator==(const Edge &other) const noexcept {
  if (directed_ != other.directed_) {
    return false;
  }
  if (directed_) {
    return source_ == other.source_ && target_ == other.target_;
  }
  return (source_ == other.source_ && target_ == other.target_) ||
         (source_ == other.source_ && target_ == other.target_);
}

} // namespace cc::model
