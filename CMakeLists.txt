cmake_minimum_required(VERSION 3.16)

# Application Version
set(APP_VERSION_MAJOR 0)
set(APP_VERSION_MINOR 1)
set(APP_VERSION_PATCH 0)
set(APP_NAME "C Compiler")

set(CMAKE_VERBOSE_MAKEFILE ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_CURRENT_LIST_DIR}/bin)

# Ensure the bin directory exists
file(MAKE_DIRECTORY ${CMAKE_RUNTIME_OUTPUT_DIRECTORY})

set(ZOS_TOOLCHAIN sdcc)
include($ENV{ZOS_PATH}/cmake/zos_init.cmake)

zos_use(zvb)
find_package(ZVB_SDK REQUIRED)

zos_use(coreutils)
find_package(COREUTILS REQUIRED)
include($ENV{COREUTILS_PATH}/cmake/coreutils_init.cmake)

# When using CMake as a build system, it's possible to mix ASM and C in the compilation
project(cc C ASM)

function(add_program target_name)
    cmake_parse_arguments(ARG "" "" "SRCS;LIBS;ILIBS;DEFS" ${ARGN})

    add_executable(${target_name} ${ARG_UNPARSED_ARGUMENTS})
    target_include_directories(${target_name} PRIVATE ${CMAKE_CURRENT_LIST_DIR}/include)
    target_include_directories(${target_name} PRIVATE $ENV{ZVB_SDK_PATH}/include)

    target_compile_options(${target_name} PRIVATE
        $<$<COMPILE_LANGUAGE:C>:--nostdlib>
        $<$<COMPILE_LANGUAGE:C>:--opt-code-size>
    )
    if(ARG_DEFS)
        target_compile_definitions(${target_name} PRIVATE ${ARG_DEFS})
    endif()

    if(ARG_LIBS)
        target_link_libraries(${target_name} PRIVATE ${ARG_LIBS})
    endif()

    if(ARG_ILIBS)
        foreach(lib IN LISTS ARG_ILIBS)
            # target_link_libraries(${target_name} PUBLIC "-k ${CMAKE_LIBRARY_OUTPUT_DIRECTORY} -l ${lib}.lib")
            zos_link_libraries(${target_name} PRIVATE ${lib})
        endforeach()
    endif()

    zos_add_outputs(${target_name})

    coreutils_add_post_build_artifacts(${target_name})
endfunction()

add_program(cc
    "src/cc/main.c"
    "src/cc/publish.c"
    "src/target/zeal8bit/zos_text.c"
    ILIBS core
)

add_program(cc_parse
    "src/parser/main.c"
    "src/parser/lexer.c"
    "src/parser/parser.c"
    "src/common/common.c"
    "src/common/type.c"
    "src/common/ast_write.c"
    "src/target/zeal8bit/target_args.c"
    "src/target/zeal8bit/target_io.c"
    "src/target/zeal8bit/zos_text.c"
    ILIBS core
)

add_program(cc_codegen
    "src/codegen/main.c"
    "src/codegen/codegen.c"
    "src/common/static_initializer.c"
    "src/codegen/codegen_strings.c"
    "src/common/common.c"
    "src/common/ast_read.c"
    "src/common/ast_reader/ast_reader_init.c"
    "src/common/ast_reader/ast_reader_load_strings.c"
    "src/common/ast_reader/ast_reader_string.c"
    "src/common/ast_reader/ast_reader_read_type_info.c"
    "src/common/ast_reader/ast_reader_begin_program.c"
    "src/common/ast_reader/ast_reader_skip_tag.c"
    "src/common/ast_reader/ast_reader_skip_node.c"
    "src/common/ast_reader/ast_reader_destroy.c"
    "src/target/zeal8bit/target_args.c"
    "src/target/zeal8bit/target_io.c"
    "src/target/zeal8bit/zos_text.c"
    ILIBS core
)

add_program(cc_semantic
    "src/semantic/main.c"
    "src/semantic/semantic.c"
    "src/common/static_initializer.c"
    "src/common/common.c"
    "src/common/ast_read.c"
    "src/common/ast_reader/ast_reader_init.c"
    "src/common/ast_reader/ast_reader_load_strings.c"
    "src/common/ast_reader/ast_reader_string.c"
    "src/common/ast_reader/ast_reader_read_type_info.c"
    "src/common/ast_reader/ast_reader_begin_program.c"
    "src/common/ast_reader/ast_reader_skip_tag.c"
    "src/common/ast_reader/ast_reader_skip_node.c"
    "src/common/ast_reader/ast_reader_destroy.c"
    "src/target/zeal8bit/target_args.c"
    "src/target/zeal8bit/target_io.c"
    "src/target/zeal8bit/zos_text.c"
    ILIBS core
)

add_program(ast_dump
    "src/tools/ast_dump.c"
    "src/common/common.c"
    "src/common/type.c"
    "src/common/ast_read.c"
    "src/common/ast_reader/ast_reader_init.c"
    "src/common/ast_reader/ast_reader_load_strings.c"
    "src/common/ast_reader/ast_reader_string.c"
    "src/common/ast_reader/ast_reader_read_type_info.c"
    "src/common/ast_reader/ast_reader_begin_program.c"
    "src/common/ast_reader/ast_reader_destroy.c"
    "src/common/ast_reader/ast_reader_skip_tag.c"
    "src/common/ast_reader/ast_reader_skip_node.c"
    "src/target/zeal8bit/target_io.c"
    "src/target/zeal8bit/zos_text.c"
    ILIBS core
)


# Create a custom target that increments build number on every build
add_custom_target(increment_build_number
    COMMAND ${CMAKE_COMMAND}
        -DBUILD_NUMBER_FILE=${CMAKE_CURRENT_LIST_DIR}/build_number.txt
        -DVERSION_TEMPLATE=${CMAKE_CURRENT_LIST_DIR}/src/version.h.in
        -DVERSION_OUTPUT=${CMAKE_CURRENT_LIST_DIR}/src/version.h
        -DAPP_VERSION_MAJOR=${APP_VERSION_MAJOR}
        -DAPP_VERSION_MINOR=${APP_VERSION_MINOR}
        -DAPP_VERSION_PATCH=${APP_VERSION_PATCH}
        -DAPP_NAME=${APP_NAME}
        -P ${CMAKE_CURRENT_LIST_DIR}/increment_version.cmake
    BYPRODUCTS ${CMAKE_CURRENT_LIST_DIR}/src/version.h
    COMMENT "Incrementing build number and generating version.h"
)

# Make zshell depend on the version increment
add_dependencies(cc increment_build_number)

# Stop target builds before code/static storage can overlap the streaming reader.
find_program(CC_PYTHON NAMES python3)
if(NOT CC_PYTHON)
    message(FATAL_ERROR "Python 3 is required to check compiler memory bounds")
endif()
add_custom_target(check_target_memory ALL
    COMMAND ${CC_PYTHON} ${CMAKE_CURRENT_LIST_DIR}/tests/check_target_memory.py
            --maps ${CMAKE_CURRENT_LIST_DIR}/debug
    COMMENT "Checking compiler memory bounds"
)
add_dependencies(check_target_memory cc_parse_bin cc_semantic_bin cc_codegen_bin ast_dump_bin)

# Produce the installable TF directory in ordinary ZDE and collection builds.
add_custom_target(stage_install ALL
    COMMAND ${CC_PYTHON} ${CMAKE_CURRENT_LIST_DIR}/stage.py --dist
    COMMENT "Staging the Zeal CC bin and lib directories"
)
add_dependencies(stage_install cc_bin check_target_memory)
