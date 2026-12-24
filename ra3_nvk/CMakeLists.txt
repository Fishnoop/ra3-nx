# Red Alert 3 für die Switch: das Xenos-Plugin des SDK mit eigener deko3D-Ausgabe, wahlweise Vulkan (NVK).
cmake_minimum_required(VERSION 3.25)
project(ra3 LANGUAGES C CXX)
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
# Die frühe Registervergabe von devkitA64-GCC übersetzt NEON-Tabellenzugriffe (lvsl/vperm) falsch, z. B. in den
# Texturkopien (gefunden in peggle2-nx, fh1-nx). Gilt für Spielcode, SDK und den LTO-Schritt.
add_compile_options(-mearly-ra=none)
add_link_options(-mearly-ra=none)
# Die deko3D-Ausgabe (src/gpu, nach dem LEGO-Batman-Port und cvhd-recomp) wird Teil des GPU-Plugins.
set(REXGPU_XENOS_EXTRA_SOURCES
    "${CMAKE_CURRENT_SOURCE_DIR}/src/gpu/trace_backend.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/gpu/deko3d_backend.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/gpu/cvhd_host_stubs.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/switch/host/ra3_menue.cpp")
include(generated/rexglue.cmake)
add_executable(ra3 src/main.cpp src/speicherpruefung.c src/ra3_aufloesung.cpp src/ra3_spielstand.cpp)
rexglue_setup_target(ra3 GPU_PLUGINS xenos)
target_link_libraries(rexgpu-xenos PRIVATE deko3d)
target_compile_definitions(rexgpu-xenos PRIVATE LEGOBATMAN_RELEASE=1)
rexglue_switch_add_nro(ra3 NAME "Red Alert 3" AUTHOR "Testlauf" VERSION "0.18.0"
    ICON "${CMAKE_CURRENT_SOURCE_DIR}/assets/icon.jpg")
set_property(SOURCE ${CMAKE_CURRENT_SOURCE_DIR}/generated/default/ra3_register.cpp
    APPEND PROPERTY COMPILE_OPTIONS "-O0")

# LTO für den übersetzten Spielcode: zusammen mit tools/llamadas_directas.py (nach jedem Codegen ausführen) kann GCC kleine
# Spielfunktionen in ihre Aufrufer einbauen. ra3_register.cpp bleibt außen vor (-O0, nur eine Tabelle).
option(RA3_LTO "Spielcode mit LTO bauen" ON)
if(RA3_LTO)
    target_compile_options(ra3_recomp PRIVATE -flto -fno-fat-lto-objects)
    target_link_options(ra3 PRIVATE -flto=3 -flto-partition=balanced)
    set_property(SOURCE ${CMAKE_CURRENT_SOURCE_DIR}/generated/default/ra3_register.cpp
        APPEND PROPERTY COMPILE_OPTIONS "-fno-lto")
endif()

# Die vorab übersetzten Shader (DKSH) kommen als romfs in die NRO; sie wird dafür ein zweites Mal gepackt.
set(RA3_ROMFS "" CACHE PATH "Ordner mit shaders/*.dksh")
if(RA3_ROMFS)
    find_program(RA3_ELF2NRO elf2nro HINTS "${DEVKITPRO}/tools/bin" NO_DEFAULT_PATH REQUIRED)
    add_custom_command(TARGET ra3 POST_BUILD
        COMMAND "${RA3_ELF2NRO}" "$<TARGET_FILE_DIR:ra3>/ra3.stripped.elf" "$<TARGET_FILE_DIR:ra3>/ra3.nro"
            "--nacp=$<TARGET_FILE_DIR:ra3>/ra3.nacp" "--icon=${CMAKE_CURRENT_SOURCE_DIR}/assets/icon.jpg"
            "--romfsdir=${RA3_ROMFS}"
        VERBATIM)
endif()
