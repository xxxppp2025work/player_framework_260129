#ifndef HTTP_HEADER_PARSER_H
#define HTTP_HEADER_PARSER_H

#include <map>
#include <string>

namespace OHOS {
namespace Media {
class HttpHeaderParser {
public:
    void PutValueToMap(std::map<std::string, std::string>& header, void* buffer, size_t length);
    std::map<std::string, std::string> ParseHTTPHeaders(const std::string& headers);
};
} // namespace Media
} // namespace OHOS

#endif // HTTP_HEADER_PARSER_H