cmake_minimum_required(VERSION 3.25)
project(ra3 LANGUAGES C CXX)
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
# Die deko3d-Bildausgabe läuft hier über einen OpenGL-Ersatz für libdeko3d (src/gpu/dk_gl).
set(RA3_GPU "${CMAKE_CURRENT_SOURCE_DIR}/../ra3_nvk/src/gpu")
set(REXGPU_XENOS_EXTRA_SOURCES "${RA3_GPU}/trace_backend.cpp" "${RA3_GPU}/deko3d_backend.cpp" "${RA3_GPU}/dk_gl/dk_gl_shim.cpp"
    "${RA3_GPU}/../../switch/host/ra3_menue.cpp")
include(generated/rexglue.cmake)
add_executable(ra3 src/main.cpp src/ra3_aufloesung.cpp src/ra3_spielstand.cpp)
rexglue_setup_target(ra3 GPU_PLUGINS xenos)
target_link_libraries(rexgpu-xenos PRIVATE EGL GL)
