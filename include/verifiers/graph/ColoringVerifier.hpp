#pragma once

#include "model/graph/Graph.hpp"
#include "verifiers/IVerifier.hpp"

#include <cstddef>
#include <unordered_map>

namespace cc::verifiers {

struct ColoringInstance {
  model::Graph graph;
  std::size_t k;
};

using ColoringCertificate = std::unordered_map<model::Node::Id, std::size_t>;

class ColoringVerifier final
    : public IVerifier<ColoringInstance, ColoringCertificate> {
public:
  [[nodiscard]] model::VerificationResult
  verify(const ColoringInstance &instance,
         const ColoringCertificate &certificate) const override;
};

} // namespace cc::verifiers
