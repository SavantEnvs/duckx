// Fuzzes duckx::Document::open() on a whole .docx (zip container + word/document.xml).
#include "harness_common.hpp"

extern "C" int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size) {
    int fd;
    std::string path = make_temp_path_fd(&fd);
    if (fd < 0) return 0;
    write_all(fd, data, size);
    close(fd);
    walk_docx(path);
    unlink(path.c_str());
    return 0;
}
