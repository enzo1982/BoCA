# Output components

if(WIN32)
	boca_add_component(output directsound SOURCES directsound/directsound.cpp)
	target_link_libraries(boca_output_directsound PRIVATE ole32 dsound dxguid)

	boca_add_component(output waveout SOURCES waveout/waveout.cpp)
	target_compile_definitions(boca_output_waveout PRIVATE UNICODE)
	target_link_libraries(boca_output_waveout PRIVATE winmm)

	# MinGW has the GUIDs of the audio formats in a separate library.
	if(MINGW)
		target_link_libraries(boca_output_directsound PRIVATE ksguid)
		target_link_libraries(boca_output_waveout PRIVATE ksguid)
	endif()

	# Winamp plugins are 32 bit only.
	if(BOCA_ARCH STREQUAL "x86")
		boca_add_component(output winamp SUPPORT SOURCES winamp/config.cpp winamp/dllinterface.cpp winamp/winamp.cpp)
	endif()
elseif(APPLE)
	boca_add_component(output coreaudio SOURCES coreaudio/coreaudio.cpp)
	target_link_libraries(boca_output_coreaudio PRIVATE "-framework CoreServices" "-framework AudioUnit")
elseif(BOCA_HAIKU)
	boca_add_component(output haiku SOURCES haiku/haiku.cpp)
	target_link_libraries(boca_output_haiku PRIVATE media)
elseif(BOCA_LINUX)
	boca_add_component(output pulseaudio SOURCES pulseaudio/pulseaudio.cpp)
	target_link_libraries(boca_output_pulseaudio PRIVATE system-pulse)

	if(BOCA_LEGACY_COMPONENTS)
		boca_add_component(output alsa SOURCES alsa/alsa.cpp)
		target_link_libraries(boca_output_alsa PRIVATE system-alsa)
	endif()
elseif(BOCA_FREEBSD OR BOCA_OPENBSD OR BOCA_NETBSD OR BOCA_SUNOS)
	boca_add_component(output oss SOURCES oss/oss.cpp)

	if(TARGET system-ossaudio)
		target_link_libraries(boca_output_oss PRIVATE system-ossaudio)
	endif()
endif()
