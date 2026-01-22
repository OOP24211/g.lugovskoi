cmake_minimum_required(VERSION 3.29)
project(lab3)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)
FetchContent_Declare(
        googletest
        URL https://github.com/google/googletest/archive/03597a01ee50ed33e9dfd640b249b4be3799d395.zip
)
FetchContent_MakeAvailable(googletest)

add_executable(lab3
        main.cpp
        audio/wav_reader.cpp
        audio/wav_writer.cpp
        converters/converter_factory.cpp
        converters/mute_converter.cpp
        converters/mix_converter.cpp
        converters/volume_converter.cpp
        config/config_parser.cpp
        processing/audio_processor.cpp
)

target_include_directories(lab3 PRIVATE .)

add_executable(test_sound_processor
        tests/test_wav.cpp
        tests/test_converters.cpp
        audio/wav_reader.cpp
        audio/wav_writer.cpp
        converters/converter_factory.cpp
        converters/mute_converter.cpp
        converters/mix_converter.cpp
        converters/volume_converter.cpp
        config/config_parser.cpp
        processing/audio_processor.cpp
)

target_include_directories(test_sound_processor PRIVATE .)

target_link_libraries(test_sound_processor GTest::gtest_main)

enable_testing()
add_test(NAME SoundProcessorTests COMMAND test_sound_processor)