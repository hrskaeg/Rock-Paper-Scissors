add_library(rps_lib game.cpp)
target_include_directories(rps_lib PUBLIC ${PROJECT_SOURCE_DIR}/include)

add_executable(rps main.cpp)
target_link_libraries(rps PRIVATE rps_lib)