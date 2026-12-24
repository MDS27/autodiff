#include "ad/api/grad_tracer.hpp"

#include "ad/autodiff/higher_order.hpp"
#include "ad/tracer/graph_stack.hpp"

#include <stdexcept>

namespace ad::api {

    namespace {

        std::shared_ptr<core::Graph> RequireSameGraph(
            const tracer::Tracer& output,
            const tracer::Tracer& input) {
            auto graph = output.GraphPtr();
            if (!graph) {
                throw std::logic_error("ad::api: output не привязан к графу");
            }
            if (graph != input.GraphPtr()) {
                throw std::logic_error("ad::api: output и input принадлежат разным графам");
            }
            return graph;
        }

        std::shared_ptr<core::Graph> RequireSameGraphAll(
            const tracer::Tracer& output,
            const std::vector<tracer::Tracer>& inputs) {
            auto graph = output.GraphPtr();
            if (!graph) {
                throw std::logic_error("ad::api: output не привязан к графу");
            }
            for (const auto& x : inputs) {
                if (graph != x.GraphPtr()) {
                    throw std::logic_error("ad::api: один из inputs принадлежит другому графу");
                }
            }
            return graph;
        }

    } // namespace

    tracer::Tracer GradTracer(
        const tracer::Tracer& output,
        const tracer::Tracer& input) {
        auto graph = RequireSameGraph(output, input);
        tracer::GraphScope scope(graph);

        const auto adjoints = autodiff::BackwardSymbolic(output, 1.0);
        if (input.Id() >= adjoints.size()) {
            throw std::out_of_range("ad::api::GradTracer: input создан позже output-графа");
        }
        return adjoints[input.Id()];
    }

    std::vector<tracer::Tracer> Gradient(
        const tracer::Tracer& output,
        const std::vector<tracer::Tracer>& inputs) {
        if (inputs.empty()) {
            return {};
        }
        auto graph = RequireSameGraphAll(output, inputs);
        tracer::GraphScope scope(graph);

        const auto adjoints = autodiff::BackwardSymbolic(output, 1.0);

        std::vector<tracer::Tracer> grad;
        grad.reserve(inputs.size());
        for (const auto& x : inputs) {
            if (x.Id() >= adjoints.size()) {
                throw std::out_of_range("ad::api::Gradient: input создан позже output-графа");
            }
            grad.push_back(adjoints[x.Id()]);
        }
        return grad;
    }

    std::vector<std::vector<tracer::Tracer>> Hessian(
        const tracer::Tracer& output,
        const std::vector<tracer::Tracer>& inputs) {
        const std::size_t n = inputs.size();
        if (n == 0) {
            return {};
        }
        auto graph = RequireSameGraphAll(output, inputs);
        tracer::GraphScope scope(graph);

        const std::vector<tracer::Tracer> grad = Gradient(output, inputs);

        std::vector<std::vector<tracer::Tracer>> H(n, std::vector<tracer::Tracer>(n, tracer::Tracer::Const(0.0)));
        for (std::size_t i = 0; i < n; ++i) {
            const auto adjoints = autodiff::BackwardSymbolic(grad[i], 1.0);
            for (std::size_t j = i; j < n; ++j) {
                if (inputs[j].Id() >= adjoints.size()) {
                    throw std::out_of_range("ad::api::Hessian: input создан позже графа grad[i]");
                }
                H[i][j] = adjoints[inputs[j].Id()];
                if (j != i) {
                    H[j][i] = H[i][j];
                }
            }
        }
        return H;
    }

} // namespace ad::api
