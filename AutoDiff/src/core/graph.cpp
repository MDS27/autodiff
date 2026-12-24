#include "ad/core/graph.hpp"

#include <stdexcept>
#include <string>

namespace ad::core {

    NodeId Graph::AddNode(OpKind op, const std::vector<NodeId>& inputs, Scalar aux_value) {
        for (NodeId input_id : inputs) {
            if (input_id >= nodes_.size()) {
                throw std::out_of_range("Graph::AddNode: некорректный идентификатор входного узла");
            }
        }

        const NodeId id = nodes_.size();
        nodes_.emplace_back(id, op, inputs, aux_value);
        return id;
    }

    const Node& Graph::GetNode(NodeId id) const {
        if (id >= nodes_.size()) {
            throw std::out_of_range("Graph::GetNode: идентификатор узла вне диапазона");
        }
        return nodes_[id];
    }

    Node& Graph::GetNode(NodeId id) {
        if (id >= nodes_.size()) {
            throw std::out_of_range("Graph::GetNode: идентификатор узла вне диапазона");
        }
        return nodes_[id];
    }

    std::vector<NodeId> Graph::TopoSort(NodeId output_id) const {
        if (output_id >= nodes_.size()) {
            throw std::out_of_range("Graph::TopoSort: некорректный выходной узел");
        }

        // 0 — не посещён, 1 — в текущем стеке рекурсии (обнаружение цикла), 2 — обработан.
        std::vector<int> state(nodes_.size(), 0);
        std::vector<NodeId> order;
        order.reserve(nodes_.size());

        DfsTopo(output_id, state, order);
        return order;
    }

    std::size_t Graph::Size() const {
        return nodes_.size();
    }

    bool Graph::Empty() const {
        return nodes_.empty();
    }

    void Graph::DfsTopo(NodeId node_id, std::vector<int>& state, std::vector<NodeId>& order) const {
        if (state[node_id] == 1) {
            throw std::logic_error("Graph::TopoSort: обнаружен цикл в вычислительном графе");
        }
        if (state[node_id] == 2) {
            return;
        }

        state[node_id] = 1;
        const Node& node = nodes_[node_id];
        for (NodeId parent_id : node.Inputs()) {
            DfsTopo(parent_id, state, order);
        }
        state[node_id] = 2;
        order.push_back(node_id);
    }

} // namespace ad::core
