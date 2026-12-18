# Name:        CMakeLists.txt
# Description: build of Robotech: Battlecry recompiled with xboxrecomp (the game's executable and the
#              toolkit's runtime libraries)
# Version:     0.1.0
# Created:     25-10-2026
# Modified:    17-12-2026
# Author:      Sebastian Toyos
#
# Started from xboxrecomp's templates/new-game/CMakeLists.txt (MIT, see licenses/xboxrecomp.txt). The
# toolkit is expected next to this repo (../xboxrecomp), at the version xboxrecomp.txt names; override
# XBOXRECOMP_DIR for another place, and ROBOTECH_ANY_XBOXRECOMP to build with another version.
cmake_minimum_required(VERSION 3.20)

project(robotech_battlecry C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

# Common definitions
add_compile_definitions(
    WIN32_LEAN_AND_MEAN
    NOMINMAX
)

# Record every indirect-call target the game reaches, and dump them on exit or
# on a crash: tools/pipeline.py feeds them back to the disassembler as function
# starts it could not find on its own (xboxrecomp's icall feedback). Set before
# the toolkit is added, because its kernel library records them too.
option(ROBOTECH_ICALL_FEEDBACK "Record the game's indirect-call targets" ON)
if(ROBOTECH_ICALL_FEEDBACK)
    add_compile_definitions(
        RECOMP_ICALL_FEEDBACK
        RECOMP_ICALL_FEEDBACK_PATH="analysis/icall_targets.dump"
    )
endif()

# ── xboxrecomp toolkit ──────────────────────────────────────────
#
# Option A: xboxrecomp as a subdirectory (simplest)
#   Place xboxrecomp/ next to your game project and use a relative path.
#
# Option B: find_package (if you install xboxrecomp system-wide)
#   find_package(xboxrecomp REQUIRED)
#
# Adjust this path to point to your xboxrecomp clone:
set(XBOXRECOMP_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../xboxrecomp" CACHE PATH
    "Path to the xboxrecomp toolkit root directory")

# The version is pinned: another one builds, but gives another disassembly, other C and another runtime
option(ROBOTECH_ANY_XBOXRECOMP "Build with whatever xboxrecomp is in XBOXRECOMP_DIR" OFF)
set(XBOXRECOMP_PIN "${CMAKE_CURRENT_SOURCE_DIR}/xboxrecomp.txt")
if(NOT ROBOTECH_ANY_XBOXRECOMP)
    include(cmake/check_xboxrecomp.cmake)
    add_custom_target(xboxrecomp_version ALL
        COMMAND ${CMAKE_COMMAND} "-DXBOXRECOMP_DIR=${XBOXRECOMP_DIR}" "-DXBOXRECOMP_PIN=${XBOXRECOMP_PIN}"
                -P "${CMAKE_CURRENT_SOURCE_DIR}/cmake/check_xboxrecomp.cmake"
        COMMENT "Checking xboxrecomp's version" VERBATIM)
endif()

# Add xboxrecomp as a subdirectory -- this builds all 6 runtime libraries
# and provides the 'xboxrecomp' umbrella target to link against.
add_subdirectory(${XBOXRECOMP_DIR} ${CMAKE_BINARY_DIR}/xboxrecomp)

# ── Recompiled game executable ──────────────────────────────────

# Collect generated recompiled code.
# The recomp pipeline outputs files into src/recomp/gen/, laid out by subject in
# folders (tools/organize_gen.py: engine/vcTexture.c, xdk/d3d8.c...), hence
# GLOB_RECURSE.
# CONFIGURE_DEPENDS so re-running the recompiler picks up added/removed files
# without a manual re-configure. A plain GLOB is evaluated once at configure
# time, so a newly generated file (an extra chunk, recomp_stubs_unresolved.c)
# is silently left out of the build and shows up as unresolved externals.
file(GLOB_RECURSE RECOMP_GEN_SOURCES CONFIGURE_DEPENDS "src/recomp/gen/*.c")

# git ignores src/recomp/gen, so a checkout or a naming round leaves it older than symbols.txt and the tools
# it is written from. Each build first compares the files tools/pipeline.py read with what they are now
# (src/recomp/gen/inputs.txt) and stops if one changed, saying from which step to run the pipeline again.
option(ROBOTECH_ANY_GEN "Build with whatever src/recomp/gen holds, however old" OFF)
if(NOT ROBOTECH_ANY_GEN)
    add_custom_target(gen_version ALL
        COMMAND ${CMAKE_COMMAND} "-DROBOTECH_SOURCE=${CMAKE_CURRENT_SOURCE_DIR}"
                -P "${CMAKE_CURRENT_SOURCE_DIR}/cmake/check_gen.cmake"
        COMMENT "Checking src/recomp/gen against what it is written from" VERBATIM)
endif()

# The XDK's libraries the port answers whole at their API (PENDING, "The libraries"): their recompiled C
# leaves the build, and a file of traps takes its place (console-decomp's xbox_libraries_out,
# tools/console/xbox/docs/libraries.md), so that one of their functions reached stops the game and says
# which. The names are the files of src/recomp/gen/xdk/ (out: dsound, xapi_usb, d3d8, crt; still in:
# xapi). A function of a library out that src/*.c writes gets no trap, so the traps follow those files.
set(ROBOTECH_XDK_OUT dsound xapi_usb d3d8 crt)
include(tools/console/xbox/cmake/libraries_out.cmake)
file(GLOB XDK_HAND_SOURCES CONFIGURE_DEPENDS "src/*.c")
xbox_libraries_out(RECOMP_GEN_SOURCES
    GENERATED "${CMAKE_CURRENT_SOURCE_DIR}/src/recomp/gen/xdk"
    LIBRARIES ${ROBOTECH_XDK_OUT}
    HAND ${XDK_HAND_SOURCES})

# RAD's Bink, out the same way (PENDING, decision 7): the 9 entries the game reaches are answered by
# src/bink_bridge.c through the port's movie interface (src/movie/movie.h), and the 14 files of
# src/recomp/gen/bink/ leave the build, so none of RAD's code is in the executable.
set(ROBOTECH_BINK_OUT bink bink16 bink16m bink16mx bink16x2 bink32 bink32a bink32m bink32mx bink32x2
    bink4444 bink5551 binkdata binkyuy2)
xbox_libraries_out(RECOMP_GEN_SOURCES
    GENERATED "${CMAKE_CURRENT_SOURCE_DIR}/src/recomp/gen/bink"
    LIBRARIES ${ROBOTECH_BINK_OUT}
    HAND ${XDK_HAND_SOURCES})

# The game's functions written by hand (src/game/, by subject), each in its
# recompiled version's place
file(GLOB_RECURSE GAME_HAND_SOURCES CONFIGURE_DEPENDS "src/game/*.c")

# The game's functions the decompiler writes (tools/decompile.py build, a file per subject), each in its
# recompiled version's place too
file(GLOB_RECURSE DECOMPILED_SOURCES CONFIGURE_DEPENDS "src/decompiled/*.c")

# The movies' backend: MPEG-1 and MP2 through pl_mpeg (third_party/pl_mpeg, MIT, one header). Without the
# header the build has one with no movies, and the game goes on past each as the original does past one
# missing from the disc. -DROBOTECH_MOVIE_BACKEND=FILE.c builds another one of src/movie/movie.h
if(DEFINED ROBOTECH_MOVIE_BACKEND)
    message(STATUS "the movies' backend: ${ROBOTECH_MOVIE_BACKEND}")
elseif(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/third_party/pl_mpeg/pl_mpeg.h")
    set(ROBOTECH_MOVIE_BACKEND src/movie/movie_mpeg1.c)
else()
    set(ROBOTECH_MOVIE_BACKEND src/movie/movie_none.c)
    message(STATUS "third_party/pl_mpeg/pl_mpeg.h is not there: this build plays no movies (src/movie/movie_none.c)")
endif()

# Core game sources: the game's code and the port's, which every world runs (src/world.h). main.c and
# the video backend are the executable's own, below.
set(GAME_SOURCES
    ${GAME_HAND_SOURCES}
    ${DECOMPILED_SOURCES}
    src/recomp_manual.c
    src/d3d11_bridge.c
    src/d3d_resources.c
    src/vertex_program_hlsl.c
    src/input_bridge.c
    src/dsound_bridge.c
    src/sound_mixer.c
    # the game's Bink answered at its API, and the port's movie interface (src/movie/movie.h): one
    # backend a format (ROBOTECH_MOVIE_BACKEND, above)
    src/bink_bridge.c
    ${ROBOTECH_MOVIE_BACKEND}
    # keeps xboxrecomp's emulated APU (xemu's, LGPL) out of the link: nothing starts it
    src/apu_out.c
    src/clock_bridge.c
    # the C runtime at its API: the maths, the printf family, and the heap, strings, compiler's helpers
    src/crt_math.c
    src/crt_format.c
    src/crt_bridge.c
    # the port's fixes of the game's own bugs, each behind a setting
    src/port_fixes.c
    # the engine's fixed limits a setting can raise (symbols/limits.txt)
    src/port_limits.c
    # what two runs are compared by: each picture's hash, and the game's state with it
    src/state_record.c
    src/xapi_bridge.c
    # the port's system interface (src/sys/sys.h): one backend a platform
    src/sys/sys_win32.c
    # a second world in the same process, when asked for (ROBOTECH_SECOND_WORLD)
    src/world.c
    # Add game-specific sources here, e.g.:
    # src/asset_loader.c
    # src/custom_renderer.c
)

# What each module that runs the game is built with: the toolkit's headers, and the generated ones.
set(GAME_INCLUDES
    ${CMAKE_CURRENT_SOURCE_DIR}/src
    ${CMAKE_CURRENT_SOURCE_DIR}/src/recomp
    # recomp_funcs.h, for the generated files laid out in folders below it
    ${CMAKE_CURRENT_SOURCE_DIR}/src/recomp/gen
    # decomp.h, for the C written by hand
    ${CMAKE_CURRENT_SOURCE_DIR}/src/game
    # decompiled.h and x86.h, for the decompiled C
    ${CMAKE_CURRENT_SOURCE_DIR}/src/decompiled
    ${XBOXRECOMP_DIR}/include
    # pl_mpeg.h, for the movies' backend
    ${CMAKE_CURRENT_SOURCE_DIR}/third_party/pl_mpeg
)
set(GAME_SYSTEM_LIBRARIES
    d3d11
    # the vertex programs' shaders, compiled as the game draws them (ROBOTECH_VP_GPU)
    d3dcompiler
    dxgi
    dxguid
    $<IF:$<BOOL:${MINGW}>,xinput1_4,xinput>   # see src/input/CMakeLists.txt
    winmm
    # Lets the fault handler resolve the host RIP back to the generated
    # function's symbol, i.e. to the guest function that faulted.
    dbghelp
)

# The recomp pipeline also generates a dispatch header and function declarations.
# These are included by the generated .c files:
#   src/recomp/gen/recomp_funcs.h    - extern declarations for all recompiled functions
#   src/recomp/recomp_dispatch.h     - binary search dispatch table
#   src/recomp/recomp_types.h        - register model, ICALL macros, MEM helpers

# Compiled once, linked twice: the executable is the world shown, robotech_world.dll the second world
# (src/world.h), each with its own copy of every static, the registers and the guest's memory.
add_library(robotech_objects OBJECT
    ${GAME_SOURCES}
    ${RECOMP_GEN_SOURCES}
)
target_link_libraries(robotech_objects PRIVATE xboxrecomp)
if(TARGET gen_version)
    add_dependencies(robotech_objects gen_version)
endif()
target_include_directories(robotech_objects PRIVATE ${GAME_INCLUDES})

add_executable(${PROJECT_NAME} WIN32
    src/main.c
    # the port's video interface (src/video/video.h): one backend a platform
    src/video/video_d3d11.c
    $<TARGET_OBJECTS:robotech_objects>
)

if(TARGET xboxrecomp_version)
    add_dependencies(${PROJECT_NAME} xboxrecomp_version)
endif()

# Link against the xboxrecomp umbrella target (all 6 runtime libraries)
target_link_libraries(${PROJECT_NAME} PRIVATE xboxrecomp)

# Include paths for generated recomp headers
target_include_directories(${PROJECT_NAME} PRIVATE ${GAME_INCLUDES})

# Windows SDK libraries needed at link time
target_link_libraries(${PROJECT_NAME} PRIVATE ${GAME_SYSTEM_LIBRARIES})

# MSVC-specific: large address aware, increase section limit for big generated files
if(MSVC)
    target_link_options(${PROJECT_NAME} PRIVATE
        /LARGEADDRESSAWARE
    )
    # The generated code files can be very large. Increase object file section limit.
    # /MP6: the generated chunks are one project, so MSBuild would compile them
    # one at a time; six at once is half of the 12-thread dev machine.
    target_compile_options(${PROJECT_NAME} PRIVATE /bigobj /MP6)
    # C4113 as an error: CALL(name, ...) handed a function written by hand, which takes its arguments
    # in C, would run it with none; a function becomes written by hand and its calls must change.
    target_compile_options(${PROJECT_NAME} PRIVATE /we4113)
    target_compile_options(robotech_objects PRIVATE /bigobj /MP6 /we4113)
endif()

# ── Which functions run ─────────────────────────────────────────
#
# A build that records which of the game's functions run, for tools/function_runs.py: off by default, and
# for a build folder of its own (src/trace/trace.cmake has how). Off, the build is as if this were not here.
option(ROBOTECH_TRACE_FUNCTIONS "Record which of the game's functions run (tools/function_runs.py)" OFF)
if(ROBOTECH_TRACE_FUNCTIONS)
    include(src/trace/trace.cmake)
endif()

# ── The second world ────────────────────────────────────────
#
# robotech_world.dll: the game's code and the port's again, from the same objects, as a module the
# executable loads when ROBOTECH_SECOND_WORLD=1 (src/world.h): its own entry (src/world_dll.c) in place of
# main.c, and a video backend that draws nothing (src/video/video_null.c). Beside the executable; unused
# unless that setting is on. Not with the trace build, whose marks are the executable's.
if(NOT ROBOTECH_TRACE_FUNCTIONS)
    add_library(robotech_world SHARED
        src/world_dll.c
        src/video/video_null.c
        $<TARGET_OBJECTS:robotech_objects>
    )
    target_link_libraries(robotech_world PRIVATE xboxrecomp ${GAME_SYSTEM_LIBRARIES})
    target_include_directories(robotech_world PRIVATE ${GAME_INCLUDES})
    add_dependencies(${PROJECT_NAME} robotech_world)
endif()

# ── The checks' programs ────────────────────────────────────────
#
# Built with the game, into build/tests/: tools/check_pads.py's stand-in for Windows' XInput, which Windows
# would load instead of its own if it were beside the game's executable, and the video interface's checks.
set(ROBOTECH_TESTS_DIR "${CMAKE_BINARY_DIR}/tests")
add_library(xinput_stand_in SHARED tests/pads/xinput1_4.c tests/pads/xinput1_4.def)
add_executable(test_video tests/video/test_video.c src/video/video_d3d11.c src/vertex_program_hlsl.c)
target_include_directories(test_video PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src ${XBOXRECOMP_DIR}/include)
target_link_libraries(test_video PRIVATE xboxrecomp d3d11 d3dcompiler dxgi dxguid winmm dbghelp
    $<IF:$<BOOL:${MINGW}>,xinput1_4,xinput>)
set_target_properties(xinput_stand_in PROPERTIES OUTPUT_NAME xinput1_4 PREFIX "")
# ($<1:...>: no folder for each configuration)
set_target_properties(xinput_stand_in test_video PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "$<1:${ROBOTECH_TESTS_DIR}>"
    LIBRARY_OUTPUT_DIRECTORY "$<1:${ROBOTECH_TESTS_DIR}>"
    ARCHIVE_OUTPUT_DIRECTORY "$<1:${ROBOTECH_TESTS_DIR}>")

# The C runtime written by hand against its recompiled originals (tests/crt/test_crt.c): built only when
# asked for (--target test_crt), as it takes the recompiled crt.c, which the game no longer does.
find_package(Python3 COMPONENTS Interpreter)
if(Python3_Interpreter_FOUND)
    set(CRT_ORIGINALS "${ROBOTECH_TESTS_DIR}/crt_originals.c")
    add_custom_command(OUTPUT "${CRT_ORIGINALS}"
        COMMAND ${Python3_EXECUTABLE} "${CMAKE_CURRENT_SOURCE_DIR}/tests/crt/originals.py"
                "${CMAKE_CURRENT_SOURCE_DIR}/src/recomp/gen/xdk/crt.c" "${CRT_ORIGINALS}"
        DEPENDS tests/crt/originals.py src/recomp/gen/xdk/crt.c
        VERBATIM)
    add_executable(test_crt EXCLUDE_FROM_ALL tests/crt/test_crt.c src/crt_math.c src/crt_format.c
        src/crt_bridge.c "${CRT_ORIGINALS}")
    target_include_directories(test_crt PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/src
        ${CMAKE_CURRENT_SOURCE_DIR}/src/recomp
        ${CMAKE_CURRENT_SOURCE_DIR}/src/recomp/gen
        ${CMAKE_CURRENT_SOURCE_DIR}/src/game
        ${XBOXRECOMP_DIR}/include)
    target_link_libraries(test_crt PRIVATE xboxrecomp d3d11 dxgi dxguid winmm dbghelp
        $<IF:$<BOOL:${MINGW}>,xinput1_4,xinput>)
    set_target_properties(test_crt PROPERTIES RUNTIME_OUTPUT_DIRECTORY "$<1:${ROBOTECH_TESTS_DIR}>")
endif()

# ── Game-specific additions ─────────────────────────────────────
#
# Add any game-specific libraries, loaders, or custom renderers below.
# Examples:
#
# # Custom texture loader for your game's format
# target_sources(${PROJECT_NAME} PRIVATE src/texture_loader.c)
#
# # If your game uses RenderWare, you may need a RW bridge layer
# target_sources(${PROJECT_NAME} PRIVATE src/rw_bridge.c)
#
# # Additional compile definitions for debugging
# target_compile_definitions(${PROJECT_NAME} PRIVATE
#     ENABLE_ICALL_TRACE=1
#     VERBOSE_KERNEL_LOG=1
# )
