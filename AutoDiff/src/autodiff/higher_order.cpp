#include "ad/autodiff/higher_order.hpp"

#include "ad/core/graph.hpp"
#include "ad/tracer/graph_stack.hpp"

#include <stdexcept>
#include <vector>
#include <string>

namespace ad::autodiff {

    namespace {

        void AccumulateAdjoint(
            std::vector<tracer::Tracer>& adjoints,
            std::vector<bool>& initialized,
            core::NodeId target_id,
            const tracer::Tracer& contribution) {
            if (target_id >= adjoints.size() || target_id >= initialized.size()) {
                throw std::out_of_range("autodiff::AccumulateAdjoint: target_id вне диапазона");
            }
            if (!initialized[target_id]) {
                adjoints[target_id] = contribution;
                initialized[target_id] = true;
            }
            else {
                adjoints[target_id] = adjoints[target_id] + contribution;
            }
        }

        void RequireInputs(
            const core::Graph& graph,
            core::NodeId node_id,
            const std::vector<core::NodeId>& inputs,
            std::size_t expected_count,
            std::size_t adj_size,
            std::size_t init_size) {
            if (inputs.size() < expected_count) {
                throw std::out_of_range(
                    "autodiff::BackwardSymbolic: недостаточно входов у узла " + std::to_string(node_id));
            }
            for (std::size_t i = 0; i < expected_count; ++i) {
                const core::NodeId id = inputs[i];
                if (id >= graph.Size() || id >= adj_size || id >= init_size) {
                    throw std::out_of_range(
                        "autodiff::BackwardSymbolic: входной NodeId вне диапазона");
                }
            }
        }

