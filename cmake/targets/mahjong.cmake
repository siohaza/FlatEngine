add_library(mahjong_objects OBJECT
    src/mahjong/mahjong.cpp
    src/purbleplace/nodebase.cpp
    src/purbleplace/xmlnode.cpp
    src/purbleplace/state.cpp
    src/mahjong/highscore.cpp
    src/mahjong/gamestat.cpp
    src/mahjong/gamestats.cpp
    src/mahjong/solitaireoptions.cpp
    src/mahjong/solitairetileinfo.cpp
    src/mahjong/enginehandler.cpp
    src/mahjong/serialxml.cpp
    src/mahjong/containers.cpp
    src/mahjong/serialxml_reset.cpp
    src/mahjong/tileanimationmgr.cpp
    src/mahjong/stash.cpp
    src/mahjong/mjlog.cpp
    src/mahjong/tileinfo.cpp
    src/mahjong/runtime_support.cpp
    src/mahjong/uicanvas.cpp
    src/mahjong/uisolitairecanvas.cpp
    src/mahjong/gamesolitaire.cpp
    src/mahjong/tilegrid.cpp
    src/mahjong/tilegrid_covered.cpp
    src/mahjong/tilegrid_stop.cpp
    src/mahjong/tilesolver.cpp
    src/mahjong/math_helpers.cpp
    src/mahjong/widgetloader.cpp
    src/mahjong/dialogs.cpp
    src/mahjong/taskdialogs.cpp
    src/runtime/oberlib/shared_dialogs.cpp
)
add_library(mahjong_runtime OBJECT
    src/runtime/core/allocation.cpp
    src/runtime/audio/audio.cpp
    src/runtime/core/containers.cpp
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
    src/runtime/oberlib/commandline.cpp
    src/runtime/oberlib/str_ops.cpp
    src/purbleplace/audio.cpp
)
target_compile_definitions(mahjong_runtime PRIVATE VISTA_RUNTIME_GENERIC)
add_executable(MAHJONG WIN32 $<TARGET_OBJECTS:mahjong_runtime> $<TARGET_OBJECTS:mahjong_objects>)
set_target_properties(MAHJONG PROPERTIES OUTPUT_NAME Mahjong)

set(MAHJONG_INCLUDE_DIRS
    "${CMAKE_SOURCE_DIR}/src/mahjong"
    "${CMAKE_SOURCE_DIR}/src/runtime/oberlib"
    "${CMAKE_SOURCE_DIR}/src/runtime/oberengine"
    "${CMAKE_SOURCE_DIR}/src/purbleplace"
    "${CMAKE_SOURCE_DIR}/src/runtime/core"
    "${CMAKE_SOURCE_DIR}/src/runtime"
    "${CMAKE_SOURCE_DIR}/src")
target_include_directories(mahjong_objects PRIVATE ${MAHJONG_INCLUDE_DIRS})
target_include_directories(mahjong_runtime PRIVATE ${MAHJONG_INCLUDE_DIRS})
target_link_libraries(MAHJONG PRIVATE
    ntdll ole32 user32 gdi32 shell32 dsound winmm gdiplus comctl32
    oleacc usp10 secur32 oberengine oberlib msimg32)
