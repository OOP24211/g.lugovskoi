#include "gtest/gtest.h"
#include "../converters/mute_converter.h"
#include "../converters/mix_converter.h"
#include "../converters/volume_converter.h"
#include "../converters/converter_factory.h"
#include "../exceptions/audio_exceptions.h"

class mock_input_stream : public input_stream {
public:
    mock_input_stream(size_t count, sample_type value) : samples(count, value), position(0) {}

    sample_type read_sample() override {
        if(position >= samples.size()) return 0;
        return samples[position++];
    }

    bool has_samples() const override {
        return position < samples.size();
    }

    float get_duration() const override {
        return static_cast<float>(samples.size()) / wav_constants::sample_rate;
    }

    size_t get_sample_count() const override {
        return samples.size();
    }

    void skip(size_t samples_to_skip) override {
        position += samples_to_skip;
        if(position > samples.size()) position = samples.size();
    }

private:
    std::vector<sample_type> samples;
    size_t position;
};

class mock_output_stream : public output_stream {
public:
    void write_sample(sample_type sample) override {
        samples.push_back(sample);
    }

    void write(const char* data, size_t size) override {
        (void)data;
        (void)size;
    }

    std::vector<sample_type> samples;
};

TEST(converter_tests, factory_creates_required_converters) {
converter_factory factory;

EXPECT_TRUE(factory.has_converter("mute"));
EXPECT_TRUE(factory.has_converter("mix"));
EXPECT_TRUE(factory.has_converter("volume"));
}

TEST(converter_tests, factory_returns_null_for_unknown) {
converter_factory factory;
auto converter = factory.create_converter("unknown");
EXPECT_EQ(converter, nullptr);
}

TEST(converter_tests, mute_converter_works_with_correct_params) {
mock_input_stream input(100, 1000);
mock_output_stream output;
mute_converter converter;
std::vector<std::unique_ptr<input_stream>> additional;

std::vector<std::string> params = {"0.0", "0.01"};
EXPECT_NO_THROW(converter.process(input, output, params, additional));
EXPECT_EQ(output.samples.size(), 100);
}

TEST(converter_tests, mute_converter_throws_on_insufficient_params) {
mock_input_stream input(100, 500);
mock_output_stream output;
mute_converter converter;
std::vector<std::unique_ptr<input_stream>> additional;

std::vector<std::string> params = {"0.5"};
EXPECT_THROW(converter.process(input, output, params, additional), invalid_parameters);
}

TEST(converter_tests, volume_converter_doubles_volume) {
mock_input_stream input(50, 1000);
mock_output_stream output;
volume_converter converter;
std::vector<std::unique_ptr<input_stream>> additional;

std::vector<std::string> params = {"2.0"};
EXPECT_NO_THROW(converter.process(input, output, params, additional));
EXPECT_EQ(output.samples[0], 2000);
}

TEST(converter_tests, volume_converter_throws_on_negative_multiplier) {
mock_input_stream input(100, 1000);
mock_output_stream output;
volume_converter converter;
std::vector<std::unique_ptr<input_stream>> additional;

std::vector<std::string> params = {"-1.0"};
EXPECT_THROW(converter.process(input, output, params, additional), invalid_parameters);
}

TEST(converter_tests, mix_converter_mixes_streams) {
mock_input_stream main_input(100, 1000);
mock_output_stream output;

auto additional_stream = std::make_unique<mock_input_stream>(50, 2000);
std::vector<std::unique_ptr<input_stream>> additional_streams;
additional_streams.push_back(std::move(additional_stream));

mix_converter converter;
std::vector<std::string> params = {"$1", "0.0"};

EXPECT_NO_THROW(converter.process(main_input, output, params, additional_streams));
EXPECT_EQ(output.samples.size(), 100);
}

TEST(converter_tests, mix_converter_throws_on_invalid_reference) {
mock_input_stream input(100, 500);
mock_output_stream output;
mix_converter converter;
std::vector<std::unique_ptr<input_stream>> additional_streams;

std::vector<std::string> params = {"$5", "0"};
EXPECT_THROW(converter.process(input, output, params, additional_streams), invalid_parameters);
}

TEST(converter_tests, all_converters_have_descriptions) {
converter_factory factory;

auto mute = factory.create_converter("mute");
auto mix = factory.create_converter("mix");
auto volume = factory.create_converter("volume");

EXPECT_FALSE(mute->get_description().empty());
EXPECT_FALSE(mix->get_description().empty());
EXPECT_FALSE(volume->get_description().empty());
}

TEST(converter_tests, converters_can_be_created_multiple_times) {
converter_factory factory;

auto converter1 = factory.create_converter("mute");
auto converter2 = factory.create_converter("mute");
auto converter3 = factory.create_converter("volume");

EXPECT_NE(converter1, nullptr);
EXPECT_NE(converter2, nullptr);
EXPECT_NE(converter3, nullptr);
EXPECT_NE(converter1.get(), converter2.get());
}