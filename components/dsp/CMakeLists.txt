# DSP components

add_subdirectory(hdcd/libhdcd)
add_subdirectory(surround/freesurround)

boca_add_component(dsp channels SOURCES channels/channels.cpp channels/config.cpp)
boca_add_component(dsp format SOURCES format/config.cpp format/format.cpp)

boca_add_component(dsp hdcd SOURCES hdcd/hdcd.cpp)
target_link_libraries(boca_dsp_hdcd PRIVATE libhdcd)

boca_add_component(dsp resample SUPPORT SOURCES resample/config.cpp resample/dllinterface.cpp resample/resample.cpp)
boca_add_component(dsp rnnoise SUPPORT SOURCES rnnoise/config.cpp rnnoise/dllinterface.cpp rnnoise/rnnoise.cpp)
boca_add_component(dsp rubberband SUPPORT SOURCES rubberband/config.cpp rubberband/dllinterface.cpp rubberband/rubberband.cpp)

boca_add_component(dsp surround SOURCES surround/config.cpp surround/surround.cpp)
target_link_libraries(boca_dsp_surround PRIVATE libfreesurround)

boca_add_component(dsp volume SOURCES volume/config.cpp volume/volume.cpp)

# Noise reduction models
if(NOT WIN32)
	install(DIRECTORY rnnoise/boca.dsp.rnnoise
		DESTINATION ${CMAKE_INSTALL_LIBDIR}/boca
		FILE_PERMISSIONS OWNER_READ OWNER_WRITE GROUP_READ WORLD_READ
		DIRECTORY_PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE GROUP_READ GROUP_EXECUTE WORLD_READ WORLD_EXECUTE)
endif()
