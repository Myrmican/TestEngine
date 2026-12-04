file(GLOB_RECURSE CLIENT_SOURCES
    CONFIGURE_DEPENDS
    "src/*.cpp"
    "src/*.h"
    "include/*.h"
    "src/*.qss"
    "src/*.qrc"
)

add_library(ClientCore STATIC ${CLIENT_SOURCES})

target_include_directories(ClientCore
    PUBLIC
        include
        ${CMAKE_SOURCE_DIR}/engine/include
    PRIVATE
        src
)

target_link_libraries(ClientCore
    PUBLIC
        EngineCore
)

if (WIN32)
    add_subdirectory(targets/windows)
endif()