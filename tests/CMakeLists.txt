add_executable(rps_tests test_game.cpp)
target_link_libraries(rps_tests PRIVATE rps_lib)

add_test(NAME rps_tests COMMAND rps_tests)