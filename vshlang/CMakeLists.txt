include(FetchContent)
FetchContent_Declare(
    vshlog
    GIT_REPOSITORY https://github.com/Carlos61116/vshlog.git
    GIT_TAG main
)
FetchContent_MakeAvailable(vshlog)


include(FetchContent)
FetchContent_Declare(
    json
    GIT_REPOSITORY https://github.com/nlohmann/json.git
    GIT_TAG v3.11.3
    GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(json)

add_executable(vshlang "src/vshlang.cpp" "include/vshlang/vshrandom.h" "src/vshrandom.cpp" "include/vshlang/vshphoeme.h" "src/vshphoeme.cpp" "include/vshlang/vshconcept.h" "src/vshconcept.cpp" "include/vshlang/vshfile.h" "src/vshfile.cpp")

target_link_libraries(vshlang PRIVATE vshlog)

target_link_libraries(vshlang PRIVATE nlohmann_json::nlohmann_json)

target_include_directories(vshlang PUBLIC include)

add_custom_command(
    TARGET vshlang POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_SOURCE_DIR}/vshlang/data
        $<TARGET_FILE_DIR:vshlang>/data
)

set_property(TARGET vshlang PROPERTY CXX_STANDARD 20)
