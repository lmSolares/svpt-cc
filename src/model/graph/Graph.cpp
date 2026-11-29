#include "model/graph/Graph.hpp"

#include <algorithm>
#include <stdexcept>

namespace cc::model {

Graph::Graph(bool directed) noexcept : directed_(directed) {}

bool Graph::addNode(const Node &node) {
  return nodes_.emplace(node.getId(), node).second;
}

bool Graph::addEdge(Node::Id source, Node::Id target, double weight) {
  if (!hasNode(source) || !hasNode(target) || hasEdge(source, target)) {
    return false;
  }
  edges_.emplace_back(source, target, weight, directed_);
  return true;
}

bool Graph::removeNode(Node::Id id) {
  if (nodes_.erase(id) == 0) {
    return false;
  }
  std::erase_if(edges_, [id](const Edge &edge) {
    return edge.getSource() == id || edge.getTarget() == id;
  });
  return true;
}

bool Graph::removeEdge(Node::Id source, Node::Id target) {
  const auto erased = std::erase_if(edges_, [source, target](const Edge &edge) {
    return edge.connects(source, target);
  });
  return erased > 0;
}

bool Graph::hasNode(Node::Id id) const noexcept { return nodes_.contains(id); }

bool Graph::hasEdge(Node::Id source, Node::Id target) const noexcept {
  return std::any_of(edges_.begin(), edges_.end(),
                     [source, target](const Edge &edge) {
                       return edge.connects(source, target);
                     });
}

std::optional<double> Graph::getEdgeWeight(Node::Id source,
                                           Node::Id target) const noexcept {
  const auto it = std::find_if(edges_.begin(), edges_.end(),
                               [source, target](const Edge &edge) {
                                 return edge.connects(source, target);
                               });
  if (it == edges_.end()) {
    return std::nullopt;
  }
  return it->getWeight();
}

std::optional<Node> Graph::getNode(Node::Id id) const {
  const auto it = nodes_.find(id);
  if (it == nodes_.end()) {
    return std::nullopt;
  }
  return it->second;
}

Node *Graph::getMutableNode(Node::Id id) noexcept {
  const auto it = nodes_.find(id);
  return it != nodes_.end() ? &it->second : nullptr;
}

std::vector<Node> Graph::getAllNodes() const {
  std::vector<Node> result;
  result.reserve(nodes_.size());
  for (const auto &[_, node] : nodes_) {
    result.push_back(node);
  }
  std::sort(result.begin(), result.end());
  return result;
}

std::vector<Node::Id> Graph::getNeighbors(Node::Id id) const {
  std::vector<Node::Id> neighbors;
  if (!hasNode(id)) {
    return neighbors;
  }
  for (const auto &edge : edges_) {
    if (edge.getSource() == id) {
      neighbors.push_back(edge.getTarget());
    } else if (!directed_ && edge.getTarget() == id) {
      neighbors.push_back(edge.getSource());
    }
  }
  return neighbors;
}

std::size_t Graph::getDegree(Node::Id id) const {
  if (!hasNode(id)) {
    return 0;
  }
  std::size_t degree = 0;
  for (const auto &edge : edges_) {
    if (edge.getSource() == id) {
      ++degree;
    }
    if (!directed_ && edge.getTarget() == id) {
      ++degree;
    }
  }
  return degree;
}

Graph Graph::complement() const {
  Graph comp(directed_);
  const auto allNodes = getAllNodes();
  for (const auto &node : allNodes) {
    comp.addNode(node);
  }
  for (std::size_t i = 0; i < allNodes.size(); ++i) {
    for (std::size_t j = 0; j < allNodes.size(); ++j) {
      const auto u = allNodes[i].getId();
      const auto v = allNodes[j].getId();
      if (u == v) {
        continue;
      }
      if (!directed_ && v < u) {
        continue;
      }
      if (!hasEdge(u, v)) {
        comp.addEdge(u, v, 1.0);
      }
    }
  }
  return comp;
}

} // namespace cc::model
