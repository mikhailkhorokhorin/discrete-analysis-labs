lab_library(coursework_core
    SOURCES
        src/suffix_array.cpp
        src/max_tree.cpp
        src/encoder.cpp
        src/decoder.cpp
        src/triplet_io.cpp
)

lab_executable(coursework_main
    SOURCES app/main.cpp
    LINK coursework_core
)

lab_executable(coursework_solution
    SOURCES solution.cpp
)

lab_executable(coursework_benchmark
    SOURCES benchmark/benchmark.cpp
    LINK coursework_core
)

lab_tests(coursework_tests
    SOURCES
        tests/suffix_array.cpp
        tests/max_tree.cpp
        tests/encoder.cpp
        tests/decoder.cpp
        tests/triplet_io.cpp
        tests/e2e.cpp
    LINK coursework_core
    BINARIES coursework_main coursework_solution
)
