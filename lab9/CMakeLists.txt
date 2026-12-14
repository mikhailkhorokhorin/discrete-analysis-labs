lab_library(lab9_core
    SOURCES
        src/bellman_ford.cpp
        src/paths.cpp
)

lab_executable(lab9_main
    SOURCES app/main.cpp
    LINK lab9_core
)

lab_executable(lab9_solution
    SOURCES solution.cpp
)

lab_executable(lab9_benchmark
    SOURCES benchmark/benchmark.cpp
    LINK lab9_core
)

lab_tests(lab9_tests
    SOURCES
        tests/bellman_ford.cpp
        tests/paths.cpp
        tests/e2e.cpp
    LINK lab9_core
    BINARIES lab9_main lab9_solution
)
