#pragma once

#include "imgui.h"
#include "model/graph/Node.hpp"

namespace cc::ui {

struct NodeStyle {
  ImU32 fillColor{IM_COL32(45, 75, 120, 255)};
  ImU32 borderColor{IM_COL32(220, 230, 245, 255)};
  ImU32 textColor{IM_COL32(255, 255, 255, 255)};
  float radius{20.0f};
};

class NodeView {
public:
  static void render(ImDrawList *drawList, ImVec2 canvasOrigin,
                     const model::Node &node, const NodeStyle &style);

  [[nodiscard]] static bool hitTest(ImVec2 canvasOrigin,
                                    const model::Node &node, ImVec2 mousePos,
                                    float radius = 20.0f) noexcept;
};

} // namespace cc::ui
