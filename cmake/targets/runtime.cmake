add_library(oberlib STATIC src/runtime/oberlib/logging.cpp src/runtime/oberlib/dialog.cpp src/runtime/oberlib/load_game.cpp src/runtime/oberlib/reset_statistics.cpp src/runtime/oberlib/filestream.cpp src/runtime/oberlib/str.cpp)

add_library(oberengine STATIC src/runtime/oberengine/graphics.cpp src/runtime/oberengine/sheet.cpp src/runtime/oberengine/sprite.cpp)

set(RUNTIME_SOURCES
    src/runtime/core/allocation.cpp
    src/runtime/audio/audio.cpp
    src/runtime/core/containers.cpp
    src/runtime/core/engine.cpp
    src/runtime/core/gamewindow.cpp
    src/runtime/core/menu.cpp
    src/runtime/core/nodebase.cpp
    src/runtime/core/particles.cpp
    src/runtime/core/resources.cpp
    src/runtime/core/serializabledata.cpp
    src/runtime/core/startup.cpp
    src/runtime/oberlib/str_ops.cpp
    src/runtime/oberlib/commandline.cpp
    src/runtime/core/state.cpp
    src/runtime/core/timer.cpp
    src/runtime/core/tipmanager.cpp
    src/runtime/core/widgets.cpp
    src/runtime/xml/xmlnode.cpp
    src/runtime/xml/xmlreader.cpp
    src/runtime/xml/xmlstash.cpp
)
add_library(runtime OBJECT ${RUNTIME_SOURCES})


set(RUNTIME_INCLUDES
    "${CMAKE_SOURCE_DIR}/src/purbleplace"
    "${CMAKE_SOURCE_DIR}/src/runtime/oberlib"
    "${CMAKE_SOURCE_DIR}/src/runtime/oberengine"
    "${CMAKE_SOURCE_DIR}/src/runtime"
    "${CMAKE_SOURCE_DIR}/src/runtime/core"
    "${CMAKE_SOURCE_DIR}/src")
target_include_directories(oberlib PRIVATE ${RUNTIME_INCLUDES})
target_include_directories(oberengine PRIVATE ${RUNTIME_INCLUDES})
target_include_directories(runtime PRIVATE ${RUNTIME_INCLUDES})
target_link_libraries(oberengine PUBLIC cabinet ole32 gdiplus d3d9)
