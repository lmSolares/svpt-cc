#pragma once

#include "model/logic/BooleanFormula.hpp"
#include "verifiers/IVerifier.hpp"

namespace cc::verifiers {

class SatVerifier final
    : public IVerifier<model::BooleanFormula, model::TruthAssignment> {
public:
  [[nodiscard]] model::VerificationResult
  verify(const model::BooleanFormula &formula,
         const model::TruthAssignment &assignment) const override;
};

} // namespace cc::verifiers
