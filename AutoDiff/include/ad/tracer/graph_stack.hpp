#pragma once

#include "ad/core/graph.hpp"

#include <memory>

namespace ad::tracer {

    /// @brief Возвращает текущий активный граф с вершины стека (или nullptr).
    std::shared_ptr<core::Graph> ActiveGraph();

    /// @brief Возвращает текущий активный граф.
    std::shared_ptr<core::Graph> RequireActiveGraph();

    /// @brief RAII-область видимости активного графа.
    class GraphScope {
    public:
        explicit GraphScope(std::shared_ptr<core::Graph> graph);
        ~GraphScope();

        GraphScope(const GraphScope&) = delete;
        GraphScope& operator=(const GraphScope&) = delete;
        GraphScope(GraphScope&&) = delete;
        GraphScope& operator=(GraphScope&&) = delete;

    private:
        bool active_;
    };

} // namespace ad::tracer
