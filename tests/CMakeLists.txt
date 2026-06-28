add_executable(kesto_tests
    test_parser.cpp
    test_transition.cpp
    test_solver.cpp
)

target_link_libraries(kesto_tests PRIVATE kesto_core)
target_compile_definitions(kesto_tests PRIVATE TEST_MAP_DIR="${CMAKE_CURRENT_SOURCE_DIR}/maps")

add_test(NAME kesto_tests COMMAND kesto_tests)
