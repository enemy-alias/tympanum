cmake_minimum_required(VERSION 3.22)
# Each build carries its own version (the last number is the build number), so Logic checks every new
# build afresh instead of reusing what it remembered about an earlier one with the same number.
if(NOT DEFINED TYMPANUM_BUILD)
  set(TYMPANUM_BUILD 0)
endif()
math(EXPR TYMPANUM_PATCH "${TYMPANUM_BUILD} % 250")
project(TYMPANUM VERSION 1.7.${TYMPANUM_PATCH} LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# ---- Faust -> C++ (needs the `faust` compiler on PATH) ----------------------
find_program(FAUST_EXE faust REQUIRED)
set(GEN_DIR ${CMAKE_BINARY_DIR}/faustgen)
file(MAKE_DIRECTORY ${GEN_DIR})

function(faust_gen dsp cls)
  add_custom_command(
    OUTPUT ${GEN_DIR}/${cls}.h
    COMMAND ${FAUST_EXE} -lang cpp -ftz 1 -cn ${cls} -scn FaustBase
            -a ${CMAKE_SOURCE_DIR}/Source/arch.cpp
            -o ${GEN_DIR}/${cls}.h ${CMAKE_SOURCE_DIR}/dsp/${dsp}
    DEPENDS ${CMAKE_SOURCE_DIR}/dsp/${dsp} ${CMAKE_SOURCE_DIR}/Source/arch.cpp
    COMMENT "Faust: ${dsp} -> ${cls}.h")
endfunction()

faust_gen(hyalophone.dsp HyaloVoice)
faust_gen(fx.dsp HyaloFx)

# ---- JUCE ------------------------------------------------------------------
include(FetchContent)
FetchContent_Declare(JUCE
  GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
  GIT_TAG 8.0.4
  GIT_SHALLOW ON)
FetchContent_MakeAvailable(JUCE)

juce_add_plugin(TYMPANUM
  COMPANY_NAME "inter_mission"
  BUNDLE_ID "com.intermission.tympanum"
  PLUGIN_MANUFACTURER_CODE Intm
  PLUGIN_CODE Tymp
  IS_SYNTH TRUE
  NEEDS_MIDI_INPUT TRUE
  NEEDS_MIDI_OUTPUT FALSE
  IS_MIDI_EFFECT FALSE
  EDITOR_WANTS_KEYBOARD_FOCUS FALSE
  COPY_PLUGIN_AFTER_BUILD TRUE
  AU_MAIN_TYPE kAudioUnitType_MusicDevice
  VST3_CATEGORIES "Instrument" "Synth"
  FORMATS AU VST3
  PRODUCT_NAME "Tympanum")

target_sources(TYMPANUM PRIVATE
  Source/Mechanisms.cpp
  Source/PluginProcessor.cpp
  Source/PluginEditor.cpp
  Source/VoiceDSP.cpp
  Source/FxDSP.cpp
  ${GEN_DIR}/HyaloVoice.h
  ${GEN_DIR}/HyaloFx.h)

juce_add_binary_data(HyaloFonts SOURCES
  Resources/fonts/Grenze-Regular.ttf Resources/fonts/Grenze-SemiBold.ttf Resources/fonts/Grenze-Italic.ttf Resources/fonts/GrenzeGotisch-SemiBold.ttf)

target_include_directories(TYMPANUM PRIVATE Source ${GEN_DIR})

target_compile_definitions(TYMPANUM PUBLIC
  JUCE_WEB_BROWSER=0
  JUCE_USE_CURL=0
  JUCE_VST3_CAN_REPLACE_VST2=0)

target_link_libraries(TYMPANUM
  PRIVATE juce::juce_audio_utils juce::juce_dsp HyaloFonts
  PUBLIC juce::juce_recommended_config_flags juce::juce_recommended_lto_flags)

