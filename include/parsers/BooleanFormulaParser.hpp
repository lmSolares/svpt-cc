#pragma once

#include "model/logic/BooleanFormula.hpp"

#include <optional>
#include <string>
#include <string_view>

namespace cc::parsers {

struct FormulaParseResult {
  std::optional<model::BooleanFormula> formula;
  std::string errorMessage;
};

class BooleanFormulaParser {
public:
  [[nodiscard]] static FormulaParseResult parse(std::string_view input);
};

} // namespace cc::parsers
