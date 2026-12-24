#pragma once

#include "ad/tracer/tracer.hpp"

#include <vector>

namespace ad::api {

    /// @brief Строит символическую частную производную d(output)/d(input) в том же графе.
    tracer::Tracer GradTracer(
        const tracer::Tracer& output,
        const tracer::Tracer& input);

    /// @brief Строит градиент по списку входов.
    std::vector<tracer::Tracer> Gradient(
        const tracer::Tracer& output,
        const std::vector<tracer::Tracer>& inputs);

    /// @brief Строит симметричную матрицу Гессе.
    std::vector<std::vector<tracer::Tracer>> Hessian(
        const tracer::Tracer& output,
        const std::vector<tracer::Tracer>& inputs);

} // namespace ad::api
