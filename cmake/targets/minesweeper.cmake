add_library(minesweeper_objects OBJECT
    src/minesweeper/board.cpp
    src/minesweeper/difficulty.cpp
    src/minesweeper/util.cpp
    src/minesweeper/minesweeper_const.cpp
    src/minesweeper/mslog.cpp
    src/minesweeper/highscore.cpp
    src/minesweeper/gamestat.cpp
    src/minesweeper/gamestats.cpp
    src/minesweeper/serialxml.cpp
    src/minesweeper/stash.cpp
    src/minesweeper/strings.cpp
    src/minesweeper/delayedexplosion.cpp
    src/minesweeper/uiboardcanvas.cpp
    src/minesweeper/uitile.cpp
    src/minesweeper/uidialogs.cpp
    src/minesweeper/minesweeper.cpp
    src/minesweeper/globals.cpp
    src/minesweeper/game.cpp
    src/minesweeper/floorf.cpp
    src/minesweeper/runtime_support.cpp
    src/runtime/oberlib/shared_dialogs.cpp
)
add_library(minesweeper_runtime OBJECT
    src/runtime/core/allocation.cpp
    src/runtime/audio/audio.cpp
    src/runtime/core/engine.cpp
    src/runtime/core/gamewindow.cpp
    src/runtime/core/nodebase.cpp
    src/runtime/core/particles.cpp
    src/runtime/core/resources.cpp
    src/runtime/core/startup.cpp
    src/runtime/core/state.cpp
    src/runtime/core/timer.cpp
    src/runtime/core/tipmanager.cpp
    src/runtime/xml/xmlnode.cpp
    src/runtime/xml/xmlreader.cpp
    src/runtime/xml/xmlstash.cpp
    src/runtime/oberlib/str_ops.cpp
    src/runtime/oberlib/commandline.cpp
    src/purbleplace/audio.cpp
)
target_compile_definitions(minesweeper_objects PUBLIC MINESWEEPER_TARGET)
target_compile_definitions(minesweeper_runtime PRIVATE MINESWEEPER_TARGET VISTA_RUNTIME_GENERIC)
add_executable(MINESWEEPER WIN32 $<TARGET_OBJECTS:minesweeper_runtime>)
set_target_properties(MINESWEEPER PROPERTIES OUTPUT_NAME MineSweeper)
target_link_libraries(MINESWEEPER PRIVATE minesweeper_objects)

target_include_directories(minesweeper_runtime PRIVATE
    "${CMAKE_SOURCE_DIR}/src/minesweeper"
    "${CMAKE_SOURCE_DIR}/src/purbleplace"
    "${CMAKE_SOURCE_DIR}/src"
    "${CMAKE_SOURCE_DIR}/src/runtime/oberlib"
    "${CMAKE_SOURCE_DIR}/src/runtime/oberengine")
target_include_directories(minesweeper_objects PRIVATE
    "${CMAKE_SOURCE_DIR}/src/minesweeper"
    "${CMAKE_SOURCE_DIR}/src/purbleplace"
    "${CMAKE_SOURCE_DIR}/src"
    "${CMAKE_SOURCE_DIR}/src/runtime/oberlib"
    "${CMAKE_SOURCE_DIR}/src/runtime/oberengine")
target_link_libraries(minesweeper_objects PUBLIC oberlib)
target_link_libraries(MINESWEEPER PRIVATE ntdll secur32 shell32)
target_link_libraries(minesweeper_objects PUBLIC oberengine msimg32 comctl32 dsound winmm secur32)
