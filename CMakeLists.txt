cmake_minimum_required(VERSION 3.10)
project(EquationSolver VERSION 1.0.0)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Исходные файлы
set(SOURCES
    src/main.cpp
    src/equation_solver.cpp
)

# Исполняемый файл
add_executable(equation_solver ${SOURCES})

# Настройки компиляции
target_include_directories(equation_solver PRIVATE include)

# Документация
find_package(Doxygen)
if(DOXYGEN_FOUND)
    doxygen_add_docs(docs ${PROJECT_SOURCE_DIR})
endif()
