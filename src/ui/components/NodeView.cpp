#include "ui/components/NodeView.hpp"

namespace cc::ui {

void NodeView::render(ImDrawList *drawList, ImVec2 canvasOrigin,
                      const model::Node &node, const NodeStyle &style) {
  const ImVec2 center(canvasOrigin.x + node.getPosition().x,
                      canvasOrigin.y + node.getPosition().y);

  drawList->AddCircleFilled(center, style.radius, style.fillColor, 32);
  drawList->AddCircle(center, style.radius, style.borderColor, 32, 2.2f);

  const auto &label = node.getLabel();
  const ImVec2 textSize = ImGui::CalcTextSize(label.c_str());
  drawList->AddText(
      ImVec2(center.x - textSize.x * 0.5f, center.y - textSize.y * 0.5f),
      style.textColor, label.c_str());
}

bool NodeView::hitTest(ImVec2 canvasOrigin, const model::Node &node,
                       ImVec2 mousePos, float radius) noexcept {
  const float cx = canvasOrigin.x + node.getPosition().x;
  const float cy = canvasOrigin.y + node.getPosition().y;
  const float dx = mousePos.x - cx;
  const float dy = mousePos.y - cy;
  return (dx * dx + dy * dy) <= (radius * radius);
}

} // namespace cc::ui
