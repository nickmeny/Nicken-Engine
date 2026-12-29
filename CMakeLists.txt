cmake_minimum_required(VERSION 3.15)
project(engine C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)


if(MSVC)
    set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
endif()

include(FetchContent)


FetchContent_Declare(
    luajit
    GIT_REPOSITORY https://github.com/LuaJIT/LuaJIT.git
    GIT_TAG        v2.1
)
FetchContent_MakeAvailable(luajit)

if(MSVC)
    set(LUAJIT_LIB_NAME "lua51.lib")
else()
    set(LUAJIT_LIB_NAME "libluajit.a")
endif()

set(LUAJIT_LIB_PATH "${luajit_SOURCE_DIR}/src/${LUAJIT_LIB_NAME}")

if(NOT EXISTS "${LUAJIT_LIB_PATH}")
    message(STATUS "Compiling LuaJIT library for target: ${CMAKE_SYSTEM_NAME}...")

    if(MSVC)
        find_program(CL_IN_PATH cl)
        set(LUAJIT_BAT "${CMAKE_BINARY_DIR}/build_luajit_msvc.bat")
        file(TO_NATIVE_PATH "${luajit_SOURCE_DIR}/src" LUAJIT_SRC_NATIVE)

        if(CL_IN_PATH)
            file(WRITE "${LUAJIT_BAT}"
                "@echo off\r\n"
                "cd /d \"${LUAJIT_SRC_NATIVE}\" || exit /b 1\r\n"
                "call msvcbuild.bat static || exit /b 1\r\n"
            )
        else()
            get_filename_component(CL_DIR "${CMAKE_C_COMPILER}" DIRECTORY)
            get_filename_component(VCVARS_BAT "${CL_DIR}/../../../../../../Auxiliary/Build/vcvarsall.bat" ABSOLUTE)

            if(NOT EXISTS "${VCVARS_BAT}")
                message(FATAL_ERROR
                    "Could not locate vcvarsall.bat at: ${VCVARS_BAT}\n"
                    "Run CMake from 'x64 Native Tools Command Prompt for VS' or open the folder directly in Visual Studio."
                )
            endif()

            if(CMAKE_SIZEOF_VOID_P EQUAL 8)
                set(LUAJIT_VC_ARCH "x64")
            else()
                set(LUAJIT_VC_ARCH "x86")
            endif()

            file(TO_NATIVE_PATH "${VCVARS_BAT}" VCVARS_BAT_NATIVE)
            file(WRITE "${LUAJIT_BAT}"
                "@echo off\r\n"
                "call \"${VCVARS_BAT_NATIVE}\" ${LUAJIT_VC_ARCH} || exit /b 1\r\n"
                "cd /d \"${LUAJIT_SRC_NATIVE}\" || exit /b 1\r\n"
                "call msvcbuild.bat static || exit /b 1\r\n"
            )
        endif()

        file(TO_NATIVE_PATH "${LUAJIT_BAT}" LUAJIT_BAT_NATIVE)
        execute_process(
            COMMAND cmd /c "${LUAJIT_BAT_NATIVE}"
            RESULT_VARIABLE LUAJIT_BUILD_RESULT
        )
    else()
        include(ProcessorCount)
        ProcessorCount(NPROC)
        if(NPROC EQUAL 0)
            set(NPROC 4)
        endif()

        find_program(MAKE_EXE NAMES make mingw32-make)
        if(NOT MAKE_EXE)
            message(FATAL_ERROR "GNU make (make or mingw32-make) not found! Needed to build LuaJIT.")
        endif()

        if(WIN32 AND CMAKE_CROSSCOMPILING)
            set(LUAJIT_BUILD_ARGS -j${NPROC} HOST_CC=gcc CROSS=x86_64-w64-mingw32- TARGET_SYS=Windows BUILDMODE=static)
        else()
            set(LUAJIT_BUILD_ARGS -j${NPROC} BUILDMODE=static)
        endif()

        execute_process(
            COMMAND "${MAKE_EXE}" ${LUAJIT_BUILD_ARGS}
            WORKING_DIRECTORY "${luajit_SOURCE_DIR}/src"
            RESULT_VARIABLE LUAJIT_BUILD_RESULT
        )
    endif()

    if(NOT LUAJIT_BUILD_RESULT EQUAL 0 OR NOT EXISTS "${LUAJIT_LIB_PATH}")
        message(FATAL_ERROR "Failed to build LuaJIT (exit code: ${LUAJIT_BUILD_RESULT})!")
    endif()