        void AccumulateSymbolicVjp(
            const std::shared_ptr<core::Graph>& graph,
            core::NodeId node_id,
            const tracer::Tracer& cotangent,
            std::vector<tracer::Tracer>& adjoints,
            std::vector<bool>& initialized) {
            if (node_id >= graph->Size() || node_id >= adjoints.size() || node_id >= initialized.size()) {
                throw std::out_of_range("autodiff::BackwardSymbolic: node_id вне диапазона");
            }

            const core::Node& node = graph->GetNode(node_id);
            const std::vector<core::NodeId> inputs = node.Inputs();
            const core::OpKind op = node.Op();

            auto wrap = [&](core::NodeId id) {
                return tracer::Tracer(graph, id);
                };

            switch (op) {
            case core::OpKind::Const:
            case core::OpKind::Input:
                return;

            case core::OpKind::Add:
                RequireInputs(*graph, node_id, inputs, 2, adjoints.size(), initialized.size());
                AccumulateAdjoint(adjoints, initialized, inputs[0], cotangent);
                AccumulateAdjoint(adjoints, initialized, inputs[1], cotangent);
                return;

            case core::OpKind::Sub: {
                RequireInputs(*graph, node_id, inputs, 2, adjoints.size(), initialized.size());
                const tracer::Tracer neg_cot = -cotangent;
                AccumulateAdjoint(adjoints, initialized, inputs[0], cotangent);
                AccumulateAdjoint(adjoints, initialized, inputs[1], neg_cot);
                return;
            }

            case core::OpKind::Mul: {
                RequireInputs(*graph, node_id, inputs, 2, adjoints.size(), initialized.size());
                const tracer::Tracer a = wrap(inputs[0]);
                const tracer::Tracer b = wrap(inputs[1]);
                const tracer::Tracer contrib_a = cotangent * b;
                const tracer::Tracer contrib_b = cotangent * a;
                AccumulateAdjoint(adjoints, initialized, inputs[0], contrib_a);
                AccumulateAdjoint(adjoints, initialized, inputs[1], contrib_b);
                return;
            }

            case core::OpKind::Div: {
                RequireInputs(*graph, node_id, inputs, 2, adjoints.size(), initialized.size());
                const tracer::Tracer a = wrap(inputs[0]);
                const tracer::Tracer b = wrap(inputs[1]);
                const tracer::Tracer contrib_a = cotangent / b;
                const tracer::Tracer contrib_b = -(cotangent * a) / (b * b);
                AccumulateAdjoint(adjoints, initialized, inputs[0], contrib_a);
                AccumulateAdjoint(adjoints, initialized, inputs[1], contrib_b);
                return;
            }

            case core::OpKind::Neg: {
                RequireInputs(*graph, node_id, inputs, 1, adjoints.size(), initialized.size());
                const tracer::Tracer contrib = -cotangent;
                AccumulateAdjoint(adjoints, initialized, inputs[0], contrib);
                return;
            }

            case core::OpKind::Sin: {
                RequireInputs(*graph, node_id, inputs, 1, adjoints.size(), initialized.size());
                const tracer::Tracer a = wrap(inputs[0]);
                const tracer::Tracer contrib = cotangent * tracer::Cos(a);
                AccumulateAdjoint(adjoints, initialized, inputs[0], contrib);
                return;
            }

            case core::OpKind::Cos: {
                RequireInputs(*graph, node_id, inputs, 1, adjoints.size(), initialized.size());
                const tracer::Tracer a = wrap(inputs[0]);
                const tracer::Tracer contrib = -(cotangent * tracer::Sin(a));
                AccumulateAdjoint(adjoints, initialized, inputs[0], contrib);
                return;
            }

            case core::OpKind::Exp: {
                RequireInputs(*graph, node_id, inputs, 1, adjoints.size(), initialized.size());
                const tracer::Tracer y = wrap(node_id);
                const tracer::Tracer contrib = cotangent * y;
                AccumulateAdjoint(adjoints, initialized, inputs[0], contrib);
                return;
            }

            case core::OpKind::Log: {
                RequireInputs(*graph, node_id, inputs, 1, adjoints.size(), initialized.size());
                const tracer::Tracer a = wrap(inputs[0]);
                const tracer::Tracer contrib = cotangent / a;
                AccumulateAdjoint(adjoints, initialized, inputs[0], contrib);
                return;
            }

            case core::OpKind::Tanh: {
                RequireInputs(*graph, node_id, inputs, 1, adjoints.size(), initialized.size());
                const tracer::Tracer y = wrap(node_id);
                const tracer::Tracer contrib = cotangent * (1.0 - y * y);
                AccumulateAdjoint(adjoints, initialized, inputs[0], contrib);
                return;
            }

            case core::OpKind::Pow: {
                RequireInputs(*graph, node_id, inputs, 1, adjoints.size(), initialized.size());
                const core::Scalar exponent = node.AuxValue();
                if (exponent == 0.0) {
                    return;
                }
                const tracer::Tracer a = wrap(inputs[0]);
                const tracer::Tracer contrib =
                    (exponent == 1.0)
                    ? cotangent
                    : (cotangent * exponent * tracer::Pow(a, exponent - 1.0));
                AccumulateAdjoint(adjoints, initialized, inputs[0], contrib);
                return;
            }
            }

            throw std::invalid_argument("autodiff::BackwardSymbolic: неизвестный код операции");
        }

    } // namespace

    std::vector<tracer::Tracer> BackwardSymbolic(
        const tracer::Tracer& output,
        core::Scalar seed) {
        auto graph = output.GraphPtr();
        if (!graph) {
            throw std::logic_error("autodiff::BackwardSymbolic: output не привязан к графу");
        }

        const std::size_t original_size = graph->Size();
        if (output.Id() >= original_size) {
            throw std::out_of_range("autodiff::BackwardSymbolic: output.Id() вне границ графа");
        }

        const std::vector<core::NodeId> order = graph->TopoSort(output.Id());

        tracer::GraphScope scope(graph);

        const tracer::Tracer zero = tracer::Tracer::Const(0.0);
        std::vector<tracer::Tracer> adjoints(original_size, zero);
        std::vector<bool> initialized(original_size, false);

        adjoints[output.Id()] = tracer::Tracer::Const(seed);
        initialized[output.Id()] = true;

        for (auto it = order.rbegin(); it != order.rend(); ++it) {
            const core::NodeId node_id = *it;
            if (node_id >= adjoints.size() || !initialized[node_id]) {
                continue;
            }
            const tracer::Tracer cot = adjoints[node_id];
            AccumulateSymbolicVjp(graph, node_id, cot, adjoints, initialized);
        }

        return adjoints;
    }

} // namespace ad::autodiff
