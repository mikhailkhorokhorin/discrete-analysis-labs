lab_library(lab7_core
    SOURCES
        src/min_path.cpp
        src/traversal.cpp
)

lab_executable(lab7_main
    SOURCES app/main.cpp
    LINK lab7_core
)

lab_executable(lab7_solution
    SOURCES solution.cpp
)

lab_executable(lab7_benchmark
    SOURCES benchmark/benchmark.cpp
    LINK lab7_core
)

lab_tests(lab7_tests
    SOURCES
        tests/min_path.cpp
        tests/traversal.cpp
        tests/e2e.cpp
    LINK lab7_core
    BINARIES lab7_main lab7_solution
)
