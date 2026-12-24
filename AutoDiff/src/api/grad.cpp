#include "ad/api/grad.hpp"

#include "ad/autodiff/backward.hpp"
#include "ad/core/graph.hpp"
#include "ad/ops/ops.hpp"
#include "ad/tracer/graph_stack.hpp"

#include <memory>
#include <stdexcept>
#include <vector>

namespace ad::api {

    std::pair<core::Scalar, core::Scalar> ValueAndGrad1D(
        const UnaryTracerFn& func,
        core::Scalar x) {
        if (!func) {
            throw std::invalid_argument("api::ValueAndGrad1D: пустая функция");
        }

        auto graph = std::make_shared<core::Graph>();
        tracer::GraphScope scope(graph);

        const tracer::Tracer input = tracer::Tracer::Input(x);
        const tracer::Tracer output = func(input);

        const core::Scalar value = ops::Evaluate(*graph, output.Id());
        const std::vector<core::Scalar> adjoints = autodiff::Backward(*graph, output.Id());

        return { value, adjoints[input.Id()] };
    }

    std::pair<core::Scalar, core::Scalar> ValueAndGradND(
        const MultiTracerFn& func,
        const std::vector<core::Scalar>& xs,
        std::size_t argnum) {
        if (!func) {
            throw std::invalid_argument("api::ValueAndGradND: пустая функция");
        }
        if (xs.empty()) {
            throw std::invalid_argument("api::ValueAndGradND: пустой вектор аргументов");
        }
        if (argnum >= xs.size()) {
            throw std::out_of_range("api::ValueAndGradND: argnum вне диапазона");
        }

        auto graph = std::make_shared<core::Graph>();
        tracer::GraphScope scope(graph);

        std::vector<tracer::Tracer> inputs;
        inputs.reserve(xs.size());
        for (core::Scalar val : xs) {
            inputs.push_back(tracer::Tracer::Input(val));
        }

        const tracer::Tracer output = func(inputs);
        const core::Scalar value = ops::Evaluate(*graph, output.Id());
        const std::vector<core::Scalar> adjoints = autodiff::Backward(*graph, output.Id());

        return { value, adjoints[inputs[argnum].Id()] };
    }

    std::pair<core::Scalar, std::vector<core::Scalar>> ValueAndGradAll(
        const MultiTracerFn& func,
        const std::vector<core::Scalar>& xs) {
        if (!func) {
            throw std::invalid_argument("api::ValueAndGradAll: пустая функция");
        }
        if (xs.empty()) {
            throw std::invalid_argument("api::ValueAndGradAll: пустой вектор аргументов");
        }

        auto graph = std::make_shared<core::Graph>();
        tracer::GraphScope scope(graph);

        std::vector<tracer::Tracer> inputs;
        inputs.reserve(xs.size());
        for (core::Scalar val : xs) {
            inputs.push_back(tracer::Tracer::Input(val));
        }

        const tracer::Tracer output = func(inputs);
        const core::Scalar value = ops::Evaluate(*graph, output.Id());
        const std::vector<core::Scalar> adjoints = autodiff::Backward(*graph, output.Id());

        std::vector<core::Scalar> grad_vec;
        grad_vec.reserve(inputs.size());
        for (const auto& input : inputs) {
            grad_vec.push_back(adjoints[input.Id()]);
        }

        return { value, grad_vec };
    }

    std::function<core::Scalar(core::Scalar)> Grad(const UnaryTracerFn& func) {
        if (!func) {
            throw std::invalid_argument("api::Grad: пустая функция");
        }
        return [func](core::Scalar x) {
            return ValueAndGrad1D(func, x).second;
            };
    }

    std::function<core::Scalar(const std::vector<core::Scalar>&)> Grad(
        const MultiTracerFn& func,
        std::size_t argnum) {
        if (!func) {
            throw std::invalid_argument("api::Grad: пустая функция");
        }
        return [func, argnum](const std::vector<core::Scalar>& xs) {
            return ValueAndGradND(func, xs, argnum).second;
            };
    }

    std::function<std::vector<core::Scalar>(const std::vector<core::Scalar>&)> GradAll(
        const MultiTracerFn& func) {
        if (!func) {
            throw std::invalid_argument("api::GradAll: пустая функция");
        }
        return [func](const std::vector<core::Scalar>& xs) {
            return ValueAndGradAll(func, xs).second;
            };
    }

} // namespace ad::api
