# Playlist components

boca_add_component(playlist cuesheet SOURCES cuesheet/cuesheet.cpp)
boca_add_component(playlist m3u SOURCES m3u/m3u.cpp)
boca_add_component(playlist pls SOURCES pls/pls.cpp)
boca_add_component(playlist vclt SOURCES vclt/vclt.cpp)
boca_add_component(playlist wpl SOURCES wpl/wpl.cpp)

# XSPF playlists use libxspf, which uses expat and uriparser.
if(BOCA_BUNDLED_LIBEXPAT)
	add_subdirectory(xspf/expat)
	set(BOCA_EXPAT libexpat)
else()
	set(BOCA_EXPAT system-expat)
endif()

if(BOCA_BUNDLED_LIBURIPARSER)
	add_subdirectory(xspf/uriparser)
	set(BOCA_URIPARSER liburiparser)
else()
	set(BOCA_URIPARSER system-uriparser)
endif()

if(BOCA_BUNDLED_LIBXSPF)
	add_subdirectory(xspf/xspf)
	set(BOCA_XSPF libxspf)
else()
	set(BOCA_XSPF system-xspf)
endif()

boca_add_component(playlist xspf SOURCES xspf/xspf.cpp)
target_link_libraries(boca_playlist_xspf PRIVATE ${BOCA_XSPF} ${BOCA_EXPAT} ${BOCA_URIPARSER})
