#pragma once

#include "model/graph/Edge.hpp"
#include "model/graph/Node.hpp"

#include <optional>
#include <unordered_map>
#include <vector>

namespace cc::model {

class Graph {
public:
  explicit Graph(bool directed = false) noexcept;

  [[nodiscard]] bool isDirected() const noexcept { return directed_; }
  [[nodiscard]] std::size_t nodeCount() const noexcept { return nodes_.size(); }
  [[nodiscard]] std::size_t edgeCount() const noexcept { return edges_.size(); }

  bool addNode(const Node &node);
  bool addEdge(Node::Id source, Node::Id target, double weight = 1.0);
  bool removeNode(Node::Id id);
  bool removeEdge(Node::Id source, Node::Id target);

  [[nodiscard]] bool hasNode(Node::Id id) const noexcept;
  [[nodiscard]] bool hasEdge(Node::Id source, Node::Id target) const noexcept;
  [[nodiscard]] std::optional<double>
  getEdgeWeight(Node::Id source, Node::Id target) const noexcept;

  [[nodiscard]] std::optional<Node> getNode(Node::Id id) const;
  [[nodiscard]] Node *getMutableNode(Node::Id id) noexcept;
  [[nodiscard]] std::vector<Node> getAllNodes() const;
  [[nodiscard]] const std::vector<Edge> &getAllEdges() const noexcept {
    return edges_;
  }

  [[nodiscard]] std::vector<Node::Id> getNeighbors(Node::Id id) const;
  [[nodiscard]] std::size_t getDegree(Node::Id id) const;
  [[nodiscard]] Graph complement() const;

private:
  bool directed_;
  std::unordered_map<Node::Id, Node> nodes_;
  std::vector<Edge> edges_;
};

} // namespace cc::model
