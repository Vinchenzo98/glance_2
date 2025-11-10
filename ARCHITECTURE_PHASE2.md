# PHASE 2A: VIDEO INTEGRATION
**Duration:** 1-2 weeks

## 1. Video Capture with OpenCV

### VideoCapture.h
```cpp
#pragma once
#include <opencv2/opencv.hpp>
#include <vector>
#include <functional>
#include <atomic>
#include <thread>
#include <mutex>

namespace video {

struct VideoConfig {
    int deviceId = 0;
    int width = 1280;
    int height = 720;
    int fps = 30;
};

struct VideoFrame {
    std::vector<uint8_t> data;  // JPEG compressed
    int width;
    int height;
    uint64_t timestamp;
};

class VideoCapture {
public:
    using FrameCallback = std::function<void(const VideoFrame&)>;

    explicit VideoCapture(const VideoConfig& config = VideoConfig{});
    ~VideoCapture();

    bool initialize();
    bool start();
    bool stop();
    bool isCapturing() const { return isCapturing_; }

    void setCallback(FrameCallback callback);
    
    static std::vector<std::string> getDevices();

private:
    void captureLoop();
    std::vector<uint8_t> encodeFrame(const cv::Mat& frame);

    VideoConfig config_;
    cv::VideoCapture cap_;
    std::atomic<bool> isCapturing_;
    std::thread captureThread_;
    FrameCallback callback_;
    std::mutex callbackMutex_;
};

} // namespace video
```

### VideoCapture.cpp
```cpp
#include "VideoCapture.h"
#include <iostream>
#include <chrono>

namespace video {

VideoCapture::VideoCapture(const VideoConfig& config)
    : config_(config), isCapturing_(false) {
}

VideoCapture::~VideoCapture() {
    stop();
}

bool VideoCapture::initialize() {
    cap_.open(config_.deviceId);
    
    if (!cap_.isOpened()) {
        std::cerr << "[VideoCapture] Failed to open device" << std::endl;
        return false;
    }

    cap_.set(cv::CAP_PROP_FRAME_WIDTH, config_.width);
    cap_.set(cv::CAP_PROP_FRAME_HEIGHT, config_.height);
    cap_.set(cv::CAP_PROP_FPS, config_.fps);

    std::cout << "[VideoCapture] Initialized: " 
              << config_.width << "x" << config_.height 
              << " @ " << config_.fps << " FPS" << std::endl;

    return true;
}

bool VideoCapture::start() {
    if (isCapturing_) {
        return false;
    }

    isCapturing_ = true;
    captureThread_ = std::thread(&VideoCapture::captureLoop, this);

    std::cout << "[VideoCapture] Started" << std::endl;
    return true;
}

bool VideoCapture::stop() {
    if (!isCapturing_) {
        return false;
    }

    isCapturing_ = false;

    if (captureThread_.joinable()) {
        captureThread_.join();
    }

    if (cap_.isOpened()) {
        cap_.release();
    }

    std::cout << "[VideoCapture] Stopped" << std::endl;
    return true;
}

void VideoCapture::setCallback(FrameCallback callback) {
    std::lock_guard<std::mutex> lock(callbackMutex_);
    callback_ = std::move(callback);
}

void VideoCapture::captureLoop() {
    cv::Mat frame;
    
    while (isCapturing_) {
        if (!cap_.read(frame)) {
            std::cerr << "[VideoCapture] Failed to read frame" << std::endl;
            continue;
        }

        auto timestamp = std::chrono::system_clock::now().time_since_epoch().count();
        
        // Encode frame to JPEG
        std::vector<uint8_t> encoded = encodeFrame(frame);

        VideoFrame videoFrame{
            encoded,
            frame.cols,
            frame.rows,
            static_cast<uint64_t>(timestamp)
        };

        // Call callback
        {
            std::lock_guard<std::mutex> lock(callbackMutex_);
            if (callback_) {
                callback_(videoFrame);
            }
        }

        // Maintain frame rate
        std::this_thread::sleep_for(
            std::chrono::milliseconds(1000 / config_.fps)
        );
    }
}

std::vector<uint8_t> VideoCapture::encodeFrame(const cv::Mat& frame) {
    std::vector<uint8_t> buffer;
    std::vector<int> params = {cv::IMWRITE_JPEG_QUALITY, 85};
    cv::imencode(".jpg", frame, buffer, params);
    return buffer;
}

std::vector<std::string> VideoCapture::getDevices() {
    std::vector<std::string> devices;
    
    for (int i = 0; i < 10; i++) {
        cv::VideoCapture cap(i);
        if (cap.isOpened()) {
            devices.push_back("Camera " + std::to_string(i));
            cap.release();
        } else {
            break;
        }
    }
    
    return devices;
}

} // namespace video
```

