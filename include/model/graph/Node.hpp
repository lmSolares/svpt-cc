#pragma once

#include <cstddef>
#include <functional>
#include <string>

namespace cc::model {

struct Point2D {
  float x{0.0f};
  float y{0.0f};
};

class Node {
public:
  using Id = std::size_t;

  Node(Id id, std::string label, Point2D position = {}) noexcept;

  [[nodiscard]] Id getId() const noexcept { return id_; }
  [[nodiscard]] const std::string &getLabel() const noexcept { return label_; }
  [[nodiscard]] Point2D getPosition() const noexcept { return position_; }

  void setLabel(std::string label);
  void setPosition(Point2D position) noexcept;

  [[nodiscard]] bool operator==(const Node &other) const noexcept {
    return id_ == other.id_;
  }
  [[nodiscard]] bool operator!=(const Node &other) const noexcept {
    return id_ != other.id_;
  }
  [[nodiscard]] bool operator<(const Node &other) const noexcept {
    return id_ < other.id_;
  }

private:
  Id id_;
  std::string label_;
  Point2D position_;
};

} // namespace cc::model

template <> struct std::hash<cc::model::Node> {
  std::size_t operator()(const cc::model::Node &node) const noexcept {
    return std::hash<cc::model::Node::Id>{}(node.getId());
  }
};
