#include "ad/ops/ops.hpp"

#include <cmath>
#include <stdexcept>
#include <string>
#include <vector>

namespace ad::ops {

    namespace {

        void CheckArity(core::OpKind op, std::size_t actual_size) {
            const std::size_t expected = ExpectedArity(op);
            if (actual_size != expected) {
                throw std::invalid_argument(
                    "ops::EvalOp: неверное число аргументов для операции");
            }
        }

        bool IsInteger(core::Scalar value) {
            return std::floor(value) == value;
        }

    } // namespace

    std::size_t ExpectedArity(core::OpKind op) {
        switch (op) {
        case core::OpKind::Const:
        case core::OpKind::Input:
            return 0;
        case core::OpKind::Neg:
        case core::OpKind::Sin:
        case core::OpKind::Cos:
        case core::OpKind::Exp:
        case core::OpKind::Log:
        case core::OpKind::Tanh:
        case core::OpKind::Pow:
            return 1;
        case core::OpKind::Add:
        case core::OpKind::Sub:
        case core::OpKind::Mul:
        case core::OpKind::Div:
            return 2;
        }
        throw std::invalid_argument("ops::ExpectedArity: неизвестный код операции");
    }

    core::Scalar EvalOp(
        core::OpKind op,
        const std::vector<core::Scalar>& input_values,
        core::Scalar aux_value) {
        CheckArity(op, input_values.size());

        switch (op) {
        case core::OpKind::Const:
            return aux_value;
        case core::OpKind::Input:
            return aux_value;
        case core::OpKind::Add:
            return input_values[0] + input_values[1];
        case core::OpKind::Sub:
            return input_values[0] - input_values[1];
        case core::OpKind::Mul:
            return input_values[0] * input_values[1];
        case core::OpKind::Div:
            if (input_values[1] == 0.0) {
                throw std::domain_error("ops::EvalOp: деление на ноль");
            }
            return input_values[0] / input_values[1];
        case core::OpKind::Neg:
            return -input_values[0];
        case core::OpKind::Sin:
            return std::sin(input_values[0]);
        case core::OpKind::Cos:
            return std::cos(input_values[0]);
        case core::OpKind::Exp:
            return std::exp(input_values[0]);
        case core::OpKind::Log:
            if (input_values[0] <= 0.0) {
                throw std::domain_error("ops::EvalOp: логарифм неположительного аргумента");
            }
            return std::log(input_values[0]);
        case core::OpKind::Tanh:
            return std::tanh(input_values[0]);
        case core::OpKind::Pow: {
            const core::Scalar base = input_values[0];
            const core::Scalar exponent = aux_value;
            if (base == 0.0 && exponent < 0.0) {
                throw std::domain_error("ops::EvalOp: возведение нуля в отрицательную степень");
            }
            if (base < 0.0 && !IsInteger(exponent)) {
                throw std::domain_error(
                    "ops::EvalOp: возведение отрицательного числа в нецелую степень");
            }
            return std::pow(base, exponent);
        }
        }
        throw std::invalid_argument("ops::EvalOp: неизвестный код операции");
    }

    core::Scalar Evaluate(core::Graph& graph, core::NodeId output_id) {
        const std::vector<core::NodeId> order = graph.TopoSort(output_id);

        for (core::NodeId node_id : order) {
            core::Node& node = graph.GetNode(node_id);
            const core::OpKind op = node.Op();

            if (op == core::OpKind::Input) {
                if (!node.HasValue()) {
                    throw std::logic_error(
                        "ops::Evaluate: не задано значение входного узла Input");
                }
                continue;
            }

            if (op == core::OpKind::Const) {
                node.SetValue(node.AuxValue());
                continue;
            }

            const auto& inputs = node.Inputs();
            std::vector<core::Scalar> input_values;
            input_values.reserve(inputs.size());
            for (core::NodeId parent_id : inputs) {
                input_values.push_back(graph.GetNode(parent_id).Value());
            }

            const core::Scalar result = EvalOp(op, input_values, node.AuxValue());
            node.SetValue(result);
        }

        return graph.GetNode(output_id).Value();
    }

} // namespace ad::ops
