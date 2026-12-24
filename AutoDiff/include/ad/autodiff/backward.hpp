#pragma once

#include "ad/core/graph.hpp"
#include "ad/core/types.hpp"

#include <vector>

namespace ad::autodiff {

    /// @brief Выполняет обратный проход для вычисления градиентов 1-го порядка.
    /// @pre Все узлы, достижимые из output_id, должны иметь актуальные кэшированные значения
    ///      прямого прохода (вызовите ops::Evaluate(graph, output_id) перед Backward).
    /// @warning Проверка HasValue() гарантирует только факт вычисления узлов, но не защищает
    ///          от устаревшего кэша при изменении значений Input без повторного Evaluate.
    /// @throws std::out_of_range Если output_id >= graph.Size().
    /// @throws std::logic_error Если у какого-либо узла в топологическом порядке отсутствует
    ///         кэшированное значение.
    /// @return Вектор сопряжённых величин (adjoint), индексируемый по NodeId.
    std::vector<core::Scalar> Backward(
        const core::Graph& graph,
        core::NodeId output_id,
        core::Scalar seed = 1.0);

} // namespace ad::autodiff
