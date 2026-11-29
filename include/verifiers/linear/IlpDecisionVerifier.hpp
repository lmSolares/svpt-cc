#pragma once

#include "model/linear/IntegerLinearProgram.hpp"
#include "verifiers/IVerifier.hpp"

#include <cstdint>
#include <vector>

namespace cc::verifiers {

using IntegerVectorCertificate = std::vector<std::int64_t>;

class IlpDecisionVerifier final
    : public IVerifier<model::IntegerLinearProgram, IntegerVectorCertificate> {
public:
  [[nodiscard]] model::VerificationResult
  verify(const model::IntegerLinearProgram &ilp,
         const IntegerVectorCertificate &x) const override;
};

} // namespace cc::verifiers