endif()

add_library(luajit STATIC IMPORTED GLOBAL)
set_target_properties(luajit PROPERTIES
    IMPORTED_LOCATION "${LUAJIT_LIB_PATH}"
    INTERFACE_INCLUDE_DIRECTORIES "${luajit_SOURCE_DIR}/src"
)
if(UNIX AND NOT APPLE)
    set_property(TARGET luajit PROPERTY INTERFACE_LINK_LIBRARIES m dl pthread)
endif()

FetchContent_Declare(
    raylib
    GIT_REPOSITORY https://github.com/raysan5/raylib.git
    GIT_TAG        6.0
)
set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(raylib)


FetchContent_Declare(
    raygui
    GIT_REPOSITORY https://github.com/raysan5/raygui.git
    GIT_TAG        5.0
)
FetchContent_MakeAvailable(raygui)

if(NOT TARGET raygui)
    add_library(raygui INTERFACE)
    target_include_directories(raygui INTERFACE ${raygui_SOURCE_DIR}/src)
endif()


file(GLOB_RECURSE ALL_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.c"
)

set(ENGINE_SOURCES ${ALL_SOURCES})
list(FILTER ENGINE_SOURCES EXCLUDE REGEX "/src/runtime_main\\.c$")

set(RUNTIME_SOURCES ${ALL_SOURCES})
list(FILTER RUNTIME_SOURCES EXCLUDE REGEX "/src/editor/.*\\.c$")
list(FILTER RUNTIME_SOURCES EXCLUDE REGEX "/src/(main|CLI)\\.c$")

add_executable(engine ${ENGINE_SOURCES})

target_include_directories(engine PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/include"
)

target_link_libraries(engine PRIVATE
    raylib
    luajit
    raygui
)

if(WIN32)
    target_link_libraries(engine PRIVATE opengl32 gdi32 winmm shell32 user32)
    if(MINGW)
        target_link_options(engine PRIVATE -static -static-libgcc)
    endif()
elseif(UNIX AND NOT APPLE)
    target_link_libraries(engine PRIVATE X11 m pthread dl)
endif()

if(MSVC)
    target_compile_options(engine PRIVATE /W4 /utf-8)
else()
    target_compile_options(engine PRIVATE -Wall -Wextra)
endif()

add_executable(nicken_runtime ${RUNTIME_SOURCES})

target_include_directories(nicken_runtime PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/include"
)

target_link_libraries(nicken_runtime PRIVATE
    raylib
    luajit
)

target_compile_definitions(nicken_runtime PRIVATE EXPORT_BUILD)

if(WIN32)
    target_link_libraries(nicken_runtime PRIVATE opengl32 gdi32 winmm shell32 user32)
    if(MSVC)
        target_link_options(nicken_runtime PRIVATE /SUBSYSTEM:WINDOWS /ENTRY:mainCRTStartup)
    elseif(MINGW)
        target_link_options(nicken_runtime PRIVATE -static -static-libgcc -mwindows)
    endif()
elseif(UNIX AND NOT APPLE)
    target_link_libraries(nicken_runtime PRIVATE X11 m pthread dl)
endif()

if(MSVC)
    target_compile_options(nicken_runtime PRIVATE /W4 /utf-8)
else()
    target_compile_options(nicken_runtime PRIVATE -Wall -Wextra)
endif()

set_property(DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}" PROPERTY VS_STARTUP_PROJECT engine)
set_property(TARGET engine PROPERTY VS_DEBUGGER_WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}")


add_custom_target(run
    COMMAND $<TARGET_FILE:engine> run main.lua
    DEPENDS engine
    WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}"
    USES_TERMINAL
)

add_custom_target(init
    COMMAND $<TARGET_FILE:engine> init
    DEPENDS engine
    WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}"
    USES_TERMINAL
)

add_custom_target(editor
    COMMAND $<TARGET_FILE:engine> editor
    DEPENDS engine
    WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}"
    USES_TERMINAL
)