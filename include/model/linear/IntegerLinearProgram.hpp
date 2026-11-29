#pragma once

#include "model/linear/LinearConstraint.hpp"

#include <cstddef>
#include <cstdint>
#include <vector>

namespace cc::model {

class IntegerLinearProgram {
public:
  IntegerLinearProgram(std::vector<double> objectiveCoefficients,
                       std::vector<LinearConstraint> constraints,
                       double thresholdB);

  [[nodiscard]] std::size_t variableCount() const noexcept {
    return objectiveCoefficients_.size();
  }
  [[nodiscard]] const std::vector<double> &
  getObjectiveCoefficients() const noexcept {
    return objectiveCoefficients_;
  }
  [[nodiscard]] const std::vector<LinearConstraint> &
  getConstraints() const noexcept {
    return constraints_;
  }
  [[nodiscard]] double getThresholdB() const noexcept { return thresholdB_; }

  void setThresholdB(double thresholdB) noexcept { thresholdB_ = thresholdB; }
  [[nodiscard]] double
  evaluateObjective(const std::vector<std::int64_t> &x) const;

private:
  std::vector<double> objectiveCoefficients_;
  std::vector<LinearConstraint> constraints_;
  double thresholdB_;
};

} // namespace cc::model
