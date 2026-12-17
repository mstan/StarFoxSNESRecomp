cmake_minimum_required(VERSION 3.20)
project(StarFoxSNESRecomp C CXX)
set(SNESRECOMP_ROOT "${CMAKE_CURRENT_SOURCE_DIR}/snesrecomp" CACHE PATH "snesrecomp checkout")
set(RECOMP_UI_ROOT "${CMAKE_CURRENT_SOURCE_DIR}/recomp-ui" CACHE PATH "recomp-ui checkout")
include("${SNESRECOMP_ROOT}/cmake/SnesGame.cmake")
set(STARFOX_ENHANCED_SOURCE_DIR "${CMAKE_SOURCE_DIR}/third_party/starfox-enhanced" CACHE PATH "Native renderer source dependency")
set(STARFOX_REFERENCE_SOURCES
  "${STARFOX_ENHANCED_SOURCE_DIR}/src/assets/rom.cpp"
  "${STARFOX_ENHANCED_SOURCE_DIR}/src/assets/shape_decoder.cpp"
  "${STARFOX_ENHANCED_SOURCE_DIR}/src/render/background_renderer.cpp"
  "${STARFOX_ENHANCED_SOURCE_DIR}/src/render/face_material.cpp"
  "${STARFOX_ENHANCED_SOURCE_DIR}/src/render/scaled_text_renderer.cpp"
  "${STARFOX_ENHANCED_SOURCE_DIR}/src/render/software_renderer.cpp"
  "${STARFOX_ENHANCED_SOURCE_DIR}/src/render/sprite_renderer.cpp"
  "${STARFOX_ENHANCED_SOURCE_DIR}/src/simulation/math.cpp"
)
add_library(StarFoxEnhancedNativeRenderer OBJECT
  src/starfox_enhanced_native.cpp
  src/gsu/superfx_starfox_raster.cpp
  ${STARFOX_REFERENCE_SOURCES})
target_include_directories(StarFoxEnhancedNativeRenderer PRIVATE
  ${CMAKE_SOURCE_DIR}/src ${CMAKE_SOURCE_DIR}/recomp ${CMAKE_SOURCE_DIR}/third_party
  "${STARFOX_ENHANCED_SOURCE_DIR}/include"
  ${SNESRECOMP_RUNNER_INCLUDE_DIRS})
target_compile_features(StarFoxEnhancedNativeRenderer PRIVATE cxx_std_20)
if(NOT MSVC)
  set_source_files_properties(${STARFOX_REFERENCE_SOURCES} PROPERTIES
      COMPILE_OPTIONS "-w")
endif()


set(ARWING_IMPORT_SOURCES
  src/mods/arwing64/sf64_audio_render.c
  src/mods/arwing64/arwing64_extract.c
  src/mods/arwing64/sf64_assets.c
  src/mods/arwing64/sf64_rom.c
  src/mods/arwing64/sha1.c)
snesrecomp_add_mesh_importer(arwing64_tool tools/arwing64_tool.c ${ARWING_IMPORT_SOURCES})
target_include_directories(arwing64_tool PRIVATE src/mods/arwing64)

snesrecomp_add_game(StarFoxSNESRecomp TIER2 COMPRESSION
  SOURCES
  src/gen_stubs.c
  # Star Fox retail program bodies and timing tables use the generic GSU seam.
  src/gsu/superfx_semantic_timing.c
  src/gsu/superfx_starfox_aux.c
  src/gsu/superfx_starfox_clip3d.c
  src/gsu/superfx_starfox_clip_attr.c
  src/gsu/superfx_starfox_dots.c
  src/gsu/superfx_starfox_geometry.c
  src/gsu/superfx_starfox_hud.c
  src/gsu/superfx_starfox_material.c
  src/gsu/superfx_starfox_render.c
  src/main.c
  src/starfox_enhanced_renderer.c
  src/starfox_presentation.c
  src/starfox_mods.c
  src/starfox_cpu_infra.c
  src/starfox_rtl.c
  src/starfox_spc_player.c
  src/mods/arwing64/arwing64.c
  src/mods/arwing64/arwing64_picture.c
  src/mods/arwing64/arwing64_audio.c
  ${ARWING_IMPORT_SOURCES}
  $<TARGET_OBJECTS:StarFoxEnhancedNativeRenderer>
  src/starfox_settings.c
  INCLUDE_DIRECTORIES third_party src/mods/arwing64 third_party/stb
    "${RECOMP_UI_ROOT}/src/third_party" "${STARFOX_ENHANCED_SOURCE_DIR}/include")
