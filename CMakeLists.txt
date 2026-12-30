cmake_minimum_required(VERSION 3.20)
project(LineTrack VERSION 0.1 LANGUAGES CXX)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
add_library(linetrack_core
    src/benchmark.cpp
    src/algorithms/example.cpp
    src/algorithms/lhdiff.cpp
    src/algorithms/candidate.cpp)
target_compile_features(linetrack_core PUBLIC cxx_std_20)
target_include_directories(linetrack_core PUBLIC include)
add_executable(linetrack app/main.cpp)
target_link_libraries(linetrack PRIVATE linetrack_core)
include(CTest)
if(BUILD_TESTING)
    add_executable(unit_tests tests/tests.cpp)
    target_link_libraries(unit_tests PRIVATE linetrack_core)
    add_test(NAME contract COMMAND unit_tests)
    foreach(mode IN ITEMS checked all paired)
        set(args example)
        if(mode STREQUAL all)
            list(APPEND args --all)
        elseif(mode STREQUAL paired)
            list(APPEND args position --pair edit)
        endif()
        add_test(NAME ${mode} COMMAND linetrack ${args}
            --data ${PROJECT_SOURCE_DIR}/data/sample --out ${mode})
    endforeach()
    set_tests_properties(checked PROPERTIES PASS_REGULAR_EXPRESSION "2 pairs, 12 labels")
    set_tests_properties(all PROPERTIES PASS_REGULAR_EXPRESSION "3 pairs, 17 labels")
    set_tests_properties(paired PROPERTIES PASS_REGULAR_EXPRESSION "1 pair, 6 labels")
endif()
add_custom_target(eclipse
    COMMAND ${CMAKE_COMMAND} -P "${PROJECT_SOURCE_DIR}/cmake/Eclipse.cmake"
    WORKING_DIRECTORY "${PROJECT_BINARY_DIR}"
    COMMENT "Prepare the optional Eclipse development set")
if(BUILD_TESTING)
    add_test(NAME scores COMMAND linetrack example position
        --data ${PROJECT_SOURCE_DIR}/data/sample --out scores)
    set_tests_properties(scores PROPERTIES PASS_REGULAR_EXPRESSION "position  3/12 .*wins 2  losses 8")
    add_test(NAME missing_pair COMMAND linetrack example
        --data ${PROJECT_SOURCE_DIR}/data/sample --pair nonexistent --out missing)
    set_tests_properties(missing_pair PROPERTIES WILL_FAIL TRUE)
endif()
