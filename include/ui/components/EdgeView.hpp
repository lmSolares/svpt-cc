#pragma once

#include "imgui.h"
#include "model/graph/Edge.hpp"
#include "model/graph/Node.hpp"

namespace cc::ui {

struct EdgeStyle {
  ImU32 lineColor{IM_COL32(150, 165, 185, 220)};
  float thickness{2.2f};
  bool showWeight{false};
};

class EdgeView {
public:
  static void render(ImDrawList *drawList, ImVec2 canvasOrigin,
                     const model::Node &source, const model::Node &target,
                     const model::Edge &edge, const EdgeStyle &style,
                     float nodeRadius = 20.0f);
};

} // namespace cc::ui
