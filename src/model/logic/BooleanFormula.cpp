#include "model/logic/BooleanFormula.hpp"

#include <algorithm>
#include <utility>

namespace cc::model {

BooleanFormula::BooleanFormula(std::vector<Clause> clauses)
    : clauses_(std::move(clauses)) {}

void BooleanFormula::addClause(Clause clause) {
  clauses_.push_back(std::move(clause));
}

std::set<std::size_t> BooleanFormula::getVariables() const {
  std::set<std::size_t> vars;
  for (const auto &clause : clauses_) {
    for (const auto &lit : clause.getLiterals()) {
      vars.insert(lit.getVariableIndex());
    }
  }
  return vars;
}

bool BooleanFormula::evaluate(const TruthAssignment &assignment) const {
  return std::all_of(clauses_.begin(), clauses_.end(),
                     [&assignment](const Clause &clause) {
                       return clause.evaluate(assignment);
                     });
}

std::string BooleanFormula::toString() const {
  if (clauses_.empty()) {
    return "⊤";
  }
  std::string result;
  for (std::size_t i = 0; i < clauses_.size(); ++i) {
    result += clauses_[i].toString();
    if (i + 1 < clauses_.size()) {
      result += " ∧ ";
    }
  }
  return result;
}

} // namespace cc::model