---

# PHASE 2B: RAG SYSTEM
**Duration:** 2-3 weeks

## 1. PDF Processing

### PDFProcessor.h
```cpp
#pragma once
#include <string>
#include <vector>
#include <memory>

namespace rag {

struct DocumentChunk {
    std::string text;
    std::string source;
    int pageNumber;
    size_t chunkIndex;
};

class PDFProcessor {
public:
    PDFProcessor();
    ~PDFProcessor();

    // Extract text from PDF
    std::string extractText(const std::string& pdfPath);
    
    // Extract and chunk
    std::vector<DocumentChunk> extractAndChunk(
        const std::string& pdfPath,
        size_t chunkSize = 1024
    );

private:
    std::vector<std::string> chunkText(
        const std::string& text,
        size_t chunkSize
    );
};

} // namespace rag
```

### PDFProcessor.cpp
```cpp
#include "PDFProcessor.h"
#include <poppler/cpp/poppler-document.h>
#include <poppler/cpp/poppler-page.h>
#include <iostream>
#include <sstream>

namespace rag {

PDFProcessor::PDFProcessor() {
}

PDFProcessor::~PDFProcessor() {
}

std::string PDFProcessor::extractText(const std::string& pdfPath) {
    std::unique_ptr<poppler::document> doc(
        poppler::document::load_from_file(pdfPath)
    );

    if (!doc || doc->is_locked()) {
        std::cerr << "[PDFProcessor] Failed to open PDF: " << pdfPath << std::endl;
        return "";
    }

    std::stringstream ss;
    int numPages = doc->pages();

    for (int i = 0; i < numPages; i++) {
        std::unique_ptr<poppler::page> page(doc->create_page(i));
        if (!page) continue;

        poppler::byte_array textData = page->text().to_utf8();
        ss << std::string(textData.data(), textData.size()) << "\n\n";
    }

    std::cout << "[PDFProcessor] Extracted " << numPages 
              << " pages from " << pdfPath << std::endl;

    return ss.str();
}

std::vector<DocumentChunk> PDFProcessor::extractAndChunk(
    const std::string& pdfPath,
    size_t chunkSize
) {
    std::vector<DocumentChunk> chunks;
    
    std::unique_ptr<poppler::document> doc(
        poppler::document::load_from_file(pdfPath)
    );

    if (!doc || doc->is_locked()) {
        return chunks;
    }

    int numPages = doc->pages();

    for (int pageNum = 0; pageNum < numPages; pageNum++) {
        std::unique_ptr<poppler::page> page(doc->create_page(pageNum));
        if (!page) continue;

        poppler::byte_array textData = page->text().to_utf8();
        std::string pageText(textData.data(), textData.size());

        // Chunk the page text
        std::vector<std::string> pageChunks = chunkText(pageText, chunkSize);

        for (size_t i = 0; i < pageChunks.size(); i++) {
            chunks.push_back(DocumentChunk{
                pageChunks[i],
                pdfPath,
                pageNum + 1,
                i
            });
        }
    }

    std::cout << "[PDFProcessor] Created " << chunks.size() 
              << " chunks from " << pdfPath << std::endl;

    return chunks;
}

std::vector<std::string> PDFProcessor::chunkText(
    const std::string& text,
    size_t chunkSize
) {
    std::vector<std::string> chunks;
    
    size_t pos = 0;
    while (pos < text.length()) {
        size_t end = std::min(pos + chunkSize, text.length());
        
        // Try to find a sentence boundary
        if (end < text.length()) {
            size_t lastPeriod = text.rfind('.', end);
            if (lastPeriod != std::string::npos && lastPeriod > pos) {
                end = lastPeriod + 1;
            }
        }
        
        chunks.push_back(text.substr(pos, end - pos));
        pos = end;
    }
    
    return chunks;
}

} // namespace rag
```

## 2. Vector Store Client (Qdrant)

