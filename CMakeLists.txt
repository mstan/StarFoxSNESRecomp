cmake_minimum_required(VERSION 3.20)
project(StarFoxSNESRecomp C CXX)
set(SNESRECOMP_ROOT "${CMAKE_CURRENT_SOURCE_DIR}/snesrecomp" CACHE PATH "snesrecomp checkout")
set(RECOMP_UI_ROOT "${CMAKE_CURRENT_SOURCE_DIR}/recomp-ui" CACHE PATH "recomp-ui checkout")
include("${SNESRECOMP_ROOT}/cmake/SnesGame.cmake")
set(STARFOX_ENHANCED_SOURCE_DIR "${CMAKE_SOURCE_DIR}/third_party/starfox-enhanced" CACHE PATH "Native renderer dependency notices")
set(STARFOX_REFERENCE_SOURCES
  third_party/starfox-enhanced/src/assets/rom.cpp
  third_party/starfox-enhanced/src/assets/shape_decoder.cpp
  third_party/starfox-enhanced/src/render/background_renderer.cpp
  third_party/starfox-enhanced/src/render/face_material.cpp
  third_party/starfox-enhanced/src/render/scaled_text_renderer.cpp
  third_party/starfox-enhanced/src/render/software_renderer.cpp
  third_party/starfox-enhanced/src/render/sprite_renderer.cpp
  third_party/starfox-enhanced/src/simulation/math.cpp
)
add_library(StarFoxEnhancedNativeRenderer OBJECT
  src/starfox_enhanced_native.cpp
  ${STARFOX_REFERENCE_SOURCES})
target_include_directories(StarFoxEnhancedNativeRenderer PRIVATE
  ${CMAKE_SOURCE_DIR}/src ${CMAKE_SOURCE_DIR}/recomp ${CMAKE_SOURCE_DIR}/third_party
  ${CMAKE_SOURCE_DIR}/third_party/starfox-enhanced/include
  ${SNESRECOMP_RUNNER_INCLUDE_DIRS})
target_compile_features(StarFoxEnhancedNativeRenderer PRIVATE cxx_std_20)
if(NOT MSVC)
  set_source_files_properties(${STARFOX_REFERENCE_SOURCES} PROPERTIES
      COMPILE_OPTIONS "-w")
endif()


snesrecomp_add_game(StarFoxSNESRecomp TIER2
  SOURCES
  src/gen_stubs.c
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
  src/mods/arwing64/sf64_audio_render.c
  src/mods/arwing64/arwing64_extract.c
  src/mods/arwing64/sf64_assets.c
  src/mods/arwing64/sf64_rom.c
  src/mods/arwing64/sha1.c
  $<TARGET_OBJECTS:StarFoxEnhancedNativeRenderer>
  src/starfox_settings.c
  INCLUDE_DIRECTORIES third_party src/mods/arwing64 third_party/stb
    "${RECOMP_UI_ROOT}/src/third_party" third_party/starfox-enhanced/include)
