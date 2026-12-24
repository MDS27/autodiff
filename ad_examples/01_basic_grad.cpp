#include "examples.hpp"

#include "ad/api/grad_tracer.hpp"
#include "ad/ops/ops.hpp"
#include "ad/tracer/graph_stack.hpp"
#include "ad/tracer/tracer.hpp"

#include <iomanip>
#include <iostream>
#include <vector>

namespace ad::examples {

    int RunBasicGrad() {
        std::cout << "[01_basic_grad] Градиент функции двух переменных \n"
            << "f(x, y) = x^2 * sin(y) + exp(-x * y)\n";

        auto graph = std::make_shared<core::Graph>();
        tracer::GraphScope scope(graph);

        const double x_val = 1.2;
        const double y_val = 0.7;
        const tracer::Tracer x = tracer::Tracer::Input(x_val);
        const tracer::Tracer y = tracer::Tracer::Input(y_val);
        const tracer::Tracer f = x * x * tracer::Sin(y) + tracer::Exp(-x * y);

        std::cout << "x = " << x_val << ", y = " << y_val << ".\n";

        const std::vector<tracer::Tracer> grad = api::Gradient(f, { x, y });

        const double f_val = ops::Evaluate(*graph, f.Id());
        const double df_dx = ops::Evaluate(*graph, grad[0].Id());
        const double df_dy = ops::Evaluate(*graph, grad[1].Id());

        std::cout << std::fixed << std::setprecision(6)
            << "Результат: f = " << f_val
            << ", df/dx = " << df_dx
            << ", df/dy = " << df_dy << "\n\n";
        return 0;
    }

} // namespace ad::examples
