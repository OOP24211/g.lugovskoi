#include "gtest/gtest.h"
#include "../audio/wav_reader.h"
#include "../audio/wav_writer.h"
#include "../exceptions/audio_exceptions.h"
#include <fstream>

TEST(wav_tests, reader_throws_on_incorrect_path) {
EXPECT_THROW({
wav_reader reader("<incorrect path>");
}, io_error);
}

TEST(wav_tests, reader_throws_on_empty_file) {
const std::string filename = "test_empty_file.wav";
std::ofstream file(filename, std::ios::binary);
file.close();

EXPECT_THROW({
wav_reader reader(filename);
}, incorrect_wav_format);

std::remove(filename.c_str());
}

TEST(wav_tests, correct_wav_write_and_read) {
const std::string filename = "test_correct.wav";

{
wav_writer writer(filename);
for (int i = 0; i < 44100; i++) {
writer.write_sample(i % 1000);
}
}

EXPECT_NO_THROW({
wav_reader reader(filename);
EXPECT_FLOAT_EQ(reader.get_duration(), 1.0f);
EXPECT_EQ(reader.get_sample_count(), 44100);

int count = 0;
while (reader.has_samples()) {
auto sample = reader.read_sample();
EXPECT_EQ(sample, count % 1000);
count++;
if (count > 100) break;
}
});

std::remove(filename.c_str());
}

TEST(wav_tests, skip_samples_works_correctly) {
const std::string filename = "test_skip.wav";

{
wav_writer writer(filename);
for (int i = 0; i < 1000; i++) {
writer.write_sample(i);
}
}

wav_reader reader(filename);
reader.skip(500);
EXPECT_EQ(reader.read_sample(), 500);

std::remove(filename.c_str());
}

TEST(wav_tests, large_file_handled_correctly) {
const std::string filename = "test_large.wav";
const int samples = 44100 * 10;

{
wav_writer writer(filename);
for (int i = 0; i < samples; i++) {
writer.write_sample(1000);
}
}

wav_reader reader(filename);
EXPECT_FLOAT_EQ(reader.get_duration(), 10.0f);

int count = 0;
while (reader.has_samples()) {
EXPECT_EQ(reader.read_sample(), 1000);
count++;
if (count > 10000) break;
}

std::remove(filename.c_str());
}