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
