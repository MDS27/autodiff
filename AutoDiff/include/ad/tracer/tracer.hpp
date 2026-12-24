#pragma once

#include "ad/core/graph.hpp"
#include "ad/core/types.hpp"

#include <memory>

namespace ad::tracer {

    /// @brief Символическая обёртка над узлом активного вычислительного графа.
    class Tracer {
    public:
        Tracer(std::shared_ptr<core::Graph> graph, core::NodeId node_id);

        static Tracer Input(core::Scalar value);
        static Tracer Const(core::Scalar value);

        std::shared_ptr<core::Graph> GraphPtr() const;
        core::NodeId Id() const;

        core::Scalar Value() const;
        bool HasValue() const;

    private:
        std::shared_ptr<core::Graph> graph_;
        core::NodeId node_id_;
    };

    // Унарные и бинарные операторы для Tracer.
    Tracer operator-(const Tracer& x);

    Tracer operator+(const Tracer& lhs, const Tracer& rhs);
    Tracer operator-(const Tracer& lhs, const Tracer& rhs);
    Tracer operator*(const Tracer& lhs, const Tracer& rhs);
    Tracer operator/(const Tracer& lhs, const Tracer& rhs);

    // Перегрузки со скалярами.
    Tracer operator+(const Tracer& lhs, core::Scalar rhs);
    Tracer operator+(core::Scalar lhs, const Tracer& rhs);
    Tracer operator-(const Tracer& lhs, core::Scalar rhs);
    Tracer operator-(core::Scalar lhs, const Tracer& rhs);
    Tracer operator*(const Tracer& lhs, core::Scalar rhs);
    Tracer operator*(core::Scalar lhs, const Tracer& rhs);
    Tracer operator/(const Tracer& lhs, core::Scalar rhs);
    Tracer operator/(core::Scalar lhs, const Tracer& rhs);

    // Элементарные функции.
    Tracer Sin(const Tracer& x);
    Tracer Cos(const Tracer& x);
    Tracer Exp(const Tracer& x);
    Tracer Log(const Tracer& x);
    Tracer Tanh(const Tracer& x);
    Tracer Pow(const Tracer& base, core::Scalar exponent);

} // namespace ad::tracer
