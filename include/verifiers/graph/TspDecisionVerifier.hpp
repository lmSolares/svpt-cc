#pragma once

#include "model/graph/Graph.hpp"
#include "verifiers/IVerifier.hpp"

#include <vector>

namespace cc::verifiers {

struct TspDecisionInstance {
  model::Graph completeGraph;
  double budgetB;
};

using TourCertificate = std::vector<model::Node::Id>;

class TspDecisionVerifier final
    : public IVerifier<TspDecisionInstance, TourCertificate> {
public:
  [[nodiscard]] model::VerificationResult
  verify(const TspDecisionInstance &instance,
         const TourCertificate &certificate) const override;
};

} // namespace cc::verifiers
