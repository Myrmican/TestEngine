file(GLOB_RECURSE WINDOWS_SOURCES
    CONFIGURE_DEPENDS
    "src/*.cpp"
    "src/*.h"
    "include/*.h"
    "src/*.qss"
    "src/*.qrc"
)

add_executable(ClientWindows WIN32 ${WINDOWS_SOURCES})

target_include_directories(ClientWindows PRIVATE
    ${CMAKE_SOURCE_DIR}/engine/include
    ${CMAKE_SOURCE_DIR}/client/include
    ${CMAKE_SOURCE_DIR}/client/targets/windows/include
)

target_link_libraries(ClientWindows PRIVATE
    EngineCore
    ClientCore
    dwmapi
)