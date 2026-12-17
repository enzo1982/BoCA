# zlib

boca_add_static_library(libz
	adler32.c
	compress.c
	crc32.c
	deflate.c
	infback.c
	inffast.c
	inflate.c
	inftrees.c
	trees.c
	uncompr.c
	zutil.c)

target_include_directories(libz PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
