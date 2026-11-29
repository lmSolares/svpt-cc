#include "model/linear/LinearConstraint.hpp"

#include <sstream>
#include <stdexcept>
#include <utility>

namespace cc::model {

LinearConstraint::LinearConstraint(std::vector<double> coefficients,
                                   double upperBound)
    : coefficients_(std::move(coefficients)), upperBound_(upperBound) {}

double LinearConstraint::evaluateLhs(const std::vector<std::int64_t> &x) const {
  if (x.size() != coefficients_.size()) {
    throw std::invalid_argument(
        "Dimensión incompatible entre restricción y vector x");
  }
  double sum = 0.0;
  for (std::size_t i = 0; i < coefficients_.size(); ++i) {
    sum += coefficients_[i] * static_cast<double>(x[i]);
  }
  return sum;
}

bool LinearConstraint::isSatisfied(const std::vector<std::int64_t> &x) const {
  return evaluateLhs(x) <= upperBound_ + 1e-9;
}

std::string LinearConstraint::toString() const {
  std::ostringstream oss;
  bool first = true;
  for (std::size_t i = 0; i < coefficients_.size(); ++i) {
    if (coefficients_[i] == 0.0) {
      continue;
    }
    if (!first && coefficients_[i] > 0.0) {
      oss << " + ";
    } else if (coefficients_[i] < 0.0) {
      oss << (first ? "-" : " - ");
    }
    const double absCoeff =
        coefficients_[i] < 0.0 ? -coefficients_[i] : coefficients_[i];
    if (absCoeff != 1.0) {
      oss << absCoeff;
    }
    oss << "x" << (i + 1);
    first = false;
  }
  oss << " ≤ " << upperBound_;
  return oss.str();
}

} // namespace cc::model
