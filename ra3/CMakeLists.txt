# ra3 - ReXGlue Recompiled Project
#
# SDK boilerplate lives in generated/rexglue.cmake.

cmake_minimum_required(VERSION 3.25)
project(ra3 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(generated/rexglue.cmake)

# Sources
set(RA3_SOURCES
    src/main.cpp
    src/ra3_gpu.cpp
    src/ra3_shaders.cpp
    src/ra3_traductor.cpp  # XenosRecomp's GLSL mode, built in (one file: its defines shape its classes)
    ${CMAKE_CURRENT_SOURCE_DIR}/../nfsmw_pal/src/nfsmw_shader_library.cpp  # the library file format
    ${CMAKE_CURRENT_SOURCE_DIR}/../nfsmw_pal/src/nfsmw_nativo_captura.cpp  # PNG captures for testing
)

if(WIN32)
    add_executable(ra3 WIN32 ${RA3_SOURCES})
else()
    add_executable(ra3 ${RA3_SOURCES})
endif()

rexglue_setup_target(ra3)

# The run-time translator's prelude (src/ra3_traductor.cpp): shaders/XenosRecomp/shader_common.glsl as a string,
# rewritten only when the file changes.
set(RA3_PRELUDIO "${CMAKE_CURRENT_SOURCE_DIR}/../shaders/XenosRecomp/shader_common.glsl")
set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${RA3_PRELUDIO}")
file(READ "${RA3_PRELUDIO}" RA3_PRELUDIO_GLSL)
file(CONFIGURE OUTPUT "${CMAKE_CURRENT_BINARY_DIR}/generado/ra3_preludio_glsl.h"
     CONTENT "// Generated from shaders/XenosRecomp/shader_common.glsl by ra3/CMakeLists.txt.\n#pragma once\ninline constexpr char kPreludioGlsl[] = R\"preludio(@RA3_PRELUDIO_GLSL@)preludio\";\n"
     @ONLY)
target_include_directories(ra3 PRIVATE "${CMAKE_CURRENT_BINARY_DIR}/generado")

# deko3d (the Switch build): the SDK's shared presentation layer (sdk/src/ui/deko3d: device, swapchain, presenter,
# ImGui overlay, the uam compile worker). The game's frames come with the renderer.
if(REXGLUE_SWITCH_DEKO3D)
    rexglue_switch_add_deko3d(ra3)
    target_compile_definitions(ra3 PRIVATE RA3_DEKO3D=1)
endif()

# Nintendo Switch: ra3.nro next to the ELF. On the SD card it goes in sdmc:/ra3-nx/ as ra3-nx.nro, beside
# the extracted disc (default.xex and its folders); src/ra3_app.h finds the game there.
# Built with -DREXGLUE_SWITCH_DEKO3D=ON: no Xenos emulation plugin. src/ra3_gpu.cpp stands in for the GPU;
# until the deko3d renderer is in, nothing is drawn and the game's progress is in the log.
if(REXGLUE_PLATFORM_SWITCH)
    # Homebrew menu icon: the game's own title image as a 256x256 JPEG, made from your disc (assets/ is ignored):
    #   rexglue init --project-name x --xex-path X --project-root <tmp> achievements X assets   (writes assets/icons/title.png)
    # then scale icons/title.png to assets/icon.jpg. Without it the NRO gets libnx's default icon.
    set(RA3_ICON "${CMAKE_CURRENT_SOURCE_DIR}/assets/icon.jpg")
    set(RA3_ICON_ARG)
    if(EXISTS "${RA3_ICON}")
        set(RA3_ICON_ARG ICON "${RA3_ICON}")
    endif()
    rexglue_switch_add_nro(ra3
        NAME "Red Alert 3"
        AUTHOR "Testlauf"
        VERSION "0.1.0"
        ${RA3_ICON_ARG})
endif()

# ra3_register.cpp ist nur eine lange Tabelle (46.000 Einträge); GCC braucht dafür mit -O3 über zehn Minuten.
set_property(SOURCE ${CMAKE_CURRENT_SOURCE_DIR}/generated/default/ra3_register.cpp
    APPEND PROPERTY COMPILE_OPTIONS "-O0")
