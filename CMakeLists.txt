cmake_minimum_required(VERSION 3.25)
project(uin_campus LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(uincampus_core
    src/version.cpp
    src/regles.cpp
    src/saisie.cpp
    src/calculs.cpp
    src/personne.cpp
    src/note.cpp
    src/ue.cpp
    src/etudiant.cpp
    src/enseignant.cpp
    src/administratif.cpp
    src/evaluation.cpp
)

target_include_directories(uincampus_core PUBLIC include)
target_compile_options(uincampus_core PRIVATE -Wall -Wextra -Wpedantic)

add_executable(tp12_moniteur tp12/main_tp12.cpp)
target_compile_options(tp12_moniteur PRIVATE -Wall -Wextra -Wpedantic)

