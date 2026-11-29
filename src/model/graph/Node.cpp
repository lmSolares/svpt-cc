#include "model/graph/Node.hpp"

#include <utility>

namespace cc::model {

Node::Node(Id id, std::string label, Point2D position) noexcept
    : id_(id), label_(std::move(label)), position_(position) {}

void Node::setLabel(std::string label) { label_ = std::move(label); }

void Node::setPosition(Point2D position) noexcept { position_ = position; }

} // namespace cc::model
