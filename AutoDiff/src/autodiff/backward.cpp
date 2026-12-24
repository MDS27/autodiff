#include "ad/autodiff/backward.hpp"

#include <cmath>
#include <stdexcept>
#include <string>
#include <vector>

namespace ad::autodiff {

    namespace {

        void VerifyEvaluatedCache(
            const core::Graph& graph,
            const std::vector<core::NodeId>& order) {
            for (const core::NodeId node_id : order) {
                const core::Node& node = graph.GetNode(node_id);
                if (!node.HasValue()) {
                    throw std::logic_error(
                        "autodiff::Backward: узел " + std::to_string(node_id) +
                        " не имеет кэшированного значения; вызовите ops::Evaluate перед Backward");
                }
            }
        }

        void AccumulateVjp(
            const core::Graph& graph,
            const core::Node& node,
            core::Scalar cotangent,
            std::vector<core::Scalar>& adjoints) {
            const auto& inputs = node.Inputs();
            const core::OpKind op = node.Op();

            switch (op) {
            case core::OpKind::Const:
            case core::OpKind::Input:
                return;

            case core::OpKind::Add:
                adjoints[inputs[0]] += cotangent;
                adjoints[inputs[1]] += cotangent;
                return;

            case core::OpKind::Sub:
                adjoints[inputs[0]] += cotangent;
                adjoints[inputs[1]] -= cotangent;
                return;

            case core::OpKind::Mul: {
                const core::Scalar a = graph.GetNode(inputs[0]).Value();
                const core::Scalar b = graph.GetNode(inputs[1]).Value();
                adjoints[inputs[0]] += cotangent * b;
                adjoints[inputs[1]] += cotangent * a;
                return;
            }

            case core::OpKind::Div: {
                const core::Scalar a = graph.GetNode(inputs[0]).Value();
                const core::Scalar b = graph.GetNode(inputs[1]).Value();
                if (b == 0.0) {
                    throw std::domain_error("autodiff::Backward: деление на ноль в VJP для Div");
                }
                adjoints[inputs[0]] += cotangent / b;
                adjoints[inputs[1]] -= cotangent * a / (b * b);
                return;
            }

            case core::OpKind::Neg:
                adjoints[inputs[0]] -= cotangent;
                return;

            case core::OpKind::Sin: {
                const core::Scalar a = graph.GetNode(inputs[0]).Value();
                adjoints[inputs[0]] += cotangent * std::cos(a);
                return;
            }

            case core::OpKind::Cos: {
                const core::Scalar a = graph.GetNode(inputs[0]).Value();
                adjoints[inputs[0]] -= cotangent * std::sin(a);
                return;
            }

            case core::OpKind::Exp: {
                const core::Scalar y = node.Value();
                adjoints[inputs[0]] += cotangent * y;
                return;
            }

            case core::OpKind::Log: {
                const core::Scalar a = graph.GetNode(inputs[0]).Value();
                if (a <= 0.0) {
                    throw std::domain_error("autodiff::Backward: недопустимый аргумент в VJP для Log");
                }
                adjoints[inputs[0]] += cotangent / a;
                return;
            }

            case core::OpKind::Tanh: {
                const core::Scalar y = node.Value();
                adjoints[inputs[0]] += cotangent * (1.0 - y * y);
                return;
            }

            case core::OpKind::Pow: {
                const core::Scalar base = graph.GetNode(inputs[0]).Value();
                const core::Scalar exponent = node.AuxValue();
                if (exponent == 0.0) {
                    return;
                }
                if (base == 0.0 && exponent - 1.0 < 0.0) {
                    throw std::domain_error(
                        "autodiff::Backward: сингулярная производная Pow в нуле");
                }
                adjoints[inputs[0]] += cotangent * exponent * std::pow(base, exponent - 1.0);
                return;
            }
            }

            throw std::invalid_argument("autodiff::Backward: неизвестный код операции");
        }

    } // namespace

    std::vector<core::Scalar> Backward(
        const core::Graph& graph,
        core::NodeId output_id,
        core::Scalar seed) {
        if (output_id >= graph.Size()) {
            throw std::out_of_range("autodiff::Backward: некорректный выходной узел");
        }

        const std::vector<core::NodeId> order = graph.TopoSort(output_id);
        VerifyEvaluatedCache(graph, order);

        std::vector<core::Scalar> adjoints(graph.Size(), 0.0);
        adjoints[output_id] = seed;

        try {
            for (auto it = order.rbegin(); it != order.rend(); ++it) {
                const core::NodeId node_id = *it;
                const core::Scalar cotangent = adjoints[node_id];
                if (cotangent == 0.0) {
                    continue;
                }
                const core::Node& node = graph.GetNode(node_id);
                AccumulateVjp(graph, node, cotangent, adjoints);
            }
        }
        catch (const std::logic_error& ex) {
            throw std::logic_error(
                std::string(ex.what()) +
                " (возможно, граф не был вычислен через ops::Evaluate перед Backward)");
        }

        return adjoints;
    }

} // namespace ad::autodiff
