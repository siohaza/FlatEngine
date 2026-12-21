add_library(chess_objects OBJECT
    src/chess/aihash.cpp
    src/chess/aiboard.cpp
    src/chess/aiboard_more.cpp
    src/chess/aiboard_core.cpp
    src/chess/aiboard_tables.cpp
    src/chess/aiboard_eval.cpp
    src/chess/aiboard_moves.cpp
    src/chess/aiboard_search.cpp
    src/chess/aiboard_ai.cpp
    src/chess/board.cpp
    src/chess/piecebase.cpp
    src/chess/piecedata.cpp
    src/chess/gamestate.cpp
    src/chess/player.cpp
    src/chess/player_more.cpp
    src/chess/accessible.cpp
    src/chess/accessiblegame.cpp
    src/chess/button.cpp
    src/chess/tip.cpp
    src/chess/pgnparser.cpp
    src/chess/pgn_more.cpp
    src/chess/array_chess.cpp
    src/chess/prefs.cpp
    src/chess/texture.cpp
    src/chess/animation.cpp
    src/chess/animationmgr.cpp
    src/chess/mesh.cpp
    src/chess/gamerules.cpp
    src/chess/gamerules_more.cpp
    src/chess/text.cpp
    src/chess/camera.cpp
    src/chess/shader.cpp
    src/chess/csound.cpp
    src/chess/decal.cpp
    src/chess/decalmgr.cpp
    src/chess/game.cpp
    src/chess/misc.cpp
    src/chess/str_ops_chess.cpp
    src/chess/chess_globals.cpp
    src/chess/book.cpp
    src/chess/chess.cpp
    src/chess/managers.cpp
    src/chess/mesh_mgr.cpp
    src/chess/move.cpp
    src/chess/dxut.cpp
    src/chess/dxutstate.cpp
    src/chess/dxut_wrappers.cpp
    src/chess/dxut_ui.cpp
    src/chess/dxut_enum.cpp
    src/chess/dxut_enum_more.cpp
    src/chess/dxut_enum_enumerate.cpp
    src/chess/dxut_dialog.cpp
    src/chess/dxut_combos.cpp
    src/chess/dxut_combo_more.cpp
    src/chess/settingsdlg.cpp
    src/chess/settingsdlg_more.cpp
    src/chess/gdiplus_chess.cpp
    src/chess/dxut_shared.cpp
    src/chess/dxut_ime.cpp
    src/chess/dxut_dialog_extra.cpp
    src/chess/dxut_dialog_extra2.cpp
    src/chess/dxut_draw.cpp
    src/chess/dxut_controls.cpp
    src/chess/dxut_controls_impl.cpp
    src/chess/dxut_controls_render.cpp
    src/chess/dxut_res.cpp
    src/chess/dxut_extra.cpp
    src/chess/dxut_device.cpp
    src/chess/dxut_env.cpp
    src/chess/sortedlist_chess.cpp
    src/chess/containers_chess.cpp
    src/chess/button_more.cpp
    src/chess/tip_more.cpp
    src/chess/text_more.cpp
    src/chess/game_more.cpp
    src/chess/game_more2.cpp
    src/chess/game_render.cpp
    src/chess/app_more.cpp
    src/chess/assets.cpp
    src/chess/app_callbacks.cpp
    src/chess/prefs_more.cpp
    src/chess/thread.cpp
    src/runtime/oberlib/str_ops.cpp
    src/runtime/oberlib/shared_dialogs.cpp
    src/runtime/oberlib/commandline.cpp
    src/runtime/xml/xmlnode.cpp
    src/chess/xmlnode_chess.cpp
    src/chess/runtime_support.cpp
)
add_executable(CHESS WIN32 $<TARGET_OBJECTS:chess_objects>)
set_target_properties(CHESS PROPERTIES OUTPUT_NAME Chess)

target_include_directories(chess_objects PRIVATE
    "${CMAKE_SOURCE_DIR}/src/chess"
    "${CMAKE_SOURCE_DIR}/src/runtime/oberlib"
    "${CMAKE_SOURCE_DIR}/src/runtime/oberengine"
    "${CMAKE_SOURCE_DIR}/src"
    "${CMAKE_SOURCE_DIR}/src/purbleplace")
target_link_libraries(CHESS PRIVATE
    ntdll gdiplus usp10 d3d9 comctl32 imm32 version uuid oleacc
    dinput8 dxguid oberlib winmm dsound shell32 ole32 user32 gdi32 cabinet secur32)

if(MSVC)
    if(CMAKE_SIZEOF_VOID_P EQUAL 8)
        set(dx_arch x64)
    else()
        set(dx_arch x86)
    endif()
    set(bundled_dxsdk "${CMAKE_SOURCE_DIR}/3rdparty/dxsdk")
    find_path(D3DX9_INCLUDE_DIR d3dx9.h HINTS "${DXSDK_DIR}" ENV DXSDK_DIR "${bundled_dxsdk}" PATH_SUFFIXES Include REQUIRED)
    find_library(D3DX9_LIBRARY d3dx9 HINTS "${DXSDK_DIR}" ENV DXSDK_DIR "${bundled_dxsdk}" PATH_SUFFIXES Lib/${dx_arch} REQUIRED)
    target_include_directories(chess_objects PRIVATE "${D3DX9_INCLUDE_DIR}")
    target_link_libraries(CHESS PRIVATE "${D3DX9_LIBRARY}")
else()
    target_link_libraries(CHESS PRIVATE d3dx9)
endif()
