#pragma once

#include "imgui.h"
#include "model/graph/Graph.hpp"

#include <optional>
#include <unordered_map>
#include <vector>

namespace cc::ui {

class GraphCanvas {
public:
  void
  render(model::Graph &graph, std::vector<model::Node::Id> &selectedSequence,
         std::unordered_map<model::Node::Id, std::size_t> *colorMap = nullptr,
         std::size_t maxColors = 3, bool showWeights = false,
         ImVec2 size = ImVec2(580.0f, 360.0f));

private:
  std::optional<model::Node::Id> draggedNode_;
};

} // namespace cc::ui
