#include "parsers/AdjacencyListParser.hpp"

#include <algorithm>
#include <cctype>
#include <cmath>
#include <numbers>
#include <sstream>
#include <unordered_map>
#include <vector>

namespace cc::parsers {

namespace {

std::string trim(std::string_view sv) {
  std::size_t start = 0;
  while (start < sv.size() &&
         std::isspace(static_cast<unsigned char>(sv[start]))) {
    ++start;
  }
  std::size_t end = sv.size();
  while (end > start && std::isspace(static_cast<unsigned char>(sv[end - 1]))) {
    --end;
  }
  return std::string(sv.substr(start, end - start));
}

struct RawEdge {
  std::string srcLabel;
  std::string dstLabel;
  double weight{1.0};
};

} // namespace

GraphParseResult AdjacencyListParser::parse(std::string_view input,
                                            bool directed, float canvasWidth,
                                            float canvasHeight) {
  std::vector<std::string> orderedLabels;
  std::unordered_map<std::string, model::Node::Id> labelToId;
  std::vector<RawEdge> rawEdges;

  auto registerLabel = [&](const std::string &label) -> model::Node::Id {
    const auto it = labelToId.find(label);
    if (it != labelToId.end()) {
      return it->second;
    }
    const model::Node::Id newId = orderedLabels.size() + 1;
    orderedLabels.push_back(label);
    labelToId.emplace(label, newId);
    return newId;
  };

  std::istringstream stream{std::string(input)};
  std::string line;
  std::size_t lineNumber = 0;

  while (std::getline(stream, line)) {
    ++lineNumber;
    const std::string cleanLine = trim(line);
    if (cleanLine.empty() || cleanLine.starts_with('#') ||
        cleanLine.starts_with("//")) {
      continue;
    }

    const auto colonPos = cleanLine.find(':');
    if (colonPos == std::string::npos) {
      return {std::nullopt, "Línea " + std::to_string(lineNumber) +
                                ": falta ':' después del vértice origen."};
    }

    const std::string srcLabel =
        trim(std::string_view(cleanLine).substr(0, colonPos));
    if (srcLabel.empty()) {
      return {std::nullopt, "Línea " + std::to_string(lineNumber) +
                                ": etiqueta de vértice origen vacía."};
    }
    registerLabel(srcLabel);

    const std::string neighborsPart =
        trim(std::string_view(cleanLine).substr(colonPos + 1));
    if (neighborsPart.empty()) {
      continue;
    }

    std::istringstream neighborStream(neighborsPart);
    std::string token;
    while (std::getline(neighborStream, token, ',')) {
      const std::string entry = trim(token);
      if (entry.empty()) {
        continue;
      }

      std::string dstLabel = entry;
      double weight = 1.0;

      const auto openParen = entry.find('(');
      if (openParen != std::string::npos) {
        const auto closeParen = entry.find(')', openParen);
        if (closeParen == std::string::npos) {
          return {std::nullopt, "Línea " + std::to_string(lineNumber) +
                                    ": paréntesis de peso sin cerrar en '" +
                                    entry + "'."};
        }
        dstLabel = trim(std::string_view(entry).substr(0, openParen));
        const std::string weightStr = trim(std::string_view(entry).substr(
            openParen + 1, closeParen - openParen - 1));
        try {
          weight = std::stod(weightStr);
        } catch (...) {
          return {std::nullopt, "Línea " + std::to_string(lineNumber) +
                                    ": peso numérico inválido '" + weightStr +
                                    "'."};
        }
      }

      if (dstLabel.empty()) {
        return {std::nullopt, "Línea " + std::to_string(lineNumber) +
                                  ": vértice destino vacío."};
      }

      registerLabel(dstLabel);
      rawEdges.push_back({srcLabel, dstLabel, weight});
    }
  }

  if (orderedLabels.empty()) {
    return {std::nullopt, "La lista de adyacencias está vacía."};
  }

  model::Graph graph(directed);
  const std::size_t n = orderedLabels.size();
  const float centerX = canvasWidth * 0.5f;
  const float centerY = canvasHeight * 0.5f;
  const float radiusX = std::max(60.0f, canvasWidth * 0.38f);
  const float radiusY = std::max(50.0f, canvasHeight * 0.36f);

  for (std::size_t i = 0; i < n; ++i) {
    const double angle = (2.0 * std::numbers::pi * static_cast<double>(i)) /
                             static_cast<double>(n) -
                         (std::numbers::pi * 0.5);
    const float x = centerX + radiusX * static_cast<float>(std::cos(angle));
    const float y = centerY + radiusY * static_cast<float>(std::sin(angle));
    graph.addNode(model::Node(i + 1, orderedLabels[i], {x, y}));
  }

  for (const auto &edge : rawEdges) {
    const auto u = labelToId.at(edge.srcLabel);
    const auto v = labelToId.at(edge.dstLabel);
    graph.addEdge(u, v, edge.weight);
  }

  return {std::move(graph), ""};
}

std::string AdjacencyListParser::serialize(const model::Graph &graph,
                                           bool includeWeights) {
  std::ostringstream oss;
  const auto nodes = graph.getAllNodes();
  for (const auto &node : nodes) {
    oss << node.getLabel() << ": ";
    const auto neighbors = graph.getNeighbors(node.getId());
    for (std::size_t i = 0; i < neighbors.size(); ++i) {
      const auto targetNode = graph.getNode(neighbors[i]);
      if (!targetNode) {
        continue;
      }
      oss << targetNode->getLabel();
      if (includeWeights) {
        if (const auto w = graph.getEdgeWeight(node.getId(), neighbors[i])) {
          oss << "(" << *w << ")";
        }
      }
      if (i + 1 < neighbors.size()) {
        oss << ", ";
      }
    }
    oss << "\n";
  }
  return oss.str();
}

} // namespace cc::parsers
