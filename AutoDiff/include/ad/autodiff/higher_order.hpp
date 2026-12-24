#pragma once

#include "ad/tracer/tracer.hpp"

#include <vector>

namespace ad::autodiff {

    /// @brief Выполняет символический обратный проход и строит граф производной в том же графе,
    ///        что и output. Результат можно дифференцировать повторно.
    /// @return Вектор символических сопряжённых величин как Tracer.
    std::vector<tracer::Tracer> BackwardSymbolic(
        const tracer::Tracer& output,
        core::Scalar seed = 1.0);

} // namespace ad::autodiff
