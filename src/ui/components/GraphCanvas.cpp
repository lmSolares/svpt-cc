#include "ui/components/GraphCanvas.hpp"
#include "ui/components/EdgeView.hpp"
#include "ui/components/NodeView.hpp"

#include <algorithm>
#include <array>

namespace cc::ui {

namespace {

ImU32 colorPalette(std::size_t idx) {
  static constexpr std::array<ImU32, 6> kColors = {
      IM_COL32(220, 75, 75, 255),  IM_COL32(65, 175, 110, 255),
      IM_COL32(70, 135, 230, 255), IM_COL32(225, 175, 55, 255),
      IM_COL32(165, 90, 215, 255), IM_COL32(55, 195, 200, 255)};
  return kColors[(idx - 1) % kColors.size()];
}

bool isEdgeInSequence(const std::vector<model::Node::Id> &seq,
                      model::Node::Id u, model::Node::Id v, bool directed) {
  if (seq.size() < 2) {
    return false;
  }
  for (std::size_t i = 0; i + 1 < seq.size(); ++i) {
    if (seq[i] == u && seq[i + 1] == v) {
      return true;
    }
    if (!directed && seq[i] == v && seq[i + 1] == u) {
      return true;
    }
  }
  return false;
}

} // namespace

void GraphCanvas::render(
    model::Graph &graph, std::vector<model::Node::Id> &selectedSequence,
    std::unordered_map<model::Node::Id, std::size_t> *colorMap,
    std::size_t maxColors, bool showWeights, ImVec2 size) {
  const ImVec2 origin = ImGui::GetCursorScreenPos();
  ImDrawList *drawList = ImGui::GetWindowDrawList();

  drawList->AddRectFilled(origin, ImVec2(origin.x + size.x, origin.y + size.y),
                          IM_COL32(24, 28, 36, 255), 6.0f);
  drawList->AddRect(origin, ImVec2(origin.x + size.x, origin.y + size.y),
                    IM_COL32(70, 80, 95, 255), 6.0f);

  ImGui::InvisibleButton("##GraphCanvasArea", size);
  const bool hovered = ImGui::IsItemHovered();
  const ImVec2 mousePos = ImGui::GetIO().MousePos;

  const auto nodes = graph.getAllNodes();

  if (hovered && ImGui::IsMouseClicked(ImGuiMouseButton_Right)) {
    for (const auto &node : nodes) {
      if (NodeView::hitTest(origin, node, mousePos)) {
        draggedNode_ = node.getId();
        break;
      }
    }
  }
  if (draggedNode_.has_value()) {
    if (ImGui::IsMouseDown(ImGuiMouseButton_Right)) {
      if (auto *mutableNode = graph.getMutableNode(*draggedNode_)) {
        const float clampedX =
            std::clamp(mousePos.x - origin.x, 24.0f, size.x - 24.0f);
        const float clampedY =
            std::clamp(mousePos.y - origin.y, 24.0f, size.y - 24.0f);
        mutableNode->setPosition({clampedX, clampedY});
      }
    } else {
      draggedNode_.reset();
    }
  }

  if (hovered && ImGui::IsMouseClicked(ImGuiMouseButton_Left)) {
    for (const auto &node : nodes) {
      if (NodeView::hitTest(origin, node, mousePos)) {
        if (colorMap != nullptr) {
          auto &current = (*colorMap)[node.getId()];
          current = (current % std::max<std::size_t>(1, maxColors)) + 1;
        } else {
          selectedSequence.push_back(node.getId());
        }
        break;
      }
    }
  }

  for (const auto &edge : graph.getAllEdges()) {
    const auto src = graph.getNode(edge.getSource());
    const auto dst = graph.getNode(edge.getTarget());
    if (!src || !dst) {
      continue;
    }
    EdgeStyle style;
    style.showWeight = showWeights;
    if (isEdgeInSequence(selectedSequence, edge.getSource(), edge.getTarget(),
                         edge.isDirected())) {
      style.lineColor = IM_COL32(80, 220, 120, 255);
      style.thickness = 3.6f;
    }
    EdgeView::render(drawList, origin, *src, *dst, edge, style);
  }

  for (const auto &node : nodes) {
    NodeStyle style;
    if (colorMap != nullptr && colorMap->contains(node.getId()) &&
        (*colorMap)[node.getId()] > 0) {
      style.fillColor = colorPalette((*colorMap)[node.getId()]);
    } else if (std::find(selectedSequence.begin(), selectedSequence.end(),
                         node.getId()) != selectedSequence.end()) {
      style.fillColor = IM_COL32(55, 165, 95, 255);
      style.borderColor = IM_COL32(255, 235, 120, 255);
    }
    NodeView::render(drawList, origin, node, style);
  }
}

} // namespace cc::ui
