#pragma once

#include <QString>
#include <string>

namespace glance {

class ModelLoader {
public:
    static bool modelExists(const QString& path);
    static bool downloadModel(const QString& url, const QString& destination);
    static bool verifyModel(const QString& path, size_t expected_size);
    static QString getDefaultModelPath();
    static QString getModelDownloadUrl();

private:
    ModelLoader() = default;
    static constexpr const char* DEFAULT_MODEL_FILENAME = "ggml-base.en.bin";
    static constexpr const char* DEFAULT_MODEL_URL =
        "https://huggingface.co/ggerganov/whisper.cpp/resolve/main/ggml-base.en.bin";
    static constexpr size_t EXPECTED_MODEL_SIZE = 74 * 1024 * 1024; // 74MB
};

} // namespace glance
