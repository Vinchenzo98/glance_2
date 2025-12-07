#pragma once

#include <QString>
#include <string>
#include <nlohmann/json.hpp>

namespace glance {

class RequestBuilder {
public:
    static std::string buildLLMRequest(const QString& prompt);
    static QString parseLLMResponse(const std::string& response);

private:
    RequestBuilder() = default;
};

} // namespace glance
