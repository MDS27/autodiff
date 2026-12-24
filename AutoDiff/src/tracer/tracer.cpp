#include "ad/tracer/tracer.hpp"
#include "ad/tracer/graph_stack.hpp"

#include <stdexcept>
#include <utility>

namespace ad::tracer {

    namespace {

        std::shared_ptr<core::Graph> EnsureSameGraph(const Tracer& lhs, const Tracer& rhs) {
            auto lhs_graph = lhs.GraphPtr();
            auto rhs_graph = rhs.GraphPtr();
            if (!lhs_graph || !rhs_graph || lhs_graph != rhs_graph) {
                throw std::logic_error(
                    "tracer: попытка выполнить операцию над узлами из разных графов");
            }
            return lhs_graph;
        }

        Tracer MakeUnary(core::OpKind op, const Tracer& x, core::Scalar aux_value = 0.0) {
            auto graph = x.GraphPtr();
            if (!graph) {
                throw std::logic_error("tracer: узел не привязан к графу");
            }
            const core::NodeId id = graph->AddNode(op, { x.Id() }, aux_value);
            return Tracer(std::move(graph), id);
        }

        Tracer MakeBinary(core::OpKind op, const Tracer& lhs, const Tracer& rhs) {
            auto graph = EnsureSameGraph(lhs, rhs);
            const core::NodeId id = graph->AddNode(op, { lhs.Id(), rhs.Id() });
            return Tracer(std::move(graph), id);
        }

        Tracer MakeConstIn(const std::shared_ptr<core::Graph>& graph, core::Scalar value) {
            const core::NodeId id = graph->AddNode(core::OpKind::Const, {}, value);
            return Tracer(graph, id);
        }

    } // namespace

    Tracer::Tracer(std::shared_ptr<core::Graph> graph, core::NodeId node_id)
        : graph_(std::move(graph))
        , node_id_(node_id) {
        if (!graph_) {
            throw std::invalid_argument("Tracer: указатель на граф не должен быть пустым");
        }
    }

    Tracer Tracer::Input(core::Scalar value) {
        auto graph = RequireActiveGraph();
        const core::NodeId id = graph->AddNode(core::OpKind::Input, {});
        graph->GetNode(id).SetValue(value);
        return Tracer(std::move(graph), id);
    }

    Tracer Tracer::Const(core::Scalar value) {
        auto graph = RequireActiveGraph();
        return MakeConstIn(graph, value);
    }

    std::shared_ptr<core::Graph> Tracer::GraphPtr() const {
        return graph_;
    }

    core::NodeId Tracer::Id() const {
        return node_id_;
    }

    core::Scalar Tracer::Value() const {
        return graph_->GetNode(node_id_).Value();
    }

    bool Tracer::HasValue() const {
        return graph_->GetNode(node_id_).HasValue();
    }

    Tracer operator-(const Tracer& x) {
        return MakeUnary(core::OpKind::Neg, x);
    }

    Tracer operator+(const Tracer& lhs, const Tracer& rhs) {
        return MakeBinary(core::OpKind::Add, lhs, rhs);
    }

    Tracer operator-(const Tracer& lhs, const Tracer& rhs) {
        return MakeBinary(core::OpKind::Sub, lhs, rhs);
    }

    Tracer operator*(const Tracer& lhs, const Tracer& rhs) {
        return MakeBinary(core::OpKind::Mul, lhs, rhs);
    }

    Tracer operator/(const Tracer& lhs, const Tracer& rhs) {
        return MakeBinary(core::OpKind::Div, lhs, rhs);
    }

    Tracer operator+(const Tracer& lhs, core::Scalar rhs) {
        return lhs + MakeConstIn(lhs.GraphPtr(), rhs);
    }

    Tracer operator+(core::Scalar lhs, const Tracer& rhs) {
        return MakeConstIn(rhs.GraphPtr(), lhs) + rhs;
    }

    Tracer operator-(const Tracer& lhs, core::Scalar rhs) {
        return lhs - MakeConstIn(lhs.GraphPtr(), rhs);
    }

    Tracer operator-(core::Scalar lhs, const Tracer& rhs) {
        return MakeConstIn(rhs.GraphPtr(), lhs) - rhs;
    }

    Tracer operator*(const Tracer& lhs, core::Scalar rhs) {
        return lhs * MakeConstIn(lhs.GraphPtr(), rhs);
    }

    Tracer operator*(core::Scalar lhs, const Tracer& rhs) {
        return MakeConstIn(rhs.GraphPtr(), lhs) * rhs;
    }

    Tracer operator/(const Tracer& lhs, core::Scalar rhs) {
        return lhs / MakeConstIn(lhs.GraphPtr(), rhs);
    }

    Tracer operator/(core::Scalar lhs, const Tracer& rhs) {
        return MakeConstIn(rhs.GraphPtr(), lhs) / rhs;
    }

    Tracer Sin(const Tracer& x) {
        return MakeUnary(core::OpKind::Sin, x);
    }

    Tracer Cos(const Tracer& x) {
        return MakeUnary(core::OpKind::Cos, x);
    }

    Tracer Exp(const Tracer& x) {
        return MakeUnary(core::OpKind::Exp, x);
    }

    Tracer Log(const Tracer& x) {
        return MakeUnary(core::OpKind::Log, x);
    }

    Tracer Tanh(const Tracer& x) {
        return MakeUnary(core::OpKind::Tanh, x);
    }

    Tracer Pow(const Tracer& base, core::Scalar exponent) {
        return MakeUnary(core::OpKind::Pow, base, exponent);
    }

} // namespace ad::tracer
