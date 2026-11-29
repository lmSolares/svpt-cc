#pragma once

#include <cstdint>
#include <string>
#include <vector>

namespace cc::model {

class LinearConstraint {
public:
  LinearConstraint(std::vector<double> coefficients, double upperBound);

  [[nodiscard]] const std::vector<double> &getCoefficients() const noexcept {
    return coefficients_;
  }
  [[nodiscard]] double getUpperBound() const noexcept { return upperBound_; }

  [[nodiscard]] double evaluateLhs(const std::vector<std::int64_t> &x) const;
  [[nodiscard]] bool isSatisfied(const std::vector<std::int64_t> &x) const;
  [[nodiscard]] std::string toString() const;

private:
  std::vector<double> coefficients_;
  double upperBound_;
};

} // namespace cc::model
