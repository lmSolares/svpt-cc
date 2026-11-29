#pragma once

#include "model/common/VerificationResult.hpp"

namespace cc::verifiers {

template <typename TInstance, typename TCertificate> class IVerifier {
public:
  virtual ~IVerifier() = default;

  [[nodiscard]] virtual model::VerificationResult
  verify(const TInstance &instance, const TCertificate &certificate) const = 0;
};

} // namespace cc::verifiers
