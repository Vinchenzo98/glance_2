#pragma once
#include <string>
#include <vector>
#include <cstdint>

namespace utils {

/**
 * Base64 encoding and decoding utilities.
 *
 * Used for encoding binary audio data for JSON transport over WebSocket.
 *
 * Usage:
 *   std::vector<uint8_t> binaryData = {...};
 *   std::string encoded = Base64::encode(binaryData);
 *   std::vector<uint8_t> decoded = Base64::decode(encoded);
 */
class Base64 {
public:
    /**
     * Encode binary data to Base64 string.
     *
     * @param data Binary data to encode
     * @return Base64-encoded string
     */
    static std::string encode(const std::vector<uint8_t>& data) {
        static const char* base64_chars =
            "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
            "abcdefghijklmnopqrstuvwxyz"
            "0123456789+/";

        std::string result;
        int val = 0;
        int valb = -6;

        for (uint8_t c : data) {
            val = (val << 8) + c;
            valb += 8;
            while (valb >= 0) {
                result.push_back(base64_chars[(val >> valb) & 0x3F]);
                valb -= 6;
            }
        }

        if (valb > -6) {
            result.push_back(base64_chars[((val << 8) >> (valb + 8)) & 0x3F]);
        }

        while (result.size() % 4) {
            result.push_back('=');
        }

        return result;
    }

    /**
     * Encode raw byte pointer to Base64 string.
     *
     * @param data Pointer to binary data
     * @param len Length of binary data
     * @return Base64-encoded string
     */
    static std::string encode(const uint8_t* data, size_t len) {
        return encode(std::vector<uint8_t>(data, data + len));
    }

    /**
     * Decode Base64 string to binary data.
     *
     * @param encoded Base64-encoded string
     * @return Decoded binary data
     */
    static std::vector<uint8_t> decode(const std::string& encoded) {
        static const int base64_chars_inv[256] = {
            -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
            -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
            -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, 62, -1, -1, -1, 63,
            52, 53, 54, 55, 56, 57, 58, 59, 60, 61, -1, -1, -1, -1, -1, -1,
            -1,  0,  1,  2,  3,  4,  5,  6,  7,  8,  9, 10, 11, 12, 13, 14,
            15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, -1, -1, -1, -1, -1,
            -1, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40,
            41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51, -1, -1, -1, -1, -1,
            -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
            -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
            -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
            -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
            -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
            -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
            -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
            -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1
        };

        std::vector<uint8_t> result;
        int val = 0;
        int valb = -8;

        for (unsigned char c : encoded) {
            if (base64_chars_inv[c] == -1) break;
            val = (val << 6) + base64_chars_inv[c];
            valb += 6;
            if (valb >= 0) {
                result.push_back((val >> valb) & 0xFF);
                valb -= 8;
            }
        }

        return result;
    }
};

} // namespace utils
