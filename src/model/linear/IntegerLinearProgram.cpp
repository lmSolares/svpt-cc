#include "model/linear/IntegerLinearProgram.hpp"

#include <stdexcept>
#include <utility>

namespace cc::model {

IntegerLinearProgram::IntegerLinearProgram(
    std::vector<double> objectiveCoefficients,
    std::vector<LinearConstraint> constraints, double thresholdB)
    : objectiveCoefficients_(std::move(objectiveCoefficients)),
      constraints_(std::move(constraints)), thresholdB_(thresholdB) {}

double IntegerLinearProgram::evaluateObjective(
    const std::vector<std::int64_t> &x) const {
  if (x.size() != objectiveCoefficients_.size()) {
    throw std::invalid_argument(
        "Dimensión incompatible entre función objetivo y vector x");
  }
  double z = 0.0;
  for (std::size_t i = 0; i < objectiveCoefficients_.size(); ++i) {
    z += objectiveCoefficients_[i] * static_cast<double>(x[i]);
  }
  return z;
}

} // namespace cc::model
