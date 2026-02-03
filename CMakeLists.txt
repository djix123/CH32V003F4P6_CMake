#THIS FILE IS AUTO GENERATED FROM THE TEMPLATE! DO NOT CHANGE!
set(CMAKE_SYSTEM_NAME Generic)
set(CMAKE_SYSTEM_VERSION 1)
cmake_minimum_required(VERSION 3.16)

# set compiler path
#set(GCC_PATH /Users/jgiles/tools/riscv-gnu/bin)
#set(GCC_PATH /Users/jgiles/tools/xpack-riscv-none-elf-gcc-12.2.0-1/bin)
set(GCC_PATH /Users/jgiles/tools/xpack-riscv-none-elf-gcc-15.2.0-1/bin)
#set(GCC_PATH /Users/jgiles/tools/riscv-wch-elf-gcc-12/bin)
#set(GCC_PATH /Users/jgiles/tools/wch-riscv-none-embed-gcc-8.2.0/bin)

# set compiler stub name
#set(GCC_STUB_NAME riscv64-unknown-elf)
set(GCC_STUB_NAME riscv-none-elf)
#set(GCC_STUB_NAME riscv-none-embed)
#set(GCC_STUB_NAME riscv-wch-elf)

# specify cross-compilers and tools
set(CMAKE_C_COMPILER ${GCC_PATH}/${GCC_STUB_NAME}-gcc)
set(CMAKE_CXX_COMPILER ${GCC_PATH}/${GCC_STUB_NAME}-g++)
set(CMAKE_ASM_COMPILER ${GCC_PATH}/${GCC_STUB_NAME}-gcc)
set(CMAKE_AR ${GCC_PATH}/${GCC_STUB_NAME}-ar)
set(CMAKE_OBJCOPY ${GCC_PATH}/${GCC_STUB_NAME}-objcopy)
set(CMAKE_OBJDUMP ${GCC_PATH}/${GCC_STUB_NAME}-objdump)
set(SIZE ${GCC_PATH}/${GCC_STUB_NAME}-size)
set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)

# project settings
project(CH32V003F4P6_CMake C CXX ASM)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_C_STANDARD 11)


add_compile_options(-march=rv32ec_zicsr_zifencei -mabi=ilp32e)
add_compile_options(-O0 -g)
add_compile_options(-msmall-data-limit=0 -msave-restore
-fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections -fno-common
-Wunused -Wuninitialized)

# Enable assembler files preprocessing
add_compile_options($<$<COMPILE_LANGUAGE:ASM>:-x$<SEMICOLON>assembler-with-cpp>)

include_directories(Inc Core Debug Peripheral/inc User)

file(GLOB_RECURSE SOURCES "Core/*.*" "Debug/*.*" "Peripheral/*.*" "Startup/*.*" "User/*.*")

set(LINKER_SCRIPT ${CMAKE_SOURCE_DIR}/Ld/Link.ld)

add_link_options(-Wl,-gc-sections,--print-memory-usage,-Map=${PROJECT_BINARY_DIR}/${PROJECT_NAME}.map)
add_link_options(-T ${LINKER_SCRIPT})
add_link_options(-nostartfiles)
add_link_options(-march=rv32ec_zicsr_zifencei -mabi=ilp32e)
add_link_options(-specs=nano.specs)
add_link_options(-specs=nosys.specs)

add_executable(${PROJECT_NAME}.elf ${SOURCES} ${LINKER_SCRIPT})

set(HEX_FILE ${PROJECT_BINARY_DIR}/${PROJECT_NAME}.hex)
set(BIN_FILE ${PROJECT_BINARY_DIR}/${PROJECT_NAME}.bin)
set(LST_FILE ${PROJECT_BINARY_DIR}/${PROJECT_NAME}.lst)

add_custom_command(TARGET ${PROJECT_NAME}.elf POST_BUILD
        COMMAND ${CMAKE_OBJCOPY} -Oihex $<TARGET_FILE:${PROJECT_NAME}.elf> ${HEX_FILE}
        COMMAND ${CMAKE_OBJCOPY} -Obinary $<TARGET_FILE:${PROJECT_NAME}.elf> ${BIN_FILE}
        COMMAND ${CMAKE_OBJDUMP} --all-headers --demangle --disassemble $<TARGET_FILE:${PROJECT_NAME}.elf> | expand -t8 > ${LST_FILE}
        COMMENT "Building ${HEX_FILE}
Building ${BIN_FILE}
Building ${LST_FILE}")
