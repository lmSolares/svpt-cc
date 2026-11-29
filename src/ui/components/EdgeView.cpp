#include "ui/components/EdgeView.hpp"

#include <cmath>
#include <cstdio>

namespace cc::ui {

void EdgeView::render(ImDrawList *drawList, ImVec2 canvasOrigin,
                      const model::Node &source, const model::Node &target,
                      const model::Edge &edge, const EdgeStyle &style,
                      float nodeRadius) {
  const ImVec2 p1(canvasOrigin.x + source.getPosition().x,
                  canvasOrigin.y + source.getPosition().y);
  const ImVec2 p2(canvasOrigin.x + target.getPosition().x,
                  canvasOrigin.y + target.getPosition().y);

  const float dx = p2.x - p1.x;
  const float dy = p2.y - p1.y;
  const float len = std::hypot(dx, dy);
  if (len < 1e-3f) {
    return;
  }

  const float ux = dx / len;
  const float uy = dy / len;

  const ImVec2 start(p1.x + ux * nodeRadius, p1.y + uy * nodeRadius);
  const ImVec2 end(p2.x - ux * nodeRadius, p2.y - uy * nodeRadius);

  drawList->AddLine(start, end, style.lineColor, style.thickness);

  if (edge.isDirected()) {
    constexpr float arrowSize = 10.0f;
    const ImVec2 left(end.x - arrowSize * (ux * 0.866f - uy * 0.5f),
                      end.y - arrowSize * (uy * 0.866f + ux * 0.5f));
    const ImVec2 right(end.x - arrowSize * (ux * 0.866f + uy * 0.5f),
                       end.y - arrowSize * (uy * 0.866f - ux * 0.5f));
    drawList->AddTriangleFilled(end, left, right, style.lineColor);
  }

  if (style.showWeight) {
    char buf[32];
    std::snprintf(buf, sizeof(buf), "%.0f", edge.getWeight());
    const ImVec2 mid((start.x + end.x) * 0.5f - uy * 12.0f,
                     (start.y + end.y) * 0.5f + ux * 12.0f);
    drawList->AddText(mid, IM_COL32(255, 225, 130, 255), buf);
  }
}

} // namespace cc::ui
