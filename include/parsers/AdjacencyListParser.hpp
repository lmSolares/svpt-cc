#pragma once

#include "model/graph/Graph.hpp"

#include <optional>
#include <string>
#include <string_view>

namespace cc::parsers {

struct GraphParseResult {
  std::optional<model::Graph> graph;
  std::string errorMessage;
};

class AdjacencyListParser {
public:
  [[nodiscard]] static GraphParseResult parse(std::string_view input,
                                              bool directed,
                                              float canvasWidth = 560.0f,
                                              float canvasHeight = 320.0f);

  [[nodiscard]] static std::string serialize(const model::Graph &graph,
                                             bool includeWeights = false);
};

} // namespace cc::parsers
