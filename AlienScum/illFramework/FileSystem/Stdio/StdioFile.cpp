#include <cassert>
#include <sys/stat.h>

#include "StdioFile.h"
#include "../../Logging/logging.h"

namespace illFileSystem {
void StdioFile::close() {
    if(fclose(m_file) == EOF) {
        LOG_FATAL_ERROR("Failed to close file %s.", getFileName());
    }
}
    
size_t StdioFile::getSize() {
	struct stat st;

#ifdef _WIN32
	if(fstat(_fileno(m_file), &st) != 0) {
#else
	if(fstat(fileno(m_file), &st) != 0) {
#endif
		LOG_FATAL_ERROR("Failed to get file %s length.", getFileName());
	}
	
    return st.st_size;
}

size_t StdioFile::tell() {
    long int res;

    if((res = ftell(m_file)) == -1) {
        LOG_FATAL_ERROR("Failed to tell offset into file %s.", getFileName());
    }

    return (size_t) res;
}

void StdioFile::seek(size_t offset) {
    if(fseek(m_file, (long int) offset, SEEK_SET) != 0) {
        LOG_FATAL_ERROR("Failed to seek into file %s with offset %lu.", getFileName(), offset);
    }
}

void StdioFile::seekAhead(size_t offset) {
    seek(tell() + offset);
}

bool StdioFile::eof() {
    return feof(m_file) != 0;
}


size_t StdioFile::read(void* destination, size_t size) {
    assert(destination);
	assert(getState() == File::State::ST_READ);

    return fread(destination, 1, size, m_file);
}


size_t StdioFile::write(const void* source, size_t size) {
    assert(source);
	assert(getState() == File::State::ST_WRITE || getState() == File::State::ST_APPEND);

    return fwrite(source, 1, size, m_file);
}

}
