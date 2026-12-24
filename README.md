# \# AutoDiff

# 

# C++20 библиотека автоматического дифференцирования на базе DAG с поддержкой символического дифференцирования высших порядков и фасадом `ad::api`.

# 

# \## Структура проекта

# 

# \- `AutoDiff/` — статическая библиотека (`AutoDiff.vcxproj`): ядро графа, трассировщик, вычисление операций, обратный проход и фасад `ad::api`.

# \- `ad\_examples/` — консольное приложение (`ad\_examples.vcxproj`) с примерами:

# &#x20; - `01\_basic\_grad.cpp` — градиент функции двух переменных через `ad::api::Gradient`;

# &#x20; - `02\_higher\_order\_sin.cpp` — каскад производных `sin(x)` и проверка симметричного `Hessian` для `cos(u + 2v)`;

# &#x20; - `03\_pinn\_heat\_residual.cpp` — невязка одномерного уравнения теплопроводности $\\partial\_t u - \\alpha \\partial\_{xx} u = 0$.

# \- `AutoDiff.slnx` — решение Visual Studio.

# 

# \## Сборка и запуск

# Проект собирается через CMake (C++20) без привязки к файлам решения Visual Studio.

# Через терминал (Windows / Linux / macOS)
# cmake -S . -B build
# cmake --build build --config Release --parallel

# Запуск примеров:

# Windows (MSVC / multi-config):
# .\build\Release\ad_examples.exe
# Linux / macOS (или single-config генераторы):
# ./build/ad_examples

# Для отладочной сборки замените Release на Debug (и путь к бинарнику на .\build\Debug\ad_examples.exe при необходимости).


