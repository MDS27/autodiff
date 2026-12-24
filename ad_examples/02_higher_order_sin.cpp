#include "examples.hpp"

#include "ad/api/grad_tracer.hpp"
#include "ad/ops/ops.hpp"
#include "ad/tracer/graph_stack.hpp"
#include "ad/tracer/tracer.hpp"

#include <iomanip>
#include <iostream>
#include <vector>

namespace ad::examples {

    int RunHigherOrderSin() {
        std::cout << "[02_higher_order_sin] Производные высшего порядка\n";

        auto graph = std::make_shared<core::Graph>();
        tracer::GraphScope scope(graph);

        const double x_val = 0.8;
        const tracer::Tracer x = tracer::Tracer::Input(x_val);
        const tracer::Tracer y = tracer::Sin(x);

        const tracer::Tracer dy = api::GradTracer(y, x);
        const tracer::Tracer d2y = api::GradTracer(dy, x);
        const tracer::Tracer d3y = api::GradTracer(d2y, x);

        std::cout << "1. Sin(x), (x = " << x_val << "):\n"
            << std::fixed << std::setprecision(6)
            << "  y   = sin(x)  = " << ops::Evaluate(*graph, y.Id()) << "\n"
            << "  y'  = cos(x)  = " << ops::Evaluate(*graph, dy.Id()) << "\n"
            << "  y'' = -sin(x) = " << ops::Evaluate(*graph, d2y.Id()) << "\n"
            << "  y'''= -cos(x) = " << ops::Evaluate(*graph, d3y.Id()) << "\n";

        // Проверка симметричного Hessian на функции cos(x + 2 * y)
        auto graph2 = std::make_shared<core::Graph>();
        tracer::GraphScope scope2(graph2);

        const double u_val = 1.5;
        const double v_val = 0.5;
        const tracer::Tracer u = tracer::Tracer::Input(u_val);
        const tracer::Tracer v = tracer::Tracer::Input(v_val);
        const tracer::Tracer f = tracer::Cos(u + 2 * v);
        const auto H = api::Hessian(f, { u, v });

        const double h00 = ops::Evaluate(*graph2, H[0][0].Id());
        const double h01 = ops::Evaluate(*graph2, H[0][1].Id());
        const double h10 = ops::Evaluate(*graph2, H[1][0].Id());
        const double h11 = ops::Evaluate(*graph2, H[1][1].Id());

        const double c = -std::cos(u_val + 2.0 * v_val);

        std::cout << "\n2. Hessian для f(u, v) = cos(u + 2 * v) в точке (" << u_val << ", " << v_val << ")\n"
            << std::fixed << std::setprecision(6)
            << "  H[0][0] (d2f/du2)   = " << h00 << " | эталон = " << c << " (Id = " << H[0][0].Id() << ")\n"
            << "  H[0][1] (d2f/dudv)  = " << h01 << " | эталон = " << (2.0 * c) << " (Id = " << H[0][1].Id() << ")\n"
            << "  H[1][0] (d2f/dvdu)  = " << h10 << " | эталон = " << (2.0 * c) << " (Id = " << H[1][0].Id() << ")\n"
            << "  H[1][1] (d2f/dv2)   = " << h11 << " | эталон = " << (4.0 * c) << " (Id = " << H[1][1].Id() << ")\n\n";
        return 0;
    }

} // namespace ad::examples
