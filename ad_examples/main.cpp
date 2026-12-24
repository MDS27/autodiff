#include "examples.hpp"

#include <iostream>
#include <string_view>

#ifdef _WIN32
#include <windows.h>
#endif
#include <clocale>

void InitConsoleUtf8() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif
    std::setlocale(LC_ALL, ".UTF-8");
}

int main(int argc, char** argv) {
    InitConsoleUtf8();

    const std::string_view mode = (argc > 1) ? argv[1] : "all";

    if (mode == "01" || mode == "basic") {
        return ad::examples::RunBasicGrad();
    }
    if (mode == "02" || mode == "higher_order") {
        return ad::examples::RunHigherOrderSin();
    }
    if (mode == "03" || mode == "pinn") {
        return ad::examples::RunPinnHeatResidual();
    }
    if (mode == "all") {
        if (int rc = ad::examples::RunBasicGrad(); rc != 0) return rc;
        if (int rc = ad::examples::RunHigherOrderSin(); rc != 0) return rc;
        if (int rc = ad::examples::RunPinnHeatResidual(); rc != 0) return rc;
        return 0;
    }

    std::cerr << "Usage: ad_examples [all|01|02|03]\n";
    return 1;
}
