#pragma once

#include "model/graph/Graph.hpp"
#include "verifiers/IVerifier.hpp"

#include <vector>

namespace cc::verifiers {

struct ReachabilityInstance {
  model::Graph graph;
  model::Node::Id source;
  model::Node::Id target;
};

using NodeSequenceCertificate = std::vector<model::Node::Id>;

class ReachabilityVerifier final
    : public IVerifier<ReachabilityInstance, NodeSequenceCertificate> {
public:
  [[nodiscard]] model::VerificationResult
  verify(const ReachabilityInstance &instance,
         const NodeSequenceCertificate &certificate) const override;
};

} // namespace cc::verifiers
