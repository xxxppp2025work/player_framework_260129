#include "http_header_parser.h"
#include "media_log.h"
#include <regex>
#include <cctype>
#include <algorithm>

namespace OHOS {
namespace Media {
void HttpHeaderParser::PutValueToMap(std::map<std::string, std::string>& header, void* buffer, size_t length)
{

}

std::map<std::string, std::string> HttpHeaderParser::ParseHTTPHeaders(const std::string& headers)
{

}
} // namespace Media
} // namespace OHOS