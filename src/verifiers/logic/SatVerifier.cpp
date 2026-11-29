#include "verifiers/logic/SatVerifier.hpp"

namespace cc::verifiers {

model::VerificationResult
SatVerifier::verify(const model::BooleanFormula &formula,
                    const model::TruthAssignment &assignment) const {
  std::vector<model::VerificationStep> steps;
  const std::string complexity = "O(|φ|)";

  for (const auto varIdx : formula.getVariables()) {
    if (!assignment.contains(varIdx)) {
      steps.push_back(
          {1, "Falta valor de verdad para x_" + std::to_string(varIdx) + ".",
           false});
      return {false, "NO — Asignación de verdad incompleta.", complexity,
              steps};
    }
  }

  const auto &clauses = formula.getClauses();
  bool allSatisfied = true;

  for (std::size_t i = 0; i < clauses.size(); ++i) {
    const bool sat = clauses[i].evaluate(assignment);
    steps.push_back({i + 1,
                     "Cláusula C_" + std::to_string(i + 1) + " " +
                         clauses[i].toString() + " → " +
                         (sat ? "Verdadero (1)" : "Falso (0)"),
                     sat});
    if (!sat) {
      allSatisfied = false;
    }
  }

  return {allSatisfied,
          allSatisfied ? "SÍ — La asignación τ satisface φ."
                       : "NO — Al menos una cláusula se evalúa a Falso bajo τ.",
          complexity, steps};
}

} // namespace cc::verifiers
