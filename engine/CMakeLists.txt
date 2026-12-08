# The Tesalator audio engine. Plain C++17, no JUCE, no plugin code.
# Later plugins can reuse this folder (triangle core, PWM shapes, wavefolder, band-limiting, decimator, voices).

add_library(tesalator_engine STATIC
    src/Engine.cpp
    src/MainOsc.cpp
    src/Core.cpp
    src/Decimator.cpp
)

target_include_directories(tesalator_engine PUBLIC include)
target_compile_features(tesalator_engine PUBLIC cxx_std_17)

# The frozen copy of the 0.1.0 engine (tests/reference/v010, namespace tesalator010; never edited). The engine test and
# the plugin check play the same things on it and on the current engine and require identical output, which proves that
# projects saved with 0.1.0 sound the same. Not part of the plugin.
if(TESALATOR_BUILD_TESTS OR TESALATOR_BUILD_CHECK)
    add_library(tesalator_engine010 STATIC EXCLUDE_FROM_ALL
        tests/reference/v010/src/Engine.cpp
        tests/reference/v010/src/MainOsc.cpp
        tests/reference/v010/src/Core.cpp
        tests/reference/v010/src/Decimator.cpp
    )
    target_include_directories(tesalator_engine010 PUBLIC tests/reference/v010/include)
    target_compile_features(tesalator_engine010 PUBLIC cxx_std_17)
endif()

if(TESALATOR_BUILD_TESTS)
    add_executable(tesalator_engine_test tests/engine_test.cpp)
    target_link_libraries(tesalator_engine_test PRIVATE tesalator_engine tesalator_engine010)
    add_test(NAME engine COMMAND tesalator_engine_test)
endif()
