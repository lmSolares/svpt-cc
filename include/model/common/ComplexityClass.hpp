#pragma once

#include <string_view>

namespace cc::model {

enum class ComplexityClass { P, NPComplete, NPHard };

[[nodiscard]] constexpr std::string_view
toString(ComplexityClass cls) noexcept {
  switch (cls) {
  case ComplexityClass::P:
    return "P (Tiempo Polinomial)";
  case ComplexityClass::NPComplete:
    return "NP-Completo";
  case ComplexityClass::NPHard:
    return "NP-Duro";
  }
  return "Desconocida";
}

} // namespace cc::model
