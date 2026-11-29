#pragma once

#include "model/logic/Literal.hpp"

#include <string>
#include <vector>

namespace cc::model {

class Clause {
public:
  Clause() = default;
  explicit Clause(std::vector<Literal> literals);

  void addLiteral(Literal literal);
  [[nodiscard]] const std::vector<Literal> &getLiterals() const noexcept {
    return literals_;
  }
  [[nodiscard]] bool isEmpty() const noexcept { return literals_.empty(); }

  [[nodiscard]] bool evaluate(const TruthAssignment &assignment) const;
  [[nodiscard]] std::string toString() const;

private:
  std::vector<Literal> literals_;
};

} // namespace cc::model
