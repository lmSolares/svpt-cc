#include "ui/Application.hpp"

#include "imgui.h"
#include "presets/ClassInstanceFactory.hpp"
#include "verifiers/graph/CliqueVerifier.hpp"
#include "verifiers/graph/ColoringVerifier.hpp"
#include "verifiers/graph/EulerianCycleVerifier.hpp"
#include "verifiers/graph/HamiltonianCycleVerifier.hpp"
#include "verifiers/graph/ReachabilityVerifier.hpp"
#include "verifiers/graph/TspDecisionVerifier.hpp"
#include "verifiers/linear/IlpDecisionVerifier.hpp"
#include "verifiers/logic/SatVerifier.hpp"

#include <algorithm>
#include <string>

namespace cc::ui {

Application::Application()
    : definitions_(presets::ClassInstanceFactory::getAllDefinitions()),
      satFormula_(presets::ClassInstanceFactory::createSlideSat()),
      ilpProgram_(presets::ClassInstanceFactory::createSlideIlp()),
      ilpVector_({2, 1}) {
  activeGraph_ = presets::ClassInstanceFactory::createSlideReachability().graph;
  nodeCertificate_ = {0, 1, 2, 5};
  satAssignment_ = {{1, true}, {2, false}};
}

void Application::render() {
  const ImGuiViewport *viewport = ImGui::GetMainViewport();
  ImGui::SetNextWindowPos(viewport->WorkPos);
  ImGui::SetNextWindowSize(viewport->WorkSize);

  ImGui::Begin("Simulador y Verificador Formal de Problemas Típicos — "
               "Complejidad Computacional (UNAM)",
               nullptr,
               ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove |
                   ImGuiWindowFlags_NoCollapse);

  if (ImGui::BeginTabBar("ProblemsTabBar")) {
    for (std::size_t i = 0; i < definitions_.size(); ++i) {
      if (ImGui::BeginTabItem(definitions_[i].title.c_str())) {
        if (selectedProblem_ != i) {
          selectedProblem_ = i;
          nodeCertificate_.clear();
          colorCertificate_.clear();
          showComplementGraph_ = false;
          if (i == 0) {
            activeGraph_ =
                presets::ClassInstanceFactory::createSlideReachability().graph;
            nodeCertificate_ = {0, 1, 2, 5};
          } else if (i == 1) {
            activeGraph_ =
                presets::ClassInstanceFactory::createSlideTsp().completeGraph;
            parameterB_ = 27.0f;
            nodeCertificate_ = {1, 3, 4, 2};
          } else {
            activeGraph_ =
                presets::ClassInstanceFactory::createSlide10VertexGraph();
            parameterK_ = (i == 4) ? 4 : 3;
          }
        }
        ImGui::EndTabItem();
      }
    }
    ImGui::EndTabBar();
  }

  ImGui::Separator();

  const float totalWidth = ImGui::GetContentRegionAvail().x;
  const float leftWidth = totalWidth * 0.28f;
  const float centerWidth = totalWidth * 0.42f;

  ImGui::BeginChild("TheoryChild", ImVec2(leftWidth, 0), true);
  renderTheoryPanel(definitions_[selectedProblem_]);
  ImGui::EndChild();

  ImGui::SameLine();

  ImGui::BeginChild("WorkspaceChild", ImVec2(centerWidth, 0), true);
  renderInteractiveWorkspace(selectedProblem_);
  ImGui::EndChild();

  ImGui::SameLine();

  ImGui::BeginChild("VerifierChild", ImVec2(0, 0), true);
  model::VerificationResult result(false, "", "");
  switch (selectedProblem_) {
  case 0:
    result = verifiers::ReachabilityVerifier{}.verify({activeGraph_, 0, 5},
                                                      nodeCertificate_);
    break;
  case 1:
    result = verifiers::TspDecisionVerifier{}.verify(
        {activeGraph_, parameterB_}, nodeCertificate_);
    break;
  case 2:
    if (nodeCertificate_.empty()) {
      result =
          verifiers::EulerianCycleVerifier{}.checkEulerTheorem(activeGraph_);
    } else {
      result = verifiers::EulerianCycleVerifier{}.verify(activeGraph_,
                                                         nodeCertificate_);
    }
    break;
  case 3:
    result = verifiers::HamiltonianCycleVerifier{}.verify(activeGraph_,
                                                          nodeCertificate_);
    break;
  case 4:
    result = verifiers::CliqueVerifier{}.verify(
        {activeGraph_, static_cast<std::size_t>(std::max(1, parameterK_))},
        nodeCertificate_);
    break;
  case 5:
    result = verifiers::ColoringVerifier{}.verify(
        {activeGraph_, static_cast<std::size_t>(std::max(1, parameterK_))},
        colorCertificate_);
    break;
  case 6:
    result = verifiers::SatVerifier{}.verify(satFormula_, satAssignment_);
    break;
  case 7:
    ilpProgram_.setThresholdB(parameterB_);
    result = verifiers::IlpDecisionVerifier{}.verify(ilpProgram_, ilpVector_);
    break;
  default:
    break;
  }
  renderVerifierPanel(result);
  ImGui::EndChild();

  ImGui::End();
}

void Application::renderTheoryPanel(const model::ProblemDefinition &def) {
  ImGui::TextColored(ImVec4(0.45f, 0.80f, 1.0f, 1.0f), "FORMA CANÓNICA");
  ImGui::Separator();
  ImGui::TextWrapped("Clase: %s",
                     std::string(model::toString(def.complexityClass)).c_str());
  ImGui::Spacing();

  ImGui::TextColored(ImVec4(0.95f, 0.80f, 0.40f, 1.0f), "1. Datos (Entrada):");
  ImGui::TextWrapped("%s", def.inputDescription.c_str());
  ImGui::Spacing();

  ImGui::TextColored(ImVec4(0.95f, 0.80f, 0.40f, 1.0f),
                     "2. Pregunta (Decisión {SÍ, NO}):");
  ImGui::TextWrapped("%s", def.questionDescription.c_str());
  ImGui::Spacing();

  ImGui::TextColored(ImVec4(0.55f, 0.90f, 0.65f, 1.0f),
                     "Certificado Polinomial c:");
  ImGui::TextWrapped("%s", def.certificateDescription.c_str());
  ImGui::Text("Verificación: %s", def.verifierComplexity.c_str());
  ImGui::Spacing();

  ImGui::Separator();
  ImGui::TextColored(ImVec4(0.75f, 0.75f, 0.85f, 1.0f),
                     "Referencias Académicas:");
  for (const auto &ref : def.references) {
    ImGui::Bullet();
    ImGui::TextWrapped("%s", ref.c_str());
  }
}

void Application::renderInteractiveWorkspace(std::size_t problemIndex) {
  if (problemIndex <= 5) {
    ImGui::TextWrapped("Clic izquierdo: construir certificado | Clic derecho y "
                       "arrastrar: mover vértice");

    if (problemIndex == 1) {
      ImGui::SliderFloat("Presupuesto B", &parameterB_, 15.0f, 40.0f, "%.0f");
    } else if (problemIndex == 4 || problemIndex == 5) {
      ImGui::SliderInt("Parámetro K", &parameterK_, 1, 6);
    }

    if (problemIndex == 4) {
      if (ImGui::Checkbox(
              "Mostrar Gráfica Complemento Ḡ (Reducción a Conj. Independiente)",
              &showComplementGraph_)) {
        activeGraph_ = activeGraph_.complement();
      }
    }

    if (ImGui::Button("Limpiar Certificado")) {
      nodeCertificate_.clear();
      colorCertificate_.clear();
    }
    ImGui::SameLine();
    if (problemIndex == 3 &&
        ImGui::Button("Cargar Ciclo Hamiltoniano Válido")) {
      nodeCertificate_ = {1, 2, 5, 9, 7, 6, 3, 4, 8, 10};
    }
    if (problemIndex == 4 && ImGui::Button("Probar Clan {4, 5, 7, 10}")) {
      nodeCertificate_ = {4, 5, 7, 10};
    }

    ImGui::Spacing();
    const ImVec2 avail = ImGui::GetContentRegionAvail();
    canvas_.render(activeGraph_, nodeCertificate_,
                   problemIndex == 5 ? &colorCertificate_ : nullptr,
                   static_cast<std::size_t>(std::max(1, parameterK_)),
                   problemIndex == 1, ImVec2(avail.x, avail.y - 45.0f));

    if (problemIndex != 5) {
      std::string seqStr = "Certificado c = (";
      for (std::size_t i = 0; i < nodeCertificate_.size(); ++i) {
        seqStr += std::to_string(nodeCertificate_[i]) +
                  (i + 1 < nodeCertificate_.size() ? ", " : "");
      }
      seqStr += ")";
      ImGui::TextWrapped("%s", seqStr.c_str());
    }
  } else if (problemIndex == 6) {
    ImGui::TextColored(ImVec4(0.45f, 0.80f, 1.0f, 1.0f),
                       "Fórmula Booleana φ (Ejemplar de Clase):");
    ImGui::TextWrapped("%s", satFormula_.toString().c_str());
    ImGui::Separator();
    ImGui::Text("Asignación de Verdad τ (Certificado):");
    for (const auto varIdx : satFormula_.getVariables()) {
      bool val = satAssignment_[varIdx];
      const std::string label = "x" + std::to_string(varIdx) +
                                (val ? " = Verdadero (1)" : " = Falso (0)");
      if (ImGui::Checkbox(label.c_str(), &val)) {
        satAssignment_[varIdx] = val;
      }
    }
  } else if (problemIndex == 7) {
    ImGui::TextColored(ImVec4(0.45f, 0.80f, 1.0f, 1.0f),
                       "Sistema Lineal Entero (Ejemplar de Clase):");
    ImGui::Text("Maximizar Z = 3x₁ + 2x₂ sujeto a:");
    for (const auto &c : ilpProgram_.getConstraints()) {
      ImGui::BulletText("%s", c.toString().c_str());
    }
    ImGui::BulletText("x₁, x₂ ∈ ℕ ∪ {0}");
    ImGui::Separator();

    ImGui::SliderFloat("Umbral de Decisión B", &parameterB_, 1.0f, 15.0f,
                       "%.0f");
    int x1 = static_cast<int>(ilpVector_[0]);
    int x2 = static_cast<int>(ilpVector_[1]);
    if (ImGui::SliderInt("x₁", &x1, 0, 6))
      ilpVector_[0] = x1;
    if (ImGui::SliderInt("x₂", &x2, 0, 6))
      ilpVector_[1] = x2;
  }
}

void Application::renderVerifierPanel(const model::VerificationResult &result) {
  ImGui::TextColored(ImVec4(0.45f, 0.80f, 1.0f, 1.0f),
                     "VERIFICADOR DETERMINISTA");
  ImGui::Separator();

  const ImVec4 verdictColor = result.isAccepted()
                                  ? ImVec4(0.35f, 0.90f, 0.45f, 1.0f)
                                  : ImVec4(0.95f, 0.40f, 0.40f, 1.0f);

  ImGui::TextColored(verdictColor, "Decisión: %s",
                     result.isAccepted() ? "SÍ" : "NO");
  ImGui::TextWrapped("%s", result.getSummary().c_str());
  ImGui::Text("Complejidad Temporal: %s", result.getTimeComplexity().c_str());
  ImGui::Separator();

  ImGui::Text("Traza de Ejecución Paso a Paso:");
  for (const auto &step : result.getSteps()) {
    const ImVec4 stepColor = step.passed ? ImVec4(0.45f, 0.88f, 0.55f, 1.0f)
                                         : ImVec4(0.95f, 0.45f, 0.45f, 1.0f);
    ImGui::TextColored(stepColor,
                       "[%s] Paso %zu:", step.passed ? "OK" : "FALLO",
                       step.stepNumber);
    ImGui::SameLine();
    ImGui::TextWrapped("%s", step.description.c_str());
  }
}

} // namespace cc::ui
