# id3lib

boca_add_static_library(libid3
	container.cpp
	container_find.cpp
	container_impl.cpp
	container_parse.cpp
	container_render.cpp
	field.cpp
	field_binary.cpp
	field_frames.cpp
	field_integer.cpp
	field_string_ascii.cpp
	field_string_unicode.cpp
	frame.cpp
	frame_impl.cpp
	frame_parse.cpp
	frame_render.cpp
	globals.cpp
	header.cpp
	header_frame.cpp
	header_tag.cpp
	helpers.cpp
	io.cpp
	io_decorators.cpp
	io_helpers.cpp
	misc_support.cpp
	mp3_parse.cpp
	spec.cpp
	tag.cpp
	tag_file.cpp
	tag_impl.cpp
	tag_parse.cpp
	tag_parse_lyrics3.cpp
	tag_parse_musicmatch.cpp
	tag_parse_v1.cpp
	tag_render.cpp
	utils.cpp)

target_include_directories(libid3 PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
target_compile_definitions(libid3 PUBLIC ID3LIB_LINKOPTION=LINKOPTION_STATIC PRIVATE HAVE_CONFIG_H)
target_link_libraries(libid3 PUBLIC ${BOCA_ZLIB})
