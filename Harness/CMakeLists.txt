add_library(Harness STATIC)

target_sources(Harness
    PRIVATE
        Replay.cpp
        Flags.hpp
    PUBLIC
        FILE_SET HEADERS
        BASE_DIRS ${CMAKE_CURRENT_SOURCE_DIR}
        FILES
            Replay.hpp
)

# Apply warnings to the library
if(MSVC)
    target_compile_options(Harness PRIVATE /W4 /WX)
else()
    target_compile_options(Harness PRIVATE -Wall -Wextra -Werror)
endif()

# Harnes Executable
add_executable(HarnessRunner harness_main.cpp)


target_link_libraries(HarnessRunner PRIVATE Harness)
target_link_libraries(Harness PUBLIC Structures)

if(MSVC)
    target_compile_options(HarnessRunner PRIVATE /W4 /WX)
else()
    target_compile_options(HarnessRunner PRIVATE -Wall -Wextra -Werror)
endif()