# HDCD decoder library. hdcd_tables.c is included by hdcd_decode2.c.

boca_add_static_library(libhdcd
	hdcd_analyze_tonegen.c
	hdcd_decode2.c
	hdcd_libversion.c
	hdcd_simple.c
	hdcd_strings.c)

target_include_directories(libhdcd PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
