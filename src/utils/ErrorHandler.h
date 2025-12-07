#pragma once

#include <QString>
#include <exception>
#include <string>

namespace glance {

class GlanceException : public std::exception {
public:
    explicit GlanceException(const std::string& message) : message_(message) {}
    const char* what() const noexcept override { return message_.c_str(); }

private:
    std::string message_;
};

class AudioException : public GlanceException {
public:
    explicit AudioException(const std::string& message)
        : GlanceException("Audio Error: " + message) {}
};

class TranscriptionException : public GlanceException {
public:
    explicit TranscriptionException(const std::string& message)
        : GlanceException("Transcription Error: " + message) {}
};

class NetworkException : public GlanceException {
public:
    explicit NetworkException(const std::string& message)
        : GlanceException("Network Error: " + message) {}
};

class ErrorHandler {
public:
    static QString formatError(const std::exception& e);
    static void showError(const QString& title, const QString& message);
    static void logError(const std::string& context, const std::exception& e);
};

} // namespace glance
