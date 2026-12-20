cmake_minimum_required(VERSION 3.24)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(CMAKE_C_COMPILER "clang" CACHE STRING "C compiler" FORCE)
set(CMAKE_CXX_COMPILER "clang++" CACHE STRING "C++ compiler" FORCE)

# set (CMAKE_C_FLAGS "" CACHE STRING "C flags" FORCE)
# set (CMAKE_CXX_FLAGS "" CACHE STRING "C++ flags" FORCE)

project(ra LANGUAGES C CXX)

set(CMAKE_C_STANDARD 17)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR})
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR})

set(CMAKE_BUILD_RPATH_USE_ORIGIN ON)
set(CMAKE_INSTALL_RPATH "$ORIGIN/rt")
set(CMAKE_BUILD_RPATH "$ORIGIN/rt")
set(CMAKE_BUILD_WITH_INSTALL_RPATH TRUE)

# Optional: keep the source tree clean by using an out-of-source build.
if("${CMAKE_SOURCE_DIR}" STREQUAL "${CMAKE_BINARY_DIR}")
    message(WARNING "In-source build detected. It is recommended to build in a separate directory.")
endif()

add_compile_options(
    -mssse3
    -fms-extensions
    -fdelayed-template-parsing
    -Wno-incompatible-pointer-types
    -ggdb
    "SHELL:-ivfsoverlay ${CMAKE_SOURCE_DIR}/dows-release/win.yaml"
    "SHELL:-ivfsoverlay ${CMAKE_SOURCE_DIR}/ra.yaml"
#    -fsanitize=address
)
#add_link_options(-fsanitize=address)

include_directories(SYSTEM dows-release/include dows-release/idl)
include_directories(
    ../../sdl-release/include
)

# TODO: enable LTO for Release when ready.
# add_compile_options($<$<CONFIG:Release>:-flto=thin>)

set(DOWS ${CMAKE_SOURCE_DIR}/dows-release)
get_filename_component(ROOT ${CMAKE_SOURCE_DIR}/.. ABSOLUTE)
set(SRC ${ROOT}/src)
set(RC ${ROOT}/rcheevos/src)
set(GEN ${CMAKE_BINARY_DIR}/gen)

file(MAKE_DIRECTORY ${GEN})
execute_process(
    COMMAND bash ${ROOT}/RAInterface/MakeBuildVer.sh ${GEN}/RA_BuildVer.h RAIntegration RA_INTEGRATION
    WORKING_DIRECTORY ${ROOT}
)

include(${CMAKE_SOURCE_DIR}/srcs.cmake)

add_library(ra SHARED ${RA_SOURCES} ${DEVKIT_SOURCES} ${RCHEEVOS_SOURCES} dll.c compat/stubs.cpp)

#set_source_files_properties(${DEVKIT_SOURCES} PROPERTIES COMPILE_OPTIONS "-include;${CMAKE_SOURCE_DIR}/compat/msvc_prelude.h")
foreach(f ${RA_SOURCES} ${DEVKIT_SOURCES})
    set_source_files_properties(${f} PROPERTIES COMPILE_OPTIONS "-include;${CMAKE_SOURCE_DIR}/compat/msvc_prelude.h;-include;${SRC}/pch.h")
endforeach()

set_source_files_properties(${RCHEEVOS_SOURCES} PROPERTIES COMPILE_OPTIONS "-UWINVER")

target_include_directories(ra PRIVATE
    /dows
    /ra
    ${GEN}
    ${ROOT}
    ${ROOT}/rapidjson/include
    ${SRC}/devkit
    ${SRC}
    ${ROOT}/rcheevos/include
    ${ROOT}/GSL/include
    ${ROOT}/RAInterface
    ${RC}
    ${RC}/client
    ${DOWS}/include
    ${DOWS}/include/ddk
    ${DOWS}/include/atl
    ${DOWS}/idl
)

target_compile_definitions(ra PRIVATE
    DOWS __WINESRC__ WINE_UNICODE_NATIVE WINE_UNIX_LIB _M_X64 _WIN64 UNICODE _UNICODE
    WINVER=0x0600 _WIN32_WINNT=0x0600 _WIN32_IE=0x0600 _RICHEDIT_VER=0x0300
    _CRT_SECURE_NO_WARNINGS _WCHAR_T_DEFINED _WCTYPE_T_DEFINED
    RC_CLIENT_SUPPORTS_HASH RC_CLIENT_SUPPORTS_RAINTEGRATION
    NDEBUG
)

target_compile_options(ra PRIVATE -fvisibility=default)

target_link_directories(ra PRIVATE ${DOWS}/lib)
target_link_libraries(ra PRIVATE
    ${DOWS}/lib/libuser32.so
    ${DOWS}/lib/libgdi32.so
    ${DOWS}/lib/libcomctl32.so
    ${DOWS}/lib/libole32.so
    ${DOWS}/lib/libwindowscodecs.so
    ${DOWS}/lib/libdows.so
    ${DOWS}/lib/libshcore.so
    ${DOWS}/libatl.a
    pthread m
)
target_link_options(ra PRIVATE "-Wl,--version-script=${CMAKE_SOURCE_DIR}/ra.sym" -Wl,--allow-shlib-undefined)

set(RES_FILE ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/ra.res)
add_custom_command(
    OUTPUT ${RES_FILE}
    COMMAND env ASAN_OPTIONS=detect_leaks=0 ${DOWS}/wrc
        -I${SRC} -I${GEN}
        -I${DOWS}/include -I${DOWS}/idl
        -D_WIN64
        -o ${RES_FILE}
        ${SRC}/RA_Shared.rc
    DEPENDS ${SRC}/RA_Shared.rc ${SRC}/RA_Resource.h
    COMMENT "Compiling RA_Shared.rc with wrc"
    VERBATIM
)
add_custom_target(ra_res ALL DEPENDS ${RES_FILE})
add_dependencies(ra ra_res)
