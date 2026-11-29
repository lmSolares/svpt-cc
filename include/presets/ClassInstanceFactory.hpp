#pragma once

#include "model/common/ProblemDefinition.hpp"
#include "model/graph/Graph.hpp"
#include "model/linear/IntegerLinearProgram.hpp"
#include "model/logic/BooleanFormula.hpp"
#include "verifiers/graph/CliqueVerifier.hpp"
#include "verifiers/graph/ColoringVerifier.hpp"
#include "verifiers/graph/ReachabilityVerifier.hpp"
#include "verifiers/graph/TspDecisionVerifier.hpp"

#include <vector>

namespace cc::presets {

class ClassInstanceFactory {
public:
  [[nodiscard]] static std::vector<model::ProblemDefinition>
  getAllDefinitions();

  [[nodiscard]] static verifiers::ReachabilityInstance
  createSlideReachability();
  [[nodiscard]] static verifiers::TspDecisionInstance createSlideTsp();
  [[nodiscard]] static model::Graph createSlide10VertexGraph();
  [[nodiscard]] static verifiers::CliqueInstance createSlideClique();
  [[nodiscard]] static verifiers::ColoringInstance createSlideColoring();
  [[nodiscard]] static model::BooleanFormula createSlideSat();
  [[nodiscard]] static model::IntegerLinearProgram createSlideIlp();
};

} // namespace cc::presets
