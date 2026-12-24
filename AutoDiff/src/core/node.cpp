#include "ad/core/node.hpp"

#include <stdexcept>
#include <utility>

namespace ad::core {

    Node::Node(NodeId id, OpKind op, std::vector<NodeId> inputs, Scalar aux_value)
        : id_(id)
        , op_(op)
        , inputs_(std::move(inputs))
        , aux_value_(aux_value)
        , value_(0.0)
        , has_value_(false) {
    }

    NodeId Node::Id() const {
        return id_;
    }

    OpKind Node::Op() const {
        return op_;
    }

    const std::vector<NodeId>& Node::Inputs() const {
        return inputs_;
    }

    Scalar Node::AuxValue() const {
        return aux_value_;
    }

    bool Node::HasValue() const {
        return has_value_;
    }

    Scalar Node::Value() const {
        if (!has_value_) {
            throw std::logic_error("Node::Value: значение узла не вычислено");
        }
        return value_;
    }

    void Node::SetValue(Scalar value) {
        value_ = value;
        has_value_ = true;
    }

} // namespace ad::core
