#pragma once

#include "model/common/ProblemDefinition.hpp"
#include "model/common/VerificationResult.hpp"
#include "model/graph/Graph.hpp"
#include "model/linear/IntegerLinearProgram.hpp"
#include "model/logic/BooleanFormula.hpp"
#include "ui/components/GraphCanvas.hpp"

#include <cstdint>
#include <unordered_map>
#include <vector>

namespace cc::ui {

class Application {
public:
  Application();
  void render();

private:
  void renderTheoryPanel(const model::ProblemDefinition &def);
  void renderInteractiveWorkspace(std::size_t problemIndex);
  void renderVerifierPanel(const model::VerificationResult &result);

  std::vector<model::ProblemDefinition> definitions_;
  std::size_t selectedProblem_{0};

  GraphCanvas canvas_;
  model::Graph activeGraph_{false};
  std::vector<model::Node::Id> nodeCertificate_;
  std::unordered_map<model::Node::Id, std::size_t> colorCertificate_;
  int parameterK_{4};
  float parameterB_{27.0f};
  bool showComplementGraph_{false};

  model::BooleanFormula satFormula_;
  std::unordered_map<std::size_t, bool> satAssignment_;

  model::IntegerLinearProgram ilpProgram_;
  std::vector<std::int64_t> ilpVector_;
};

} // namespace cc::ui
