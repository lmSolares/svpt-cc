#include "model/logic/Literal.hpp"

#include <stdexcept>

namespace cc::model {

Literal::Literal(std::size_t variableIndex, bool negated) noexcept
    : variableIndex_(variableIndex), negated_(negated) {}

bool Literal::evaluate(const TruthAssignment &assignment) const {
  const auto it = assignment.find(variableIndex_);
  if (it == assignment.end()) {
    throw std::out_of_range("Variable sin asignación de verdad");
  }
  return negated_ ? !it->second : it->second;
}

std::string Literal::toString() const {
  return (negated_ ? "¬x" : "x") + std::to_string(variableIndex_);
}

bool Literal::operator==(const Literal &other) const noexcept {
  return variableIndex_ == other.variableIndex_ && negated_ == other.negated_;
}

} // namespace cc::model
