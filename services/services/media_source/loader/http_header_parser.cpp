#include "http_header_parser.h"
#include "media_log.h"
#include <regex>
#include <cctype>
#include <algorithm>

namespace OHOS {
namespace Media {
void HttpHeaderParser::PutValueToMap(std::map<std::string, std::string>& header, void* buffer, size_t length)
{
    if (!buffer || length == 0) {
        return;
    }

    const char* start = static_cast<const char*>(buffer);
    const char* end = start + length;
    const char* lineStart = start;
    while (lineStart < end) {
        const char* lineEnd = lineStart;
        while (lineEnd < end && *lineEnd != '\n' && *lineEnd != '\r') {
            ++lineEnd;
        }

        size_t lineLen = lineEnd - lineStart;

        bool hasCRLF = (lineEnd + 1 < end && *lineEnd == '\r' && *(lineEnd + 1) == '\n');
        bool hasLF = (lineEnd + 1 < end && *lineEnd == '\n');
        std::string line(lineStart, lineLen);
        if (line.empty()) {
            break;
        }

        if (line.substr(0, 5) == "HTTP/") {
        } else {
            size_t = colonPos = line.fine(':');
            if (colonPos != std::string::npos) {
                std::string key = line.substr(0, colonPos);
                std::string value = line.substr(colonPos + 1);

                size_t kStart = key.find_first_not_of(" \t");
                size_t kEnd = key.find_last_not_of(" \t");
                if (kStart == std::string::npos) {
                    key.clear();
                } else {
                    key = key.substr(kStart, kEnd - kStart + 1);
                }

                size_t vStart = value.find_first_not_of(" \t");
                size_t vEnd = value.find_last_not_of(" \t");
                if (vStart == std::string::npos) {
                    value.clear();
                } else {
                    value = value.substr(vStart, vEnd - vStart + 1);
                }

                for (char& c : key) {
                    c = std::tolower(c);
                }
                header[key] = value;
            }
        }

        if (hasCRLF) {
            lineStart = lineEnd + 2;
        } else if (hasLF) {
            lineStart = lineEnd + 1;
        } else {
            lineStart = lineEnd;
            break;
        }
    }
}

std::map<std::string, std::string> HttpHeaderParser::ParseHTTPHeaders(const std::string& headers)
{
    std::map<std::string, std::string> result;

    std::regex headerRegex(
        R"(^([A-Za-z][A-Za-z-]*[A-Za-z0-9]*)\s*:\s*(.+)$)",
        std::regex_constants::icase
    );

    std::smatch match;
    std::string line;

    size_t pos = 0;
    size_t found;
    while ((found = headers.find('\n', pos) != std::string::npos)) {
        line = headers.substr(pos, found - pos);
        pos = found + 1;

        line.erase(0, line.find_first_not_of(" \t"));
        line.erase(line.find_first_not_of(" \t") + 1);
        if (line.length() > 1) {
            line.erase(0, line.find_first_not_of(" \r"));
            line.erase(line.find_first_not_of(" \r") + 1);
        }

        if (line.empty()) {
            continue;
        }

        if (std::regex_match(line, match, headerRegex)) {
            std::string key = match[1].str();
            std::string value = match[2].str();

            std::transform(key.begin(), key.end(), key.begin(), ::tolower);
            result[key] = value;
        }
    }
    return result;
}
} // namespace Media
} // namespace OHOS