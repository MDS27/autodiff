#pragma once

#include "ad/core/graph.hpp"
#include "ad/core/types.hpp"

#include <cstddef>
#include <vector>

namespace ad::ops {

    /// @brief Возвращает ожидаемое число входных узлов для заданной операции.
    std::size_t ExpectedArity(core::OpKind op);

    /// @brief Вычисляет прямое значение одной операции по значениям её аргументов.
    core::Scalar EvalOp(
        core::OpKind op,
        const std::vector<core::Scalar>& input_values,
        core::Scalar aux_value = 0.0);

    /// @brief Выполняет прямой проход по графу до узла output_id и кэширует значения в узлах.
    core::Scalar Evaluate(core::Graph& graph, core::NodeId output_id);

} // namespace ad::ops
