cmake_minimum_required(VERSION 3.18)
project(Frostbound LANGUAGES CXX)
find_package(SFML 2.6 COMPONENTS graphics window audio system CONFIG REQUIRED)
add_executable(Frostbound src/main.cpp)
target_compile_features(Frostbound PRIVATE cxx_std_17)
target_link_libraries(Frostbound PRIVATE sfml-graphics sfml-window sfml-audio sfml-system)
file(GLOB packs CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/assets/*.zip")
add_custom_command(TARGET Frostbound POST_BUILD
    COMMAND "${CMAKE_COMMAND}" "-DDEST=$<TARGET_FILE_DIR:Frostbound>" -P "${CMAKE_CURRENT_SOURCE_DIR}/unpack.cmake"
    VERBATIM)
set_property(TARGET Frostbound APPEND PROPERTY LINK_DEPENDS "${packs};${CMAKE_CURRENT_SOURCE_DIR}/unpack.cmake")
