#pragma once

#include "model/graph/Graph.hpp"
#include "verifiers/IVerifier.hpp"

#include <vector>

namespace cc::verifiers {

using PermutationCertificate = std::vector<model::Node::Id>;

class HamiltonianCycleVerifier final
    : public IVerifier<model::Graph, PermutationCertificate> {
public:
  [[nodiscard]] model::VerificationResult
  verify(const model::Graph &graph,
         const PermutationCertificate &certificate) const override;
};

} // namespace cc::verifiers
