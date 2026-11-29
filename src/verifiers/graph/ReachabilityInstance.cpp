#include "verifiers/graph/ReachabilityVerifier.hpp"

namespace cc::verifiers {

model::VerificationResult
ReachabilityVerifier::verify(const ReachabilityInstance &instance,
                             const NodeSequenceCertificate &certificate) const {
  std::vector<model::VerificationStep> steps;
  const std::string complexity = "O(k) ≤ O(|V| + |E|)";

  if (certificate.empty()) {
    steps.push_back(
        {1, "El certificado está vacío; se requiere al menos (s).", false});
    return {false, "NO — Certificado vacío.", complexity, steps};
  }

  const bool startsAtS = (certificate.front() == instance.source);
  steps.push_back(
      {1,
       "Verificar origen: v_0 = s (" + std::to_string(instance.source) + ").",
       startsAtS});
  if (!startsAtS) {
    return {false, "NO — La ruta no inicia en s.", complexity, steps};
  }

  const bool endsAtT = (certificate.back() == instance.target);
  steps.push_back(
      {2,
       "Verificar destino: v_k = t (" + std::to_string(instance.target) + ").",
       endsAtT});
  if (!endsAtT) {
    return {false, "NO — La ruta no termina en t.", complexity, steps};
  }

  for (std::size_t i = 0; i + 1 < certificate.size(); ++i) {
    const auto u = certificate[i];
    const auto v = certificate[i + 1];
    const bool edgeExists = instance.graph.hasEdge(u, v);
    steps.push_back({i + 3,
                     "Verificar arista dirigida (" + std::to_string(u) + " → " +
                         std::to_string(v) + ") ∈ E.",
                     edgeExists});
    if (!edgeExists) {
      return {false, "NO — Transición inexistente en E.", complexity, steps};
    }
  }

  return {true, "SÍ — Ruta dirigida válida de s a t verificada.", complexity,
          steps};
}

} // namespace cc::verifiers
