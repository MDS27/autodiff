#pragma once

#include "ad/core/types.hpp"
#include "ad/tracer/tracer.hpp"

#include <cstddef>
#include <functional>
#include <utility>
#include <vector>

namespace ad::api {

    using UnaryTracerFn = std::function<tracer::Tracer(const tracer::Tracer&)>;
    using MultiTracerFn = std::function<tracer::Tracer(const std::vector<tracer::Tracer>&)>;

    /// @brief Вычисляет значение функции и её 1-ю производную по скалярному аргументу x за один проход.
    std::pair<core::Scalar, core::Scalar> ValueAndGrad1D(
        const UnaryTracerFn& func,
        core::Scalar x);

    /// @brief Вычисляет значение функции и её частную 1-ю производную по аргументу argnum.
    std::pair<core::Scalar, core::Scalar> ValueAndGradND(
        const MultiTracerFn& func,
        const std::vector<core::Scalar>& xs,
        std::size_t argnum = 0);

    /// @brief Вычисляет значение функции и полный градиент по всем компонентам вектора xs.
    std::pair<core::Scalar, std::vector<core::Scalar>> ValueAndGradAll(
        const MultiTracerFn& func,
        const std::vector<core::Scalar>& xs);

    /// @brief Возвращает вызываемый объект, вычисляющий 1-ю производную скалярной функции func.
    std::function<core::Scalar(core::Scalar)> Grad(const UnaryTracerFn& func);

    /// @brief Возвращает вызываемый объект, вычисляющий частную производную по аргументу argnum.
    std::function<core::Scalar(const std::vector<core::Scalar>&)> Grad(
        const MultiTracerFn& func,
        std::size_t argnum = 0);

    /// @brief Возвращает вызываемый объект, вычисляющий полный градиент по всем входам.
    std::function<std::vector<core::Scalar>(const std::vector<core::Scalar>&)> GradAll(
        const MultiTracerFn& func);

} // namespace ad::api
