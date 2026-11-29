#pragma once

#include "model/logic/Clause.hpp"

#include <cstddef>
#include <set>
#include <string>
#include <vector>

namespace cc::model {

class BooleanFormula {
public:
  BooleanFormula() = default;
  explicit BooleanFormula(std::vector<Clause> clauses);

  void addClause(Clause clause);
  [[nodiscard]] const std::vector<Clause> &getClauses() const noexcept {
    return clauses_;
  }
  [[nodiscard]] std::set<std::size_t> getVariables() const;

  [[nodiscard]] bool evaluate(const TruthAssignment &assignment) const;
  [[nodiscard]] std::string toString() const;

private:
  std::vector<Clause> clauses_;
};

} // namespace cc::model
