// Fuzzes the XML layer: the input is used as word/document.xml, packed by the library's own
// zip writer into a valid docx, so mutations reach pugixml and duckx's traversal directly.
#include "harness_common.hpp"
#include "zip.h"

extern "C" int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size) {
    int fd;
    std::string path = make_temp_path_fd(&fd);
    if (fd < 0) return 0;
    close(fd);
    zip_t *z = zip_open(path.c_str(), ZIP_DEFAULT_COMPRESSION_LEVEL, 'w');
    if (!z) { unlink(path.c_str()); return 0; }
    zip_entry_open(z, "word/document.xml");
    zip_entry_write(z, data, size);
    zip_entry_close(z);
    zip_close(z);
    walk_docx(path);
    unlink(path.c_str());
    return 0;
}
