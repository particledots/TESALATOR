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

if(TESALATOR_BUILD_TESTS)
    add_executable(tesalator_engine_test tests/engine_test.cpp)
    target_link_libraries(tesalator_engine_test PRIVATE tesalator_engine)
    add_test(NAME engine COMMAND tesalator_engine_test)
endif()
