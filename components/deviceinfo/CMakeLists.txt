# Device info components

if(WIN32)
	boca_add_component(deviceinfo cdrip SUPPORT SOURCES cdrip/cdrip.cpp cdrip/dllinterface.cpp)
	target_link_libraries(boca_deviceinfo_cdrip PRIVATE ws2_32)
elseif(BOCA_OPENBSD)
	boca_add_component(deviceinfo cdparanoia SOURCES cdparanoia/cdparanoia.cpp)
	target_link_libraries(boca_deviceinfo_cdparanoia PRIVATE system-cdda-interface)
elseif(NOT BOCA_HAIKU)
	boca_add_component(deviceinfo cdio SOURCES cdio/cdio.cpp)
	target_link_libraries(boca_deviceinfo_cdio PRIVATE system-cdio)
endif()
