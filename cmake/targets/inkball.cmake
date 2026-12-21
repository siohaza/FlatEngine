add_library(inkball_objects OBJECT
    src/inkball/inkball.cpp
    src/inkball/board_helpers.cpp
    src/inkball/gameutilities.cpp
    src/inkball/displaymsg.cpp
    src/inkball/helpers.cpp
    src/inkball/inkcompat.cpp
    src/inkball/boarddata.cpp
    src/inkball/array.cpp
)
target_compile_definitions(inkball_objects PRIVATE INKBALL_TARGET)
add_executable(INKBALL WIN32 $<TARGET_OBJECTS:inkball_objects>)
set_target_properties(INKBALL PROPERTIES OUTPUT_NAME inkball)

target_include_directories(inkball_objects PRIVATE
    "${CMAKE_SOURCE_DIR}/src/inkball"
    "${CMAKE_SOURCE_DIR}/src")
target_link_libraries(inkball_objects PUBLIC ddraw winmm)
target_link_libraries(INKBALL PRIVATE ntdll user32 shell32 gdi32 ddraw winmm)
if(MINGW)
    target_link_options(INKBALL PRIVATE -municode)
endif()

set(INKBALL_IKL_FILE "" CACHE FILEPATH "InkBall board data (IKL resource 20001)")
set(INKBALL_BITMAP_FILE "" CACHE FILEPATH "InkBall game pieces bitmap (BITMAP resource 501)")
set(INKBALL_ICON_FILE "" CACHE FILEPATH "InkBall application icon group (ICON resource 101)")
if(NOT INKBALL_IKL_FILE)
    set(INKBALL_IKL_FILE "${CMAKE_CURRENT_SOURCE_DIR}/src/inkball/boards.ikl")
endif()
if(NOT INKBALL_BITMAP_FILE)
    set(INKBALL_BITMAP_FILE "${CMAKE_CURRENT_SOURCE_DIR}/src/inkball/inkball.bmp")
endif()
file(SIZE "${INKBALL_IKL_FILE}" board_bytes)
if(NOT board_bytes EQUAL 334980)
    message(FATAL_ERROR "Expected 334980 bytes in the Vista InkBall IKL resource")
endif()
set(INKBALL_IKL_EMBED "${CMAKE_CURRENT_BINARY_DIR}/inkball.ikl")
set(INKBALL_BITMAP_EMBED "${CMAKE_CURRENT_BINARY_DIR}/inkball.bmp")
configure_file("${INKBALL_IKL_FILE}" "${INKBALL_IKL_EMBED}" COPYONLY)
configure_file("${INKBALL_BITMAP_FILE}" "${INKBALL_BITMAP_EMBED}" COPYONLY)
if(NOT INKBALL_ICON_FILE)
    set(INKBALL_ICON_FILE "${CMAKE_CURRENT_SOURCE_DIR}/src/inkball/inkball.ico")
endif()
set(INKBALL_ICON_EMBED "${CMAKE_CURRENT_BINARY_DIR}/inkball.ico")
configure_file("${INKBALL_ICON_FILE}" "${INKBALL_ICON_EMBED}" COPYONLY)
configure_file(src/inkball/resources.rc.in "${CMAKE_CURRENT_BINARY_DIR}/inkball-resources.rc" @ONLY)
target_sources(INKBALL PRIVATE "${CMAKE_CURRENT_BINARY_DIR}/inkball-resources.rc")
