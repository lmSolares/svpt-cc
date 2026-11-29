#pragma once

#include <cstddef>
#include <string>
#include <unordered_map>

namespace cc::model {

using TruthAssignment = std::unordered_map<std::size_t, bool>;

class Literal {
public:
  Literal(std::size_t variableIndex, bool negated = false) noexcept;

  [[nodiscard]] std::size_t getVariableIndex() const noexcept {
    return variableIndex_;
  }
  [[nodiscard]] bool isNegated() const noexcept { return negated_; }

  [[nodiscard]] bool evaluate(const TruthAssignment &assignment) const;
  [[nodiscard]] std::string toString() const;
  [[nodiscard]] bool operator==(const Literal &other) const noexcept;

private:
  std::size_t variableIndex_;
  bool negated_;
};

} // namespace cc::model
