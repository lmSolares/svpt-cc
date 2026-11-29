#include "verifiers/graph/CliqueVerifier.hpp"

#include <unordered_set>

namespace cc::verifiers {

model::VerificationResult
CliqueVerifier::verify(const CliqueInstance &instance,
                       const VertexSubsetCertificate &certificate) const {
  std::vector<model::VerificationStep> steps;
  const std::string complexity = "O(K²)";

  std::unordered_set<model::Node::Id> uniqueVertices;
  for (const auto id : certificate) {
    if (!instance.graph.hasNode(id) || !uniqueVertices.insert(id).second) {
      steps.push_back(
          {1, "Verificar que V' ⊆ V tenga elementos distintos.", false});
      return {false, "NO — Vértices inválidos o duplicados en V'.", complexity,
              steps};
    }
  }

  const bool validCardinality = (uniqueVertices.size() == instance.k);
  steps.push_back({1,
                   "Verificar cardinalidad: |V'| = " +
                       std::to_string(uniqueVertices.size()) + " == K (" +
                       std::to_string(instance.k) + ").",
                   validCardinality});
  if (!validCardinality) {
    return {false, "NO — El tamaño del subconjunto V' no coincide con K.",
            complexity, steps};
  }

  std::size_t stepIdx = 2;
  for (std::size_t i = 0; i < certificate.size(); ++i) {
    for (std::size_t j = i + 1; j < certificate.size(); ++j) {
      const auto u = certificate[i];
      const auto v = certificate[j];
      const bool adjacent = instance.graph.hasEdge(u, v);
      steps.push_back({stepIdx++,
                       "Verificar adyacencia {v_" + std::to_string(u) + ", v_" +
                           std::to_string(v) + "} ∈ E.",
                       adjacent});
      if (!adjacent) {
        return {false, "NO — V' no es completamente conectado (falta arista).",
                complexity, steps};
      }
    }
  }

  return {true,
          "SÍ — V' es un clan de tamaño K = " + std::to_string(instance.k) +
              ".",
          complexity, steps};
}

} // namespace cc::verifiers
