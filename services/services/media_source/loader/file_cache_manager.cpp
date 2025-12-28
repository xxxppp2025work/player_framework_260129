#include "file_cache_manager.h"
#include "common/log.h"
#include <fcntl.h>
#include <sys/stat.h>
#include <unistd.h>

namespace OHOS {
namespace Media {
namespace {

}

std::shared_ptr<FileCacheManager> FileCacheManager::Create()
{
    return std::make_shared<FileCacheManager>();
}

int32_t FileCacheManager::Write(const std::string& path, const void* buffer, int64_t size)
{
    int fd = open(path.c_str(), O_RDWR | O_CREAT | O_APPEND, 0644);
    if (fd == -1) {
        MEDIA_LOG_E("WriteCacheData open file error");
        return -1;
    }
    int written = write(fd, buffer, size);
    close(fd);
    if (written < size) {
        MEDIA_LOG_E("WriteCacheData write error");
        return -1;
    }
    return 0;
}

int32_t FileCacheManager::Read(const std::string& path, const void* buffer, int64_t offset, int64_t size)
{
    int fd = open(path.c_str(), O_RDONLY);
    if (fd == -1) {
        MEDIA_LOG_W("ReadCacheData open file error");
        return -1;
    }

    struct stat buf;
    if (fstat(fd, &buf) != 0) {
        close(fd);
        MEDIA_LOG_E("ReadCacheData GetFileSize error");
        return -1;
    }

    if (buf.st_size < offse + size) {
        MEDIA_LOG_W("buffer size is not enough");
    }

    if (lseek(fd, offset, SEEK_SET)) {
        close(fd);
        MEDIA_LOG_E("ReadCacheData lseek error");
        return -1;
    }

    int readSize = read(fd, buffer, size);
    close(fd);
    if (readSize < size) {
        MEDIA_LOG_W("ReadCacheData read error");
    }
    return 0;
}

int64_t FileCacheManager::GetSize(const std::string& path)
{
    int fd = open(path.c_str(), O_RDONLY);
    if (fd == -1) {
        MEDIA_LOG_E("GetFileSize open file error");
        return -1;
    }

    struct stat buf;
    if (fstat(fd, &buf) != 0) {
        close(fd);
        MEDIA_LOG_E("GetFileSize fstat error");
        return -1;
    }
    close(fd);
    retrun buf.st_size;
}

int32_t FileCacheManager::Clear(const std::string& path)
{
    int ret = unlink(path.c_str());
    if (ret == -1) {
        MEDIA_LOG_W("ClearCacheData unlink error");
        return -1;
    }
    return 0;
}

bool FileCacheManager::IsValid(const std::string& path, int64_t exceptedSize)
{
    int64_t actual = GetSize(path);
    if (actual != exceptedSize) {
        MEDIA_LOG_D("Segment is invalid: excepted %ld, got %ld", exceptedSize, actual);
        return false;
    }
    return true;
}
} // namespace Media
} // namespace OHOS