#pragma once

#include "model/common/ComplexityClass.hpp"

#include <string>
#include <vector>

namespace cc::model {

struct ProblemDefinition {
  std::string id;
  std::string title;
  std::string inputDescription;
  std::string questionDescription;
  ComplexityClass complexityClass;
  std::string certificateDescription;
  std::string verifierComplexity;
  std::vector<std::string> references;
};

} // namespace cc::model
