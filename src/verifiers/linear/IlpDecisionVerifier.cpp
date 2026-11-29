#include "verifiers/linear/IlpDecisionVerifier.hpp"

#include <sstream>

namespace cc::verifiers {

model::VerificationResult
IlpDecisionVerifier::verify(const model::IntegerLinearProgram &ilp,
                            const IntegerVectorCertificate &x) const {
  std::vector<model::VerificationStep> steps;
  const std::string complexity = "O(m · n)";

  if (x.size() != ilp.variableCount()) {
    steps.push_back({1,
                     "Dimensión del vector x incompatible con n = " +
                         std::to_string(ilp.variableCount()) + ".",
                     false});
    return {false, "NO — Dimensión de certificado inválida.", complexity,
            steps};
  }

  bool nonNegative = true;
  for (std::size_t i = 0; i < x.size(); ++i) {
    if (x[i] < 0) {
      nonNegative = false;
    }
  }
  steps.push_back({1, "Verificar dominio entero no negativo: x ∈ (ℕ ∪ {0})ⁿ.",
                   nonNegative});
  if (!nonNegative) {
    return {false, "NO — Alguna coordenada de x es negativa.", complexity,
            steps};
  }

  bool feasible = true;
  const auto &constraints = ilp.getConstraints();
  for (std::size_t i = 0; i < constraints.size(); ++i) {
    const double lhs = constraints[i].evaluateLhs(x);
    const bool ok = constraints[i].isSatisfied(x);
    std::ostringstream oss;
    oss << "Restricción " << (i + 1) << " (" << constraints[i].toString()
        << "): " << lhs << " ≤ " << constraints[i].getUpperBound();
    steps.push_back({i + 2, oss.str(), ok});
    if (!ok) {
      feasible = false;
    }
  }

  if (!feasible) {
    return {false,
            "NO — El vector x viola al menos una restricción lineal Ax ≤ b.",
            complexity, steps};
  }

  const double z = ilp.evaluateObjective(x);
  const bool meetsThreshold = (z + 1e-9 >= ilp.getThresholdB());
  std::ostringstream objMsg;
  objMsg << "Función objetivo Z = cᵀx = " << z << " ≥ B ("
         << ilp.getThresholdB() << ").";
  steps.push_back({constraints.size() + 2, objMsg.str(), meetsThreshold});

  return {meetsThreshold,
          meetsThreshold ? "SÍ — Vector factible con valor objetivo Z ≥ B."
                         : "NO — Vector factible, pero Z < B.",
          complexity, steps};
}

} // namespace cc::verifiers
