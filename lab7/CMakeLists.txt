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
