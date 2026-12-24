#pragma once

#include "ad/core/node.hpp"
#include "ad/core/types.hpp"

#include <cstddef>
#include <vector>

namespace ad::core {

    /// @brief Контейнер узлов вычислительного графа и операций обхода.
    class Graph {
    public:
        Graph() = default;

        NodeId AddNode(OpKind op, const std::vector<NodeId>& inputs, Scalar aux_value = 0.0);

        const Node& GetNode(NodeId id) const;
        Node& GetNode(NodeId id);

        std::vector<NodeId> TopoSort(NodeId output_id) const;

        std::size_t Size() const;
        bool Empty() const;

    private:
        void DfsTopo(NodeId node_id, std::vector<int>& state, std::vector<NodeId>& order) const;

        std::vector<Node> nodes_;
    };

} // namespace ad::core
