#include "ad/tracer/graph_stack.hpp"

#include <stdexcept>
#include <utility>
#include <vector>

namespace ad::tracer {

namespace {

std::vector<std::shared_ptr<core::Graph>>& GetStack() {
    thread_local std::vector<std::shared_ptr<core::Graph>> stack;
    return stack;
}

} // namespace

std::shared_ptr<core::Graph> ActiveGraph() {
    auto& stack = GetStack();
    if (stack.empty()) {
        return nullptr;
    }
    return stack.back();
}

std::shared_ptr<core::Graph> RequireActiveGraph() {
    auto graph = ActiveGraph();
    if (!graph) {
        throw std::logic_error(
            "tracer::RequireActiveGraph: нет активного графа на стеке");
    }
    return graph;
}

GraphScope::GraphScope(std::shared_ptr<core::Graph> graph) : active_(false) {
    if (!graph) {
        throw std::invalid_argument(
            "tracer::GraphScope: попытка активировать пустой указатель на граф");
    }
    GetStack().push_back(std::move(graph));
    active_ = true;
}

GraphScope::~GraphScope() {
    if (active_) {
        GetStack().pop_back();
    }
}

} // namespace ad::tracer
