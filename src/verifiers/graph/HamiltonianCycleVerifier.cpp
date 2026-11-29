#include "verifiers/graph/HamiltonianCycleVerifier.hpp"

#include <unordered_set>

namespace cc::verifiers {

model::VerificationResult HamiltonianCycleVerifier::verify(
    const model::Graph &graph,
    const PermutationCertificate &certificate) const {
  std::vector<model::VerificationStep> steps;
  const std::string complexity = "O(|V|)";
  const std::size_t n = graph.nodeCount();

  const bool validSize = (n >= 3 && certificate.size() == n);
  steps.push_back({1,
                   "Verificar longitud |c| = |V| = " + std::to_string(n) +
                       " (con |V| ≥ 3).",
                   validSize});
  if (!validSize) {
    return {false, "NO — El certificado no contiene exactamente |V| vértices.",
            complexity, steps};
  }

  std::unordered_set<model::Node::Id> seen;
  for (const auto id : certificate) {
    if (!graph.hasNode(id) || !seen.insert(id).second) {
      steps.push_back({2,
                       "Verificar que c sea una permutación sin vértices "
                       "repetidos ni inválidos.",
                       false});
      return {false, "NO — El certificado no es una permutación válida de V.",
              complexity, steps};
    }
  }
  steps.push_back({2,
                   "Permutación válida de los " + std::to_string(n) +
                       " vértices confirmada.",
                   true});

  for (std::size_t i = 0; i < n; ++i) {
    const auto u = certificate[i];
    const auto v = certificate[(i + 1) % n];
    const bool edgeExists = graph.hasEdge(u, v);
    steps.push_back({i + 3,
                     "Verificar arista {" + std::to_string(u) + ", " +
                         std::to_string(v) + "} ∈ E.",
                     edgeExists});
    if (!edgeExists) {
      return {false, "NO — Falta una arista en el ciclo propuesto.", complexity,
              steps};
    }
  }

  return {true, "SÍ — Ciclo Hamiltoniano válido verificado.", complexity,
          steps};
}

} // namespace cc::verifiers
