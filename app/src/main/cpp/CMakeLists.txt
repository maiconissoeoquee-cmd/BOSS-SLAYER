cmake_minimum_required(VERSION 3.22.1)
project(boss_slayer LANGUAGES CXX)

add_library(boss_slayer SHARED native-lib.cpp)
target_compile_features(boss_slayer PRIVATE cxx_std_17)
find_library(log-lib log)
find_library(gles-lib GLESv3)
target_link_libraries(boss_slayer ${log-lib} ${gles-lib})
