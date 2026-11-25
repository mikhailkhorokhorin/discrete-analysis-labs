lab_library(lab8_core
    SOURCES
        src/topological_sort.cpp
        src/ordering.cpp
)

lab_executable(lab8_main
    SOURCES app/main.cpp
    LINK lab8_core
)

lab_executable(lab8_solution
    SOURCES solution.cpp
)

lab_executable(lab8_benchmark
    SOURCES benchmark/benchmark.cpp
    LINK lab8_core
)

lab_tests(lab8_tests
    SOURCES
        tests/topological_sort.cpp
        tests/ordering.cpp
        tests/e2e.cpp
    LINK lab8_core
    BINARIES lab8_main lab8_solution
)
