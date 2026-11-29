#include "verifiers/graph/EulerianCycleVerifier.hpp"

#include <algorithm>
#include <queue>
#include <set>
#include <unordered_set>

namespace cc::verifiers {

model::VerificationResult EulerianCycleVerifier::verify(
    const model::Graph &graph,
    const EulerianWalkCertificate &certificate) const {
  std::vector<model::VerificationStep> steps;
  const std::string complexity = "O(|E| log |E|)";
  const std::size_t m = graph.edgeCount();

  const bool validLength = (certificate.size() == m + 1);
  steps.push_back(
      {1,
       "Longitud del recorrido: |c| = " + std::to_string(certificate.size()) +
           " debe ser |E| + 1 = " + std::to_string(m + 1) + ".",
       validLength});
  if (!validLength) {
    return {false, "NO — El recorrido no cubre exactamente |E| aristas.",
            complexity, steps};
  }

  const bool isClosed = (certificate.front() == certificate.back());
  steps.push_back({2, "Verificar cierre del ciclo: v_0 = v_|E|.", isClosed});
  if (!isClosed) {
    return {false, "NO — El recorrido no es cerrado.", complexity, steps};
  }

  std::set<std::pair<model::Node::Id, model::Node::Id>> visitedEdges;
  for (std::size_t i = 0; i < m; ++i) {
    const auto u = certificate[i];
    const auto v = certificate[i + 1];
    if (!graph.hasEdge(u, v)) {
      steps.push_back({i + 3,
                       "Arista {" + std::to_string(u) + ", " +
                           std::to_string(v) + "} no existe en E.",
                       false});
      return {false, "NO — Se usó una arista inexistente.", complexity, steps};
    }
    const auto key = graph.isDirected()
                         ? std::make_pair(u, v)
                         : std::make_pair(std::min(u, v), std::max(u, v));
    if (!visitedEdges.insert(key).second) {
      steps.push_back({i + 3,
                       "Arista {" + std::to_string(u) + ", " +
                           std::to_string(v) + "} repetida.",
                       false});
      return {false, "NO — Una arista fue recorrida más de una vez.",
              complexity, steps};
    }
  }

  steps.push_back({m + 3,
                   "Todas las " + std::to_string(m) +
                       " aristas fueron recorridas exactamente una vez.",
                   true});
  return {true, "SÍ — Ciclo Euleriano válido.", complexity, steps};
}

model::VerificationResult
EulerianCycleVerifier::checkEulerTheorem(const model::Graph &graph) const {
  std::vector<model::VerificationStep> steps;
  const std::string complexity = "O(|V| + |E|)";
  const auto nodes = graph.getAllNodes();

  if (nodes.empty()) {
    return {true, "SÍ — Gráfica vacía trivialmente euleriana.", complexity,
            steps};
  }

  std::vector<model::Node::Id> oddVertices;
  for (const auto &node : nodes) {
    if (graph.getDegree(node.getId()) % 2 != 0) {
      oddVertices.push_back(node.getId());
    }
  }

  const bool allEven = oddVertices.empty();
  std::string degreeMsg = allEven
                              ? "Todos los vértices tienen grado par."
                              : "Vértices con grado impar detectados: " +
                                    std::to_string(oddVertices.size()) + ".";
  steps.push_back({1, degreeMsg, allEven});

  if (!allEven) {
    return {
        false,
        "NO — Por el Teorema de Euler (1736), existen vértices de grado impar.",
        complexity, steps};
  }

  std::unordered_set<model::Node::Id> visited;
  std::queue<model::Node::Id> q;
  q.push(nodes.front().getId());
  visited.insert(nodes.front().getId());

  while (!q.empty()) {
    const auto curr = q.front();
    q.pop();
    for (const auto next : graph.getNeighbors(curr)) {
      if (visited.insert(next).second) {
        q.push(next);
      }
    }
  }

  const bool connected = (visited.size() == nodes.size());
  steps.push_back({2,
                   "Verificar conexidad de G (" +
                       std::to_string(visited.size()) + "/" +
                       std::to_string(nodes.size()) + " alcanzados).",
                   connected});

  return {
      connected,
      connected
          ? "SÍ — G cumple las condiciones necesarias y suficientes de Euler."
          : "NO — G no es conexa.",
      complexity, steps};
}

} // namespace cc::verifiers
