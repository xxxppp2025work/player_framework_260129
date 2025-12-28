#ifndef FILE_CAHE_MANAGER_H
#define FILE_CAHE_MANAGER_H

#include <string>
#include <cstdint>

namespace OHOS {
namespace Media {
class FileCacheManager {
public:
    static std::shared_ptr<FileCacheManager> Create();

    int32_t Write(const std::string& path, const void* buffer, int64_t size);
    int32_t Read(const std::string& path, const void* buffer, int64_t offset, int64_t size);
    int64_t GetSize(const std::string& path);
    int32_t Clear(const std::string& path);
    bool IsValid(const std::string& path, int64_t exceptedSize);
};
} // namespace Media
} // namespace OHOS

#endif // FILE_CAHE_MANAGER_H