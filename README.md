## Homework

### Задание 1: Создание CMakeLists.txt для библиотеки formatter


```bash
cd formatter_lib

cat > CMakeLists.txt <<EOF
cmake_minimum_required(VERSION 3.4)
project(formatter_lib)
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
add_library(formatter_lib STATIC \${CMAKE_CURRENT_SOURCE_DIR}/formatter.cpp)
EOF

cmake -B build
cmake --build build
```

```sh
[ 50%] Building CXX object CMakeFiles/formatter_lib.dir/formatter.cpp.o
[100%] Linking CXX static library libformatter_lib.a
[100%] Built target formatter_lib
```

Создаём CMakeLists.txt, библиотеку libformatter_lib.a собрали в директории build

### Задание 2: Создание CMakeLists.txt для библиотеки formatter_ex


```bash
# Переход в директорию formatter_ex_lib
cd ../formatter_ex_lib

# Создание CMakeLists.txt
cat > CMakeLists.txt <<EOF
cmake_minimum_required(VERSION 3.4)
project(formatter_ex_lib)
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_subdirectory(\${CMAKE_CURRENT_SOURCE_DIR}/../formatter_lib formatter_lib_dir)
add_library(formatter_ex_lib STATIC \${CMAKE_CURRENT_SOURCE_DIR}/formatter_ex.cpp)

target_include_directories(formatter_ex_lib PUBLIC
    \${CMAKE_CURRENT_SOURCE_DIR}/../formatter_lib
)

target_link_libraries(formatter_ex_lib formatter_lib)
EOF

# Сборка библиотеки
cmake -B build
cmake --build build
```

Вывод сборки
```
[ 33%] Building CXX object formatter_lib_dir/CMakeFiles/formatter_lib.dir/formatter.cpp.o
[ 66%] Linking CXX static library libformatter_lib.a
[ 66%] Built target formatter_lib
[100%] Building CXX object CMakeFiles/formatter_ex_lib.dir/formatter_ex.cpp.o
[100%] Linking CXX static library libformatter_ex_lib.a
[100%] Built target formatter_ex_lib
```

Собрали библиотеку libformatter_ex_lib.a с использованием библиотеки formatter_lib

### Задание 3: Создание CMakeLists.txt для приложений

Создаём CMakeLists.txt, собираем приложение и запускаем его
```bash
# Переход в директорию hello_world_application
cd ../hello_world_application

# Создание 
cat > CMakeLists.txt <<EOF
cmake_minimum_required(VERSION 3.4)
project(hello_world)
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_subdirectory(\${CMAKE_CURRENT_SOURCE_DIR}/../formatter_ex_lib formatter_ex_lib_dir)
add_executable(hello_world \${CMAKE_CURRENT_SOURCE_DIR}/hello_world.cpp)

target_include_directories(hello_world PUBLIC
    \${CMAKE_CURRENT_SOURCE_DIR}/../formatter_ex_lib
)

target_link_libraries(hello_world formatter_ex_lib)
EOF

# Сборка приложения
cmake -B build
cmake --build build

# Запуск приложения
build/hello_world
```

Вывод сборки
```
[ 33%] Building CXX object formatter_lib_dir/CMakeFiles/formatter_lib.dir/formatter.cpp.o
[ 66%] Linking CXX static library libformatter_lib.a
[ 66%] Built target formatter_lib
[100%] Building CXX object CMakeFiles/hello_world.dir/hello_world.cpp.o
[100%] Linking CXX executable hello_world
[100%] Built target hello_world
```

Вывод программы
```
hello world
```


В коде библиотеки solver_lib необходимо исправить ошибку: добавить библиотеку cmath и убрать std:: перед sqrtf

```bash
cd ../solver_lib

cat > solver.cpp <<EOF
#include "solver.h"
#include <stdexcept>
#include <cmath>

void solve(float a, float b, float c, float& x1, float& x2)
{
    float d = (b * b) - (4 * a * c);

    if (d < 0)
    {
        throw std::logic_error{"error: discriminant < 0"};
    }

    x1 = (-b - sqrtf(d)) / (2 * a);
    x2 = (-b + sqrtf(d)) / (2 * a);
}
EOF


cat > CMakeLists.txt <<EOF
cmake_minimum_required(VERSION 3.4)
project(solver_lib)
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
add_library(solver_lib \${CMAKE_CURRENT_SOURCE_DIR}/solver.cpp)
EOF


cmake -B build
cmake --build build
```

```
[ 50%] Building CXX object CMakeFiles/solver_lib.dir/solver.cpp.o
[100%] Linking CXX static library libsolver_lib.a
[100%] Built target solver_lib
```

Делаем приложение, которое использует библиотеки formatter_ex и solver_lib для решения квадратных уравнений
```bash
# Переход в директорию solver_application
cd ../solver_application

# Создание CMakeLists.txt
cat > CMakeLists.txt <<EOF
cmake_minimum_required(VERSION 3.4)
project(solver)
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_subdirectory(\${CMAKE_CURRENT_SOURCE_DIR}/../formatter_ex_lib formatter_ex_lib_dir)
add_subdirectory(\${CMAKE_CURRENT_SOURCE_DIR}/../solver_lib solver_lib_dir)

add_executable(solver \${CMAKE_CURRENT_SOURCE_DIR}/equation.cpp)

target_include_directories(solver PUBLIC
    \${CMAKE_CURRENT_SOURCE_DIR}/../formatter_ex_lib
    \${CMAKE_CURRENT_SOURCE_DIR}/../solver_lib
)

target_link_libraries(solver formatter_ex_lib solver_lib)
EOF

# Сборка приложения
cmake -B build
cmake --build build
```

```sh
[ 25%] Building CXX object formatter_lib_dir/CMakeFiles/formatter_lib.dir/formatter.cpp.o
[ 50%] Linking CXX static library libformatter_lib.a
[ 50%] Built target formatter_lib
[ 75%] Building CXX object solver_lib_dir/CMakeFiles/solver_lib.dir/solver.cpp.o
[100%] Linking CXX static library libsolver_lib.a
[100%] Built target solver_lib
[100%] Building CXX object CMakeFiles/solver.dir/equation.cpp.o
[100%] Linking CXX executable solver
[100%] Built target solver
```

```
# Запуск приложения с вводом коэффициентов
echo "1 -3 2" | build/solver
```

Вывод программы
```
Equation entered: 1 -3 2
x1 = 2.00, x2 = 1.00
```

### Итоговая структура проекта

```
lab03/
├── formatter_lib/
│   ├── formatter.cpp
│   ├── formatter.h
│   ├── CMakeLists.txt
│   └── build/
│       └── libformatter_lib.a
├── formatter_ex_lib/
│   ├── formatter_ex.cpp
│   ├── formatter_ex.h
│   ├── CMakeLists.txt
│   └── build/
│       └── libformatter_ex_lib.a
├── hello_world_application/
│   ├── hello_world.cpp
│   ├── CMakeLists.txt
│   └── build/
│       └── hello_world
├── solver_lib/
│   ├── solver.cpp
│   ├── solver.h
│   ├── CMakeLists.txt
│   └── build/
│       └── libsolver_lib.a
└── solver_application/
    ├── equation.cpp
    ├── CMakeLists.txt
    └── build/
        └── solver
```
