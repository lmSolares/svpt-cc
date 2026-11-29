#pragma once

#include "model/graph/Node.hpp"

namespace cc::model {

class Edge {
public:
  Edge(Node::Id source, Node::Id target, double weight = 1.0,
       bool directed = false) noexcept;

  [[nodiscard]] Node::Id getSource() const noexcept { return source_; }
  [[nodiscard]] Node::Id getTarget() const noexcept { return target_; }
  [[nodiscard]] double getWeight() const noexcept { return weight_; }
  [[nodiscard]] bool isDirected() const noexcept { return directed_; }

  void setWeight(double weight) noexcept { weight_ = weight; }

  [[nodiscard]] bool connects(Node::Id u, Node::Id v) const noexcept;
  [[nodiscard]] bool operator==(const Edge &other) const noexcept;

private:
  Node::Id source_;
  Node::Id target_;
  double weight_;
  bool directed_;
};

} // namespace cc::model
