#include "model/logic/Clause.hpp"

#include <algorithm>
#include <utility>

namespace cc::model {

Clause::Clause(std::vector<Literal> literals)
    : literals_(std::move(literals)) {}

void Clause::addLiteral(Literal literal) { literals_.push_back(literal); }

bool Clause::evaluate(const TruthAssignment &assignment) const {
  return std::any_of(
      literals_.begin(), literals_.end(),
      [&assignment](const Literal &lit) { return lit.evaluate(assignment); });
}

std::string Clause::toString() const {
  if (literals_.empty()) {
    return "()";
  }
  std::string result = "(";
  for (std::size_t i = 0; i < literals_.size(); ++i) {
    result += literals_[i].toString();
    if (i + 1 < literals_.size()) {
      result += " ∨ ";
    }
  }
  result += ")";
  return result;
}

} // namespace cc::model
