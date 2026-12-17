# Tagger components

boca_add_component(tagger apev2 SOURCES apev2/apev2.cpp)
boca_add_component(tagger cart SOURCES cart/cart.cpp)
boca_add_component(tagger flac SUPPORT SOURCES flac/dllinterface.cpp flac/flac.cpp)
boca_add_component(tagger id3v1 SOURCES id3v1/id3v1.cpp)

# ID3v2 tags use id3lib, which uses zlib.
if(BOCA_BUNDLED_ZLIB)
	add_subdirectory(id3v2/zlib)
	set(BOCA_ZLIB libz)
else()
	set(BOCA_ZLIB ZLIB::ZLIB)
endif()

add_subdirectory(id3v2/id3)

boca_add_component(tagger id3v2 SOURCES id3v2/id3v2.cpp)
target_link_libraries(boca_tagger_id3v2 PRIVATE libid3)

boca_add_component(tagger mp4 SUPPORT SOURCES mp4/config.cpp mp4/dllinterface.cpp mp4/mp4.cpp)
boca_add_component(tagger riff SOURCES riff/riff.cpp)
boca_add_component(tagger vorbis SUPPORT SOURCES vorbis/dllinterface.cpp vorbis/vorbis.cpp)

if(APPLE)
	boca_add_component(tagger tocplist SOURCES tocplist/tocplist.cpp)
elseif(WIN32)
	boca_add_component(tagger wma SUPPORT SOURCES wma/dllinterface.cpp wma/wma.cpp)
	target_link_libraries(boca_tagger_wma PRIVATE ole32)
endif()
