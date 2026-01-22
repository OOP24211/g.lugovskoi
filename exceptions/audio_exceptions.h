#pragma once

#include <exception>
#include <string>

class audio_exception : public std::exception {
protected:
    std::string message;
    int error_code;

public:
    audio_exception(const std::string& msg, int code) : message(msg), error_code(code) {}

    const char* what() const noexcept override {
        return message.c_str();
    }

    int get_error_code() const noexcept {
        return error_code;
    }
};

class incorrect_wav_format : public audio_exception {
public:
    incorrect_wav_format() : audio_exception("Unsupported WAV format", 1) {}
};

class config_error : public audio_exception {
public:
    config_error() : audio_exception("Config file error", 2) {}
};

class unknown_command : public audio_exception {
public:
    unknown_command() : audio_exception("Wrong command", 3) {}
};

class invalid_parameters : public audio_exception {
public:
    invalid_parameters() : audio_exception("Invalid command parameters", 4) {}
};

class io_error : public audio_exception {
public:
    io_error() : audio_exception("Input or output error", 5) {}
};

