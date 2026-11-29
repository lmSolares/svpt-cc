#pragma once

#include <string>
#include <vector>

namespace cc::model {

struct VerificationStep {
  std::size_t stepNumber;
  std::string description;
  bool passed;
};

class VerificationResult {
public:
  VerificationResult(bool accepted, std::string summary,
                     std::string timeComplexity,
                     std::vector<VerificationStep> steps = {})
      : accepted_(accepted), summary_(std::move(summary)),
        timeComplexity_(std::move(timeComplexity)), steps_(std::move(steps)) {}

  [[nodiscard]] bool isAccepted() const noexcept { return accepted_; }
  [[nodiscard]] const std::string &getSummary() const noexcept {
    return summary_;
  }
  [[nodiscard]] const std::string &getTimeComplexity() const noexcept {
    return timeComplexity_;
  }
  [[nodiscard]] const std::vector<VerificationStep> &getSteps() const noexcept {
    return steps_;
  }

private:
  bool accepted_;
  std::string summary_;
  std::string timeComplexity_;
  std::vector<VerificationStep> steps_;
};

} // namespace cc::model
