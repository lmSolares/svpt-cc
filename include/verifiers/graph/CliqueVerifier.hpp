#pragma once

#include "model/graph/Graph.hpp"
#include "verifiers/IVerifier.hpp"

#include <cstddef>
#include <vector>

namespace cc::verifiers {

struct CliqueInstance {
  model::Graph graph;
  std::size_t k;
};

using VertexSubsetCertificate = std::vector<model::Node::Id>;

class CliqueVerifier final
    : public IVerifier<CliqueInstance, VertexSubsetCertificate> {
public:
  [[nodiscard]] model::VerificationResult
  verify(const CliqueInstance &instance,
         const VertexSubsetCertificate &certificate) const override;
};

} // namespace cc::verifiers
