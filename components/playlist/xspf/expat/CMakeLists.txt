# Expat XML parser library

set(sources xmlparse.c xmlrole.c xmltok.c)

if(WIN32)
	list(APPEND sources random_rand_s.c)
endif()

boca_add_static_library(libexpat ${sources})

target_include_directories(libexpat PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")

# Linked statically, so MSVC does not import the functions from a DLL
target_compile_definitions(libexpat PUBLIC XML_STATIC)

# Visual C++ builds use wide characters, as smooth's String does on Windows.
if(MSVC)
	target_compile_definitions(libexpat PUBLIC HAVE_MEMMOVE XML_UNICODE_WCHAR_T)
else()
	target_compile_definitions(libexpat PRIVATE HAVE_EXPAT_CONFIG_H XML_POOR_ENTROPY)
endif()
