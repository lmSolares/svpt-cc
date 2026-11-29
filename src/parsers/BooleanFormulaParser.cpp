#include "parsers/BooleanFormulaParser.hpp"

#include <cctype>
#include <sstream>

namespace cc::parsers {

FormulaParseResult BooleanFormulaParser::parse(std::string_view input) {
  model::BooleanFormula formula;
  std::string normalized;
  normalized.reserve(input.size());

  for (std::size_t i = 0; i < input.size(); ++i) {
    const unsigned char ch = static_cast<unsigned char>(input[i]);
    if (input[i] == '^') {
      normalized.push_back('&');
    } else if (input[i] == 'v' || input[i] == 'V') {
      normalized.push_back('|');
    } else if (!std::isspace(ch) && input[i] != '(' && input[i] != ')') {
      normalized.push_back(input[i]);
    }
  }

  if (normalized.empty()) {
    return {std::nullopt, "La fórmula booleana está vacía."};
  }

  std::istringstream clauseStream(normalized);
  std::string clauseToken;
  std::size_t clauseIndex = 0;

  while (std::getline(clauseStream, clauseToken, '&')) {
    ++clauseIndex;
    if (clauseToken.empty()) {
      return {std::nullopt,
              "Cláusula " + std::to_string(clauseIndex) + " vacía."};
    }

    model::Clause clause;
    std::istringstream litStream(clauseToken);
    std::string litToken;

    while (std::getline(litStream, litToken, '|')) {
      if (litToken.empty()) {
        return {std::nullopt, "Literal vacío en cláusula " +
                                  std::to_string(clauseIndex) + "."};
      }

      std::size_t pos = 0;
      bool negated = false;
      while (pos < litToken.size() &&
             (litToken[pos] == '~' || litToken[pos] == '!' ||
              litToken[pos] == '-')) {
        negated = !negated;
        ++pos;
      }

      if (pos >= litToken.size() ||
          (litToken[pos] != 'x' && litToken[pos] != 'X')) {
        return {std::nullopt,
                "Se esperaba 'x<índice>' en literal '" + litToken + "'."};
      }
      ++pos;

      const std::string idxStr = litToken.substr(pos);
      if (idxStr.empty()) {
        return {std::nullopt,
                "Falta índice numérico en literal '" + litToken + "'."};
      }

      try {
        const std::size_t varIdx = std::stoul(idxStr);
        if (varIdx == 0) {
          return {std::nullopt, "Los índices de variables comienzan en x1."};
        }
        clause.addLiteral(model::Literal(varIdx, negated));
      } catch (...) {
        return {std::nullopt, "Índice inválido en literal '" + litToken + "'."};
      }
    }

    formula.addClause(std::move(clause));
  }

  return {std::move(formula), ""};
}

} // namespace cc::parsers
