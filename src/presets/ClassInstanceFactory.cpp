#include "presets/ClassInstanceFactory.hpp"

namespace cc::presets {

std::vector<model::ProblemDefinition>
ClassInstanceFactory::getAllDefinitions() {
  return {
      {"REACH",
       "Alcanzabilidad (Reachability)",
       "Una gráfica dirigida finita G = (V, E) y dos vértices s, t ∈ V.",
       "¿Existe una ruta dirigida en G desde s hasta t?",
       model::ComplexityClass::P,
       "Sucesión de vértices c = (v₀, v₁, ..., vₖ) con v₀ = s, vₖ = t y (vᵢ, "
       "vᵢ₊₁) ∈ E.",
       "O(|V| + |E|)",
       {"Sipser (2012), Teorema 7.14 (PATH ∈ P).",
        "Papadimitriou (1994), Cap. 1."}},
      {"TSP-D",
       "Agente Viajero - Decisión (TSP-D)",
       "Conjunto de ciudades C = {c₁, ..., cₘ}, distancias d(cᵢ, cⱼ) y "
       "presupuesto B ∈ ℕ.",
       "¿Existe una permutación π tal que ∑ d(c_πᵢ, c_πᵢ₊₁) + d(c_πₘ, c_π₁) ≤ "
       "B?",
       model::ComplexityClass::NPComplete,
       "Permutación cerrada c = (π₁, ..., πₘ) de las m ciudades.",
       "O(m)",
       {"Garey & Johnson (1979), [ND22].",
        "Karp (1972), Reducibility among combinatorial problems."}},
      {"EULER",
       "Ciclo Euleriano",
       "Una gráfica finita G = (V, E).",
       "¿Tiene G un ciclo que pasa por cada arista exactamente una vez?",
       model::ComplexityClass::P,
       "Sucesión cerrada de |E| + 1 vértices que recorre cada e ∈ E una sola "
       "vez.",
       "O(|V| + |E|)",
       {"Euler, L. (1741), Solutio problematis ad geometriam situs "
        "pertinentis.",
        "Sipser (2012), Cap. 7."}},
      {"HAMILTON",
       "Ciclo Hamiltoniano",
       "Una gráfica finita G = (V, E).",
       "¿Tiene G un ciclo que visita cada vértice exactamente una vez?",
       model::ComplexityClass::NPComplete,
       "Permutación de vértices c = (v₁, ..., v_|V|) con {vᵢ, vᵢ₊₁} ∈ E y "
       "{v_|V|, v₁} ∈ E.",
       "O(|V|)",
       {"Karp (1972), Hamiltonian Circuit.",
        "Garey & Johnson (1979), [GT37]."}},
      {"CLIQUE",
       "Clan (Clique)",
       "Una gráfica finita G = (V, E) y un entero K ≥ 1.",
       "¿Existe V' ⊆ V con |V'| = K tal que ∀ u, v ∈ V' (u ≠ v), {u, v} ∈ E?",
       model::ComplexityClass::NPComplete,
       "Subconjunto de vértices V' ⊆ V de cardinalidad K.",
       "O(K²)",
       {"Karp (1972), Clique.", "Garey & Johnson (1979), [GT19]."}},
      {"COLORING",
       "K-Coloración de Gráficas",
       "Una gráfica finita G = (V, E) y un entero K ≥ 1.",
       "¿Existe f: V → {1, ..., K} tal que {u, v} ∈ E ⟹ f(u) ≠ f(v)?",
       model::ComplexityClass::NPComplete,
       "Asignación de colores f(v) ∈ {1, ..., K} para cada vértice v ∈ V.",
       "O(|V| + |E|)",
       {"Karp (1972), Chromatic Number.", "Garey & Johnson (1979), [GT4]."}},
      {"SAT",
       "Satisfacibilidad Booleana (SAT)",
       "Una fórmula booleana φ en Forma Normal Conjuntiva sobre {x₁, ..., xₙ}.",
       "¿Existe una asignación de verdad τ: {x₁, ..., xₙ} → {0, 1} que "
       "satisfaga φ?",
       model::ComplexityClass::NPComplete,
       "Vector de valores de verdad τ(x₁), ..., τ(xₙ) ∈ {Verdadero, Falso}.",
       "O(|φ|)",
       {"Cook, S. A. (1971), The complexity of theorem-proving procedures.",
        "Garey & Johnson (1979), [LO1]."}},
      {"ILP-D",
       "Programación Lineal Entera - Decisión (PLE-D)",
       "Matriz A ∈ ℝ^(m×n), vectores b ∈ ℝᵐ, c ∈ ℝⁿ y umbral B.",
       "¿Existe x ∈ (ℕ ∪ {0})ⁿ tal que Ax ≤ b y Z = cᵀx ≥ B?",
       model::ComplexityClass::NPComplete,
       "Vector entero no negativo x = (x₁, ..., xₙ) ∈ (ℕ ∪ {0})ⁿ.",
       "O(m · n)",
       {"Karp (1972), 0-1 Integer Programming.",
        "Papadimitriou (1994), Cap. 13."}}};
}

verifiers::ReachabilityInstance
ClassInstanceFactory::createSlideReachability() {
  model::Graph g(true);
  g.addNode({0, "s", {80.0f, 180.0f}});
  g.addNode({1, "v1", {210.0f, 90.0f}});
  g.addNode({2, "v2", {370.0f, 90.0f}});
  g.addNode({3, "v3", {210.0f, 270.0f}});
  g.addNode({4, "v4", {370.0f, 270.0f}});
  g.addNode({5, "t", {500.0f, 180.0f}});

  g.addEdge(0, 1);
  g.addEdge(0, 3);
  g.addEdge(1, 2);
  g.addEdge(1, 3);
  g.addEdge(2, 4);
  g.addEdge(2, 5);
  g.addEdge(3, 4);
  g.addEdge(4, 1);
  g.addEdge(5, 4);

  return {g, 0, 5};
}

verifiers::TspDecisionInstance ClassInstanceFactory::createSlideTsp() {
  model::Graph g(false);
  g.addNode({1, "c1", {280.0f, 70.0f}});
  g.addNode({2, "c2", {110.0f, 300.0f}});
  g.addNode({3, "c3", {310.0f, 220.0f}});
  g.addNode({4, "c4", {470.0f, 290.0f}});

  g.addEdge(1, 2, 10.0);
  g.addEdge(1, 3, 5.0);
  g.addEdge(1, 4, 9.0);
  g.addEdge(2, 3, 6.0);
  g.addEdge(2, 4, 9.0);
  g.addEdge(3, 4, 3.0);

  return {g, 27.0};
}

model::Graph ClassInstanceFactory::createSlide10VertexGraph() {
  model::Graph g(false);
  g.addNode({1, "1", {160.0f, 70.0f}});
  g.addNode({2, "2", {390.0f, 75.0f}});
  g.addNode({3, "3", {175.0f, 180.0f}});
  g.addNode({4, "4", {340.0f, 175.0f}});
  g.addNode({5, "5", {455.0f, 185.0f}});
  g.addNode({6, "6", {95.0f, 235.0f}});
  g.addNode({7, "7", {180.0f, 285.0f}});
  g.addNode({8, "8", {355.0f, 260.0f}});
  g.addNode({9, "9", {535.0f, 275.0f}});
  g.addNode({10, "10", {235.0f, 115.0f}});

  g.addEdge(1, 2);
  g.addEdge(1, 3);
  g.addEdge(1, 7);
  g.addEdge(1, 10);
  g.addEdge(2, 5);
  g.addEdge(2, 9);
  g.addEdge(3, 4);
  g.addEdge(3, 6);
  g.addEdge(4, 7);
  g.addEdge(4, 8);
  g.addEdge(4, 10);
  g.addEdge(5, 7);
  g.addEdge(5, 8);
  g.addEdge(5, 9);
  g.addEdge(5, 10);
  g.addEdge(6, 7);
  g.addEdge(7, 9);

  return g;
}

verifiers::CliqueInstance ClassInstanceFactory::createSlideClique() {
  return {createSlide10VertexGraph(), 4};
}

verifiers::ColoringInstance ClassInstanceFactory::createSlideColoring() {
  return {createSlide10VertexGraph(), 3};
}

model::BooleanFormula ClassInstanceFactory::createSlideSat() {
  using model::Clause;
  using model::Literal;

  return model::BooleanFormula({Clause({Literal(1, false), Literal(2, false)}),
                                Clause({Literal(1, true), Literal(2, true)}),
                                Clause({Literal(1, false), Literal(2, true)})});
}

model::IntegerLinearProgram ClassInstanceFactory::createSlideIlp() {
  return model::IntegerLinearProgram({3.0, 2.0},
                                     {model::LinearConstraint({2.0, 1.0}, 6.0),
                                      model::LinearConstraint({1.0, 2.0}, 6.0)},
                                     7.0);
}

} // namespace cc::presets
