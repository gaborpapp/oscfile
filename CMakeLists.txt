cmake_minimum_required (VERSION 3.5...3.31)

# link the MSVC runtime statically, so the executables run without the VC redistributable
set (CMAKE_POLICY_DEFAULT_CMP0091 NEW)
set (CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")

project (oscfile C)

set (OSCFILE_VERSION "0.1.0")

set (LIBS "")
set (COMPAT_SOURCES "")

if (NOT MSVC)
	set (LIBS "-lm")
endif ()

# liblo: use the system one if pkg-config knows about it
find_package (PkgConfig) # ${PKG_CONFIG_FOUND}
if (PKG_CONFIG_FOUND)
	pkg_search_module (LIBLO liblo)
endif ()

if (LIBLO_FOUND)
	include_directories (${LIBLO_INCLUDE_DIRS})
	set (LIBS ${LIBS} ${LIBLO_LDFLAGS})
else ()
	# otherwise (e.g. on Windows) download it and link it statically
	if (CMAKE_VERSION VERSION_LESS 3.28)
		message (FATAL_ERROR "liblo not found via pkg-config; building it from source needs CMake >= 3.28")
	endif ()
	message (STATUS "liblo not found via pkg-config, building it from source")

	include (FetchContent)
	set (WITH_TOOLS OFF CACHE BOOL "" FORCE)
	set (WITH_TESTS OFF CACHE BOOL "" FORCE)
	set (WITH_EXAMPLES OFF CACHE BOOL "" FORCE)
	set (WITH_CPP_TESTS OFF CACHE BOOL "" FORCE)
	set (WITH_STATIC ON CACHE BOOL "" FORCE)
	FetchContent_Declare (liblo
		GIT_REPOSITORY https://github.com/radarsat1/liblo.git
		GIT_TAG 0.36
		GIT_SHALLOW TRUE
		SOURCE_SUBDIR cmake
		EXCLUDE_FROM_ALL)
	FetchContent_MakeAvailable (liblo)
	set (LIBS ${LIBS} liblo_static)
endif ()

if (MSVC)
	# MSVC has no getopt
	include_directories (win32)
	set (COMPAT_SOURCES win32/getopt.c)
	add_definitions (/D_CRT_SECURE_NO_WARNINGS)
endif ()

# oscrec
add_executable (oscrec oscrec.c ${COMPAT_SOURCES})
target_link_libraries (oscrec ${LIBS})
install (TARGETS oscrec DESTINATION bin)

# oscplay
add_executable (oscplay oscplay.c ${COMPAT_SOURCES})
target_link_libraries (oscplay ${LIBS})
install (TARGETS oscplay DESTINATION bin)

# oscfile
install (PROGRAMS oscfile DESTINATION bin)
