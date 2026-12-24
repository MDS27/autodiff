#pragma once

#include <cstddef>
#include <limits>

namespace ad::core {

    using Scalar = double;
    using NodeId = std::size_t;

    inline constexpr NodeId InvalidNodeId = std::numeric_limits<NodeId>::max();

    /// @brief Вид элементарной операции в узле вычислительного графа.
    enum class OpKind {
        Const,
        Input,
        Add,
        Sub,
        Mul,
        Div,
        Neg,
        Sin,
        Cos,
        Exp,
        Log,
        Tanh,
        Pow
    };

} // namespace ad::core
