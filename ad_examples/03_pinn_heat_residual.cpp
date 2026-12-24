#include "examples.hpp"

#include "ad/api/grad_tracer.hpp"
#include "ad/ops/ops.hpp"
#include "ad/tracer/graph_stack.hpp"
#include "ad/tracer/tracer.hpp"

#include <iomanip>
#include <iostream>
#include <numbers>

namespace ad::examples {

    int RunPinnHeatResidual() {
        std::cout << "[03_pinn_heat_residual] Уравнение теплопроводности:  du/dt = alpha * d2u/dx2\n"
            << "Для точного решения: u(x, t) = sin(pi*x) * exp(-alpha*pi^2*t)\n"
            << "собираем символическую невязку: du/dt - alpha * d2u/dx2 и проверяем, что она ~ 0.\n";

        constexpr double alpha = 0.25;
        const double pi = std::numbers::pi;

        auto graph = std::make_shared<core::Graph>();
        tracer::GraphScope scope(graph);

        const double x_val = 0.4;
        const double t_val = 0.2;
        const tracer::Tracer x = tracer::Tracer::Input(x_val);
        const tracer::Tracer t = tracer::Tracer::Input(t_val);

        const tracer::Tracer u =
            tracer::Sin(tracer::Tracer::Const(pi) * x) *
            tracer::Exp(tracer::Tracer::Const(-alpha * pi * pi) * t);

        const tracer::Tracer du_dt = api::GradTracer(u, t);
        const auto H = api::Hessian(u, { x, t });
        const tracer::Tracer d2u_dx2 = H[0][0];

        const tracer::Tracer residual = du_dt - tracer::Tracer::Const(alpha) * d2u_dx2;

        const double u_val = ops::Evaluate(*graph, u.Id());
        const double ut_val = ops::Evaluate(*graph, du_dt.Id());
        const double uxx_val = ops::Evaluate(*graph, d2u_dx2.Id());
        const double res_val = ops::Evaluate(*graph, residual.Id());

        std::cout << "\nТочка коллокации (x = " << x_val << ", t = " << t_val
            << ", alpha = " << alpha << ").\n"
            << std::fixed << std::setprecision(8)
            << "  u       = " << u_val << "\n"
            << "  du/dt   = " << ut_val << "\n"
            << "  d2u/dx2 = " << uxx_val << "\n"
            << "  residual = " << res_val << "\n";
        return 0;
    }

} // namespace ad::examples
