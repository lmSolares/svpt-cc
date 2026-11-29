#include "verifiers/graph/ColoringVerifier.hpp"

namespace cc::verifiers {

model::VerificationResult
ColoringVerifier::verify(const ColoringInstance &instance,
                         const ColoringCertificate &certificate) const {
  std::vector<model::VerificationStep> steps;
  const std::string complexity = "O(|V| + |E|)";

  for (const auto &node : instance.graph.getAllNodes()) {
    const auto it = certificate.find(node.getId());
    if (it == certificate.end() || it->second < 1 || it->second > instance.k) {
      steps.push_back({1,
                       "Vértice " + node.getLabel() +
                           " sin color válido en {1, ..., " +
                           std::to_string(instance.k) + "}.",
                       false});
      return {false,
              "NO — Asignación de colores incompleta o fuera de rango [1, K].",
              complexity, steps};
    }
  }
  steps.push_back(
      {1, "Dominio y codominio f: V → {1, ..., K} verificados.", true});

  std::size_t stepIdx = 2;
  for (const auto &edge : instance.graph.getAllEdges()) {
    const auto u = edge.getSource();
    const auto v = edge.getTarget();
    if (u == v) {
      steps.push_back({stepIdx++,
                       "Lazo detectado en vértice " + std::to_string(u) + ".",
                       false});
      return {false, "NO — Un vértice con lazo no es coloreable.", complexity,
              steps};
    }
    const auto colorU = certificate.at(u);
    const auto colorV = certificate.at(v);
    const bool proper = (colorU != colorV);
    steps.push_back(
        {stepIdx++,
         "Arista {" + std::to_string(u) + ", " + std::to_string(v) + "}: f(" +
             std::to_string(u) + ")=" + std::to_string(colorU) + " ≠ f(" +
             std::to_string(v) + ")=" + std::to_string(colorV) + ".",
         proper});
    if (!proper) {
      return {false, "NO — Conflicto de color entre vértices adyacentes.",
              complexity, steps};
    }
  }

  return {true,
          "SÍ — " + std::to_string(instance.k) + "-Coloración propia válida.",
          complexity, steps};
}

} // namespace cc::verifiers
