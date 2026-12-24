#pragma once

#include "ad/core/types.hpp"

#include <vector>

namespace ad::core {

    /// @brief Вершина графа вычислений.
    class Node {
    public:
        Node(NodeId id, OpKind op, std::vector<NodeId> inputs, Scalar aux_value = 0.0);

        NodeId Id() const;
        OpKind Op() const;
        const std::vector<NodeId>& Inputs() const;
        Scalar AuxValue() const;

        bool HasValue() const;
        Scalar Value() const;
        void SetValue(Scalar value);

    private:
        NodeId id_;
        OpKind op_;
        std::vector<NodeId> inputs_;
        Scalar aux_value_;
        Scalar value_;
        bool has_value_;
    };

} // namespace ad::core
