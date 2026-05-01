cmake_minimum_required(VERSION 3.28)
project(OlProga)

set(CMAKE_CXX_STANDARD 20)

add_executable(OlProga main.cpp
        Proofer_Code.cpp
        Proofer_Code.h
        hierarchy.cpp
        hierarchy.h
        The_Most_Difficult_Number.cpp
        The_Most_Difficult_Number.h
        Conductors.cpp
        Conductors.h
        Protective_Backup_System.cpp
        Protective_Backup_System.h
        Freedom_Of_Choice.cpp
        Freedom_Of_Choice.h
        Sense_Of_Beauty.cpp
        Sense_Of_Beauty.h
)

file(GLOB_RECURSE TIMUS_SOLUTION_SOURCES CONFIGURE_DEPENDS
        "${CMAKE_CURRENT_SOURCE_DIR}/solutions/*/main.cpp"
)

foreach(solution_src ${TIMUS_SOLUTION_SOURCES})
    get_filename_component(solution_dir ${solution_src} DIRECTORY)
    get_filename_component(solution_name ${solution_dir} NAME)
    add_executable(${solution_name} ${solution_src})
endforeach()
