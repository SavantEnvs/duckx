// Shared helpers: duckx::Document only opens a file path, so stage the bytes in a
// private temp file (TMPDIR or /tmp) and unlink it right after, leaving no state between inputs.
#include <cstdint>
#include <cstdlib>
#include <string>
#include <unistd.h>

#include "duckx.hpp"

static std::string make_temp_path_fd(int *fd) {
    const char *dir = getenv("TMPDIR");
    std::string path = std::string(dir && *dir ? dir : "/tmp") + "/duckx-fuzz-XXXXXX";
    *fd = mkstemp(&path[0]);
    return path;
}

static void write_all(int fd, const uint8_t *data, size_t size) {
    while (size > 0) {
        ssize_t n = write(fd, data, size);
        if (n <= 0) break;
        data += n;
        size -= (size_t)n;
    }
}

static void walk_paragraph(duckx::Paragraph &p) {
    for (duckx::Run r = p.runs(); r.has_next(); r.next()) {
        volatile size_t n = r.get_text().size();
        (void)n;
    }
}

// Open the docx at `path` and visit paragraphs, runs, tables, rows and cells.
static void walk_docx(const std::string &path) {
    duckx::Document doc(path);
    doc.open();
    for (duckx::Paragraph p = doc.paragraphs(); p.has_next(); p.next()) walk_paragraph(p);
    for (duckx::Table t = doc.tables(); t.has_next(); t.next())
        for (duckx::TableRow r = t.rows(); r.has_next(); r.next())
            for (duckx::TableCell c = r.cells(); c.has_next(); c.next())
                for (duckx::Paragraph p = c.paragraphs(); p.has_next(); p.next())
                    walk_paragraph(p);
}
