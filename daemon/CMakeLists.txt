project(zealotd)

include(FetchContent)

FetchContent_Declare(
    cpp_httplib
    GIT_REPOSITORY https://github.com/yhirose/cpp-httplib.git
    GIT_TAG v0.15.3
)
FetchContent_MakeAvailable(cpp_httplib)

FetchContent_Declare(
    nlohmann_json
    GIT_REPOSITORY https://github.com/nlohmann/json.git
    GIT_TAG v3.12.0
)
FetchContent_MakeAvailable(nlohmann_json)

file(GLOB_RECURSE ${PROJECT_NAME}_HEADERS *.hpp)
file(GLOB_RECURSE ${PROJECT_NAME}_SOURCES *.cpp)

add_executable(${PROJECT_NAME} ${${PROJECT_NAME}_HEADERS} ${${PROJECT_NAME}_SOURCES})

target_compile_features(${PROJECT_NAME} PRIVATE cxx_std_20)

target_include_directories(${PROJECT_NAME} PRIVATE ${cpp_httplib_SOURCE_DIR})

target_include_directories(${PROJECT_NAME} PRIVATE ../ext/sqlite3)
target_link_libraries(${PROJECT_NAME} PRIVATE sqlite3 nlohmann_json::nlohmann_json)