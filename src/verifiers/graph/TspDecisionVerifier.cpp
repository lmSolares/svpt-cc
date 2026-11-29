#include "verifiers/graph/TspDecisionVerifier.hpp"

#include <sstream>
#include <unordered_set>

namespace cc::verifiers {

model::VerificationResult
TspDecisionVerifier::verify(const TspDecisionInstance &instance,
                            const TourCertificate &certificate) const {
  std::vector<model::VerificationStep> steps;
  const std::string complexity = "O(m)";
  const std::size_t m = instance.completeGraph.nodeCount();

  if (m < 2 || certificate.size() != m) {
    steps.push_back(
        {1,
         "Verificar permutación de las m = " + std::to_string(m) + " ciudades.",
         false});
    return {false, "NO — El recorrido debe visitar exactamente las m ciudades.",
            complexity, steps};
  }

  std::unordered_set<model::Node::Id> visited;
  for (const auto id : certificate) {
    if (!instance.completeGraph.hasNode(id) || !visited.insert(id).second) {
      steps.push_back(
          {1, "Ciudades duplicadas o inexistentes en la permutación.", false});
      return {false, "NO — Permutación inválida.", complexity, steps};
    }
  }
  steps.push_back({1,
                   "Permutación biyectiva de las " + std::to_string(m) +
                       " ciudades verificada.",
                   true});

  double totalDistance = 0.0;
  for (std::size_t i = 0; i < m; ++i) {
    const auto u = certificate[i];
    const auto v = certificate[(i + 1) % m];
    const auto weight = instance.completeGraph.getEdgeWeight(u, v);
    if (!weight.has_value()) {
      steps.push_back({i + 2,
                       "Tramo (" + std::to_string(u) + ", " +
                           std::to_string(v) + ") sin distancia definida.",
                       false});
      return {false, "NO — Falta arista entre ciudades.", complexity, steps};
    }
    totalDistance += *weight;
    std::ostringstream oss;
    oss << "Tramo c_" << u << " → c_" << v << ": d = " << *weight
        << " (Acumulado: " << totalDistance << ").";
    steps.push_back({i + 2, oss.str(), true});
  }

  const bool withinBudget = (totalDistance <= instance.budgetB + 1e-9);
  std::ostringstream budgetMsg;
  budgetMsg << "Costo total = " << totalDistance << " ≤ B (" << instance.budgetB
            << ").";
  steps.push_back({m + 2, budgetMsg.str(), withinBudget});

  return {withinBudget,
          withinBudget ? "SÍ — Recorrido válido dentro del presupuesto B."
                       : "NO — La distancia total excede el presupuesto B.",
          complexity, steps};
}

} // namespace cc::verifiers
