#include "RequestBuilder.h"
#include <spdlog/spdlog.h>
#include <stdexcept>

namespace glance {

std::string RequestBuilder::buildLLMRequest(const QString& prompt) {
    nlohmann::json request;
    request["prompt"] = prompt.toStdString();

    std::string json_str = request.dump();
    spdlog::debug("Built LLM request: {}", json_str);
    return json_str;
}

QString RequestBuilder::parseLLMResponse(const std::string& response) {
    try {
        auto json = nlohmann::json::parse(response);

        if (json.contains("response")) {
            QString result = QString::fromStdString(json["response"]);
            spdlog::debug("Parsed LLM response: {} characters", result.length());
            return result;
        } else {
            spdlog::warn("Response does not contain 'response' field");
            return QString::fromStdString(response);
        }
    } catch (const nlohmann::json::exception& e) {
        spdlog::error("Failed to parse JSON response: {}", e.what());
        throw std::runtime_error("Invalid JSON response");
    }
}

} // namespace glance
