#include "ui/Application.hpp"

#include "imgui.h"
#include "parsers/AdjacencyListParser.hpp"
#include "parsers/BooleanFormulaParser.hpp"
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
#include <cstdio>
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
  syncEditorFromActiveGraph();
  std::snprintf(satFormulaBuffer_.data(), satFormulaBuffer_.size(),
                "(x1 v x2) ^ (~x1 v ~x2) ^ (x1 v ~x2)");
}

void Application::syncEditorFromActiveGraph() {
  const std::string serialized = parsers::AdjacencyListParser::serialize(
      activeGraph_, selectedProblem_ == 1);
  std::snprintf(adjListBuffer_.data(), adjListBuffer_.size(), "%s",
                serialized.c_str());
  graphParseError_.clear();

  const auto nodes = activeGraph_.getAllNodes();
  if (!nodes.empty()) {
    reachSourceIndex_ = 0;
    reachTargetIndex_ = static_cast<int>(nodes.size() - 1);
  }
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
          syncEditorFromActiveGraph();
        }
        ImGui::EndTabItem();
      }
    }
    ImGui::EndTabBar();
  }

  ImGui::Separator();

  const float totalWidth = ImGui::GetContentRegionAvail().x;
  const float leftWidth = totalWidth * 0.27f;
  const float centerWidth = totalWidth * 0.44f;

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
  case 0: {
    const auto nodes = activeGraph_.getAllNodes();
    model::Node::Id sId = 0;
    model::Node::Id tId = 0;
    if (!nodes.empty()) {
      sId = nodes[std::clamp(reachSourceIndex_, 0,
                             static_cast<int>(nodes.size() - 1))]
                .getId();
      tId = nodes[std::clamp(reachTargetIndex_, 0,
                             static_cast<int>(nodes.size() - 1))]
                .getId();
    }
    result = verifiers::ReachabilityVerifier{}.verify({activeGraph_, sId, tId},
                                                      nodeCertificate_);
    break;
  }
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
    ilpProgram_ = model::IntegerLinearProgram(
        {ilpObjCoeffs_[0], ilpObjCoeffs_[1]},
        {model::LinearConstraint({ilpRow1_[0], ilpRow1_[1]}, ilpRow1_[2]),
         model::LinearConstraint({ilpRow2_[0], ilpRow2_[1]}, ilpRow2_[2])},
        parameterB_);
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
    if (ImGui::CollapsingHeader(
            "Entrada Manual: Lista de Adyacencias (G = (V, E))")) {
      ImGui::TextWrapped("Formato por línea -> vertice: vecino1, vecino2  |  "
                         "Con peso (TSP): c1: c2(10), c3(5)");
      ImGui::InputTextMultiline("##AdjListInput", adjListBuffer_.data(),
                                adjListBuffer_.size(), ImVec2(-1.0f, 115.0f));

      if (ImGui::Button("Construir y Visualizar Gráfica")) {
        const bool directed = (problemIndex == 0);
        const ImVec2 avail = ImGui::GetContentRegionAvail();
        auto parsed = parsers::AdjacencyListParser::parse(
            adjListBuffer_.data(), directed, std::max(320.0f, avail.x), 280.0f);
        if (parsed.graph.has_value()) {
          activeGraph_ = std::move(*parsed.graph);
          nodeCertificate_.clear();
          colorCertificate_.clear();
          showComplementGraph_ = false;
          graphParseError_.clear();
          const auto nodes = activeGraph_.getAllNodes();
          if (!nodes.empty()) {
            reachSourceIndex_ = 0;
            reachTargetIndex_ = static_cast<int>(nodes.size() - 1);
          }
        } else {
          graphParseError_ = parsed.errorMessage;
        }
      }
      ImGui::SameLine();
      if (ImGui::Button("Sincronizar desde Lienzo")) {
        syncEditorFromActiveGraph();
      }

      if (!graphParseError_.empty()) {
        ImGui::TextColored(ImVec4(0.95f, 0.40f, 0.40f, 1.0f), "Error: %s",
                           graphParseError_.c_str());
      }
      ImGui::Separator();
    }

    ImGui::TextWrapped(
        "Clic izq.: construir certificado | Clic der. + arrastrar: mover nodo");

    if (problemIndex == 0) {
      const auto nodes = activeGraph_.getAllNodes();
      if (!nodes.empty()) {
        std::vector<const char *> labels;
        labels.reserve(nodes.size());
        for (const auto &n : nodes) {
          labels.push_back(n.getLabel().c_str());
        }
        reachSourceIndex_ = std::clamp(reachSourceIndex_, 0,
                                       static_cast<int>(nodes.size() - 1));
        reachTargetIndex_ = std::clamp(reachTargetIndex_, 0,
                                       static_cast<int>(nodes.size() - 1));
        ImGui::SetNextItemWidth(110.0f);
        ImGui::Combo("Origen s", &reachSourceIndex_, labels.data(),
                     static_cast<int>(labels.size()));
        ImGui::SameLine();
        ImGui::SetNextItemWidth(110.0f);
        ImGui::Combo("Destino t", &reachTargetIndex_, labels.data(),
                     static_cast<int>(labels.size()));
      }
    } else if (problemIndex == 1) {
      ImGui::SliderFloat("Presupuesto B", &parameterB_, 5.0f, 60.0f, "%.0f");
    } else if (problemIndex == 4 || problemIndex == 5) {
      ImGui::SliderInt("Parámetro K", &parameterK_, 1, 8);
    }

    if (problemIndex == 4) {
      if (ImGui::Checkbox(
              "Mostrar Gráfica Complemento Ḡ (Reducción a Conj. Independiente)",
              &showComplementGraph_)) {
        activeGraph_ = activeGraph_.complement();
        syncEditorFromActiveGraph();
      }
    }

    if (ImGui::Button("Limpiar Certificado")) {
      nodeCertificate_.clear();
      colorCertificate_.clear();
    }
    ImGui::SameLine();
    if (problemIndex == 3 && activeGraph_.nodeCount() == 10 &&
        ImGui::Button("Cargar Ciclo Hamiltoniano Válido")) {
      nodeCertificate_ = {1, 2, 5, 9, 7, 6, 3, 4, 8, 10};
    }
    if (problemIndex == 4 && activeGraph_.nodeCount() == 10 &&
        ImGui::Button("Probar Clan {4, 5, 7, 10}")) {
      nodeCertificate_ = {4, 5, 7, 10};
    }

    ImGui::Spacing();
    const ImVec2 avail = ImGui::GetContentRegionAvail();
    canvas_.render(activeGraph_, nodeCertificate_,
                   problemIndex == 5 ? &colorCertificate_ : nullptr,
                   static_cast<std::size_t>(std::max(1, parameterK_)),
                   problemIndex == 1,
                   ImVec2(avail.x, std::max(220.0f, avail.y - 45.0f)));

    if (problemIndex != 5) {
      std::string seqStr = "Certificado c = (";
      for (std::size_t i = 0; i < nodeCertificate_.size(); ++i) {
        const auto nodeOpt = activeGraph_.getNode(nodeCertificate_[i]);
        seqStr +=
            nodeOpt ? nodeOpt->getLabel() : std::to_string(nodeCertificate_[i]);
        if (i + 1 < nodeCertificate_.size()) {
          seqStr += ", ";
        }
      }
      seqStr += ")";
      ImGui::TextWrapped("%s", seqStr.c_str());
    }
  } else if (problemIndex == 6) {
    ImGui::TextColored(ImVec4(0.45f, 0.80f, 1.0f, 1.0f),
                       "Entrada Manual de Fórmula FNC (SAT):");
    ImGui::TextWrapped("Usa variables x1, x2..., disyunción 'v' o '|', "
                       "conjunción '^' o '&', negación '~':");
    ImGui::InputText("##SatInput", satFormulaBuffer_.data(),
                     satFormulaBuffer_.size());
    if (ImGui::Button("Aplicar Fórmula φ")) {
      auto parsed =
          parsers::BooleanFormulaParser::parse(satFormulaBuffer_.data());
      if (parsed.formula.has_value()) {
        satFormula_ = std::move(*parsed.formula);
        satParseError_.clear();
        for (const auto v : satFormula_.getVariables()) {
          satAssignment_.try_emplace(v, false);
        }
      } else {
        satParseError_ = parsed.errorMessage;
      }
    }
    if (!satParseError_.empty()) {
      ImGui::TextColored(ImVec4(0.95f, 0.40f, 0.40f, 1.0f), "Error: %s",
                         satParseError_.c_str());
    }

    ImGui::Separator();
    ImGui::TextWrapped("Fórmula activa φ: %s", satFormula_.toString().c_str());
    ImGui::Spacing();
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
                       "Entrada Manual del Sistema Lineal Entero:");
    ImGui::InputFloat2("Objetivo c = (c1, c2)", ilpObjCoeffs_.data());
    ImGui::InputFloat3("Restricción 1 (a11, a12, b1)", ilpRow1_.data());
    ImGui::InputFloat3("Restricción 2 (a21, a22, b2)", ilpRow2_.data());
    ImGui::Separator();

    ImGui::Text("Maximizar Z = %.1fx₁ + %.1fx₂ sujeto a:", ilpObjCoeffs_[0],
                ilpObjCoeffs_[1]);
    for (const auto &c : ilpProgram_.getConstraints()) {
      ImGui::BulletText("%s", c.toString().c_str());
    }
    ImGui::BulletText("x₁, x₂ ∈ ℕ ∪ {0}");
    ImGui::Separator();

    ImGui::SliderFloat("Umbral de Decisión B", &parameterB_, 1.0f, 25.0f,
                       "%.0f");
    int x1 = static_cast<int>(ilpVector_[0]);
    int x2 = static_cast<int>(ilpVector_[1]);
    if (ImGui::SliderInt("x₁", &x1, 0, 10))
      ilpVector_[0] = x1;
    if (ImGui::SliderInt("x₂", &x2, 0, 10))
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