### VectorStore.h
```cpp
#pragma once
#include <string>
#include <vector>
#include <memory>
#include <nlohmann/json.hpp>

using json = nlohmann::json;

namespace rag {

struct Embedding {
    std::vector<float> vector;
    std::string id;
    json metadata;
};

struct SearchResult {
    std::string id;
    float score;
    json payload;
};

class VectorStore {
public:
    VectorStore(const std::string& host = "localhost", int port = 6333);
    ~VectorStore();

    // Collection management
    bool createCollection(const std::string& name, size_t vectorSize);
    bool deleteCollection(const std::string& name);

    // Insert embeddings
    bool insert(
        const std::string& collection,
        const std::string& id,
        const std::vector<float>& vector,
        const json& payload
    );

    // Search
    std::vector<SearchResult> search(
        const std::string& collection,
        const std::vector<float>& queryVector,
        size_t topK = 5
    );

private:
    std::string makeRequest(
        const std::string& method,
        const std::string& endpoint,
        const json& body = json::object()
    );

    std::string host_;
    int port_;
};

} // namespace rag
```

### VectorStore.cpp
```cpp
#include "VectorStore.h"
#include <curl/curl.h>
#include <sstream>
#include <iostream>

namespace rag {

// Callback for libcurl
static size_t writeCallback(void* contents, size_t size, size_t nmemb, void* userp) {
    ((std::string*)userp)->append((char*)contents, size * nmemb);
    return size * nmemb;
}

VectorStore::VectorStore(const std::string& host, int port)
    : host_(host), port_(port) {
    curl_global_init(CURL_GLOBAL_DEFAULT);
}

VectorStore::~VectorStore() {
    curl_global_cleanup();
}

bool VectorStore::createCollection(const std::string& name, size_t vectorSize) {
    json body = {
        {"vectors", {
            {"size", vectorSize},
            {"distance", "Cosine"}
        }}
    };

    std::string response = makeRequest("PUT", "/collections/" + name, body);
    return !response.empty();
}

bool VectorStore::deleteCollection(const std::string& name) {
    std::string response = makeRequest("DELETE", "/collections/" + name);
    return !response.empty();
}

bool VectorStore::insert(
    const std::string& collection,
    const std::string& id,
    const std::vector<float>& vector,
    const json& payload
) {
    json body = {
        {"points", {{
            {"id", id},
            {"vector", vector},
            {"payload", payload}
        }}}
    };

    std::string response = makeRequest(
        "PUT",
        "/collections/" + collection + "/points",
        body
    );

    return !response.empty();
}

std::vector<SearchResult> VectorStore::search(
    const std::string& collection,
    const std::vector<float>& queryVector,
    size_t topK
) {
    std::vector<SearchResult> results;

    json body = {
        {"vector", queryVector},
        {"limit", topK},
        {"with_payload", true}
    };

    std::string response = makeRequest(
        "POST",
        "/collections/" + collection + "/points/search",
        body
    );

    if (response.empty()) {
        return results;
    }

    try {
        json responseJson = json::parse(response);
        
        for (const auto& item : responseJson["result"]) {
            SearchResult result{
                item["id"].get<std::string>(),
                item["score"].get<float>(),
                item["payload"]
            };
            results.push_back(result);
        }
    } catch (const std::exception& e) {
        std::cerr << "[VectorStore] Parse error: " << e.what() << std::endl;
    }

    return results;
}

std::string VectorStore::makeRequest(
    const std::string& method,
    const std::string& endpoint,
    const json& body
) {
    CURL* curl = curl_easy_init();
    if (!curl) {
        return "";
    }

    std::string url = "http://" + host_ + ":" + std::to_string(port_) + endpoint;
    std::string responseString;
    std::string bodyString = body.dump();

    curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, writeCallback);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, &responseString);

    struct curl_slist* headers = nullptr;
    headers = curl_slist_append(headers, "Content-Type: application/json");

    if (method == "POST" || method == "PUT") {
        curl_easy_setopt(curl, CURLOPT_POSTFIELDS, bodyString.c_str());
    }

    if (method == "PUT") {
        curl_easy_setopt(curl, CURLOPT_CUSTOMREQUEST, "PUT");
    } else if (method == "DELETE") {
        curl_easy_setopt(curl, CURLOPT_CUSTOMREQUEST, "DELETE");
    }

    curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);

    CURLcode res = curl_easy_perform(curl);

    if (res != CURLE_OK) {
        std::cerr << "[VectorStore] Request failed: " 
                  << curl_easy_strerror(res) << std::endl;
        responseString.clear();
    }

    curl_slist_free_all(headers);
    curl_easy_cleanup(curl);

    return responseString;
}

} // namespace rag
```

## 3. RAG Manager

### RAGManager.h
```cpp
#pragma once
#include "PDFProcessor.h"
#include "VectorStore.h"
#include <string>
#include <vector>
#include <memory