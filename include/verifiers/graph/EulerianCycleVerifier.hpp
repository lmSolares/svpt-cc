#pragma once

#include "model/graph/Graph.hpp"
#include "verifiers/IVerifier.hpp"

#include <vector>

namespace cc::verifiers {

using EulerianWalkCertificate = std::vector<model::Node::Id>;

class EulerianCycleVerifier final
    : public IVerifier<model::Graph, EulerianWalkCertificate> {
public:
  [[nodiscard]] model::VerificationResult
  verify(const model::Graph &graph,
         const EulerianWalkCertificate &certificate) const override;

  [[nodiscard]] model::VerificationResult
  checkEulerTheorem(const model::Graph &graph) const;
};

} // namespace cc::verifiers
