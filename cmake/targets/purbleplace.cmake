add_library(purble_objects OBJECT
    src/purbleplace/card.cpp
    src/purbleplace/board.cpp
    src/purbleplace/sneakpeakarea.cpp
    src/purbleplace/engine.cpp
    src/purbleplace/state.cpp
    src/purbleplace/xmlnode.cpp
    src/purbleplace/serializabledata.cpp
    src/purbleplace/concentration.cpp
    src/purbleplace/conuiloader.cpp
    src/purbleplace/nodebase.cpp
    src/purbleplace/conrounddata.cpp
    src/purbleplace/congeneraldata.cpp
    src/purbleplace/buildapurble.cpp
    src/purbleplace/comfycakes.cpp
    src/purbleplace/facefeaturesprite.cpp
    src/purbleplace/cake.cpp
    src/purbleplace/buildapurbleuiloader.cpp
    src/purbleplace/buttontool.cpp
    src/purbleplace/cakescreen.cpp
    src/purbleplace/cardbacks.cpp
    src/purbleplace/colorcountwidget.cpp
    src/purbleplace/comfycakesuiloader.cpp
    src/purbleplace/conjar.cpp
    src/purbleplace/conprogressmeter.cpp
    src/purbleplace/conveyorbelt.cpp
    src/purbleplace/curtain.cpp
    src/purbleplace/face.cpp
    src/purbleplace/facefeaturebutton.cpp
    src/purbleplace/facefeaturecheckbox.cpp
    src/purbleplace/featureset.cpp
    src/purbleplace/guessbutton.cpp
    src/purbleplace/historyslotwidget.cpp
    src/purbleplace/historywindow.cpp
    src/purbleplace/layer.cpp
    src/purbleplace/purbleplacemovie.cpp
    src/purbleplace/purbleplaceuiloader.cpp
    src/purbleplace/shelf.cpp
    src/purbleplace/sparks.cpp
    src/purbleplace/stage.cpp
    src/purbleplace/tool.cpp
    src/purbleplace/toolbatter.cpp
    src/purbleplace/tooldecoration.cpp
    src/purbleplace/toolfilling.cpp
    src/purbleplace/toolfinaltouch.cpp
    src/purbleplace/toolicing.cpp
    src/purbleplace/toolpan.cpp
    src/purbleplace/constructors.cpp
    src/purbleplace/destructors.cpp
    src/purbleplace/particles.cpp
    src/purbleplace/timebar.cpp
    src/purbleplace/tips.cpp
    src/purbleplace/condifficulty.cpp
    src/purbleplace/purblechef.cpp
    src/purbleplace/professor.cpp
    src/purbleplace/victory.cpp
    src/purbleplace/handlers.cpp
    src/purbleplace/audio.cpp
    src/purbleplace/xmlstash.cpp
)
add_executable(PURBLEPLACE WIN32
    src/purbleplace/main.cpp
    $<TARGET_OBJECTS:runtime>
)

set(PURBLEPLACE_MUI_FILE
    ""
    CACHE FILEPATH "Language resource file to embed in PurblePlace.exe")
if(EXISTS "${PURBLEPLACE_MUI_FILE}")
    configure_file("${PURBLEPLACE_MUI_FILE}" "${CMAKE_CURRENT_BINARY_DIR}/PurblePlace.mui" COPYONLY)
    set(PURBLEPLACE_MUI_EMBED "${CMAKE_CURRENT_BINARY_DIR}/PurblePlace.mui")
    configure_file(src/purbleplace/resources.rc.in
        "${CMAKE_CURRENT_BINARY_DIR}/purbleplace-resources.rc" @ONLY)
    target_sources(PURBLEPLACE PRIVATE "${CMAKE_CURRENT_BINARY_DIR}/purbleplace-resources.rc")
elseif(PURBLEPLACE_MUI_FILE)
    message(FATAL_ERROR "Cannot find the requested Purble Place MUI file")
endif()
set_target_properties(PURBLEPLACE PROPERTIES OUTPUT_NAME PurblePlace)

target_include_directories(purble_objects PRIVATE
    "${CMAKE_SOURCE_DIR}/src/purbleplace"
    "${CMAKE_SOURCE_DIR}/src"
    "${CMAKE_SOURCE_DIR}/src/runtime/oberlib"
    "${CMAKE_SOURCE_DIR}/src/runtime/oberengine")
target_link_libraries(purble_objects PUBLIC oberengine oberlib winmm gdiplus dsound comctl32)
target_link_libraries(PURBLEPLACE PRIVATE purble_objects ntdll)
