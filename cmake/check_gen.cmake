# Name:        check_gen.cmake
# Description: checks that src/recomp/gen was written from the repository's files as they are now
# Version:     0.1.0
# Created:     18-12-2026
# Modified:    18-12-2026
# Author:      Sebastian Toyos
#
# git ignores src/recomp/gen: a checkout or a naming round changes symbols/symbols.txt and the tools, and the
# generated C stays as the last run of tools/pipeline.py left it. Built so, it gives false errors (a symbols.h
# without the accessors the C now uses: 426 of them on 17-12-2026) or a game that stops. The pipeline writes
# src/recomp/gen/inputs.txt, each step with the files it read and their SHA-256, and this compares them with
# the files. CMakeLists.txt runs it each time it builds, before the game's C:
#
#     cmake -DROBOTECH_SOURCE=<repository> -P cmake/check_gen.cmake

set(_stamp "${ROBOTECH_SOURCE}/src/recomp/gen/inputs.txt")
set(_problems "")
set(_from "")
set(_told "")
if(NOT EXISTS "${_stamp}")
    set(_problems "\n    it has no inputs.txt: tools/pipeline.py wrote it before 18-12-2026, or its run stopped")
    set(_from "names")
else()
    file(STRINGS "${_stamp}" _lines REGEX "^[a-z_]+ [^ ]+ [^ ]+$")
    foreach(_line IN LISTS _lines)
        string(REPLACE " " ";" _parts "${_line}")
        list(GET _parts 0 _step)
        list(GET _parts 1 _path)
        list(GET _parts 2 _recorded)
        set(_why "")
        if(_path IN_LIST _told OR "@${_step}" IN_LIST _told)
            # a file several steps read is told of once, at the first of them, and a step not run once
        elseif(_recorded STREQUAL "not-run")
            set(_why "the step ${_step} did not run after the ones before it")
            list(APPEND _told "@${_step}")
        elseif(NOT EXISTS "${ROBOTECH_SOURCE}/${_path}")
            set(_why "${_path}, which the step ${_step} read, is not there")
            list(APPEND _told "${_path}")
        else()
            file(SHA256 "${ROBOTECH_SOURCE}/${_path}" _now)
            if(NOT _now STREQUAL _recorded)
                set(_why "${_path} changed after the step ${_step} read it")
                list(APPEND _told "${_path}")
            endif()
        endif()
        if(NOT _why STREQUAL "")
            # the lines are in the steps' order: the first one that is old is where to run from
            if(_from STREQUAL "")
                set(_from "${_step}")
            endif()
            string(APPEND _problems "\n    ${_why}")
        endif()
    endforeach()
endif()

if(NOT _problems STREQUAL "")
    message(FATAL_ERROR "src/recomp/gen is older than what it is written from:${_problems}\n"
        "To write it again from the first step that read one of them (from names on, some two minutes):\n"
        "    py -u tools/pipeline.py ${_from}\n"
        "To build with it all the same, configure with -DROBOTECH_ANY_GEN=ON.")
endif()
