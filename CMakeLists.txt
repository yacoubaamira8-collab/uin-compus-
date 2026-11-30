cmake_minimun_required(VERSION 3.25)
projet(uin-campus LANGUAGES CXX)

set(CMAKE_CXX_STANDAR 23)
set(CMAKE_CXX_STANDAR_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(uincampus_core)
    src/version.cpp
    src/regles.cpp
    src/saisie.cpp
    src/calculs.cpp
    src/note.cpp
    src/ue.cpp
    src/etudiant.cpp
)
target_include_directories(uincampus_core PUBLIC includ)
target_compile_options(uincampus_core PRIVATE -wall -wextra -wpedantic)
add_executable(uin-campus app/main.cpp)
target_link_libraries(uin-campus PRIVATE uincampus_core)
add_executable(tp8_traceur tp8/main_tp8.cpp)
target_compile_option(tp8_traceur PRIVATE -wall -wextra -wpedantic)

