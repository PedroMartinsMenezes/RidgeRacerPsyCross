cmake_minimum_required(VERSION 3.20)
if(POLICY CMP0135)
	cmake_policy(SET CMP0135 NEW)
endif()
project(RidgeRacerPsyCross C CXX ASM_MASM)

# O codigo do jogo usa ponteiros e enderecos de 32 bits.
if(NOT MSVC OR NOT CMAKE_SIZEOF_VOID_P EQUAL 4)
	message(FATAL_ERROR "Compile com MSVC x86 (build.bat).")
endif()

include(FetchContent)
FetchContent_Declare(sdl2
	URL https://github.com/libsdl-org/SDL/releases/download/release-2.32.10/SDL2-devel-2.32.10-VC.zip
	URL_HASH SHA256=af347939395a58b365846aaea27391e69f9ec9d4dd650d6ac40802159b418a6e)
FetchContent_Declare(openal
	URL https://github.com/kcat/openal-soft/releases/download/1.25.2/openal-soft-1.25.2-bin.zip
	URL_HASH SHA256=67a0c4b800bd860c93c04f38caf8cbe4875f9c84700ac430efc451f70e265434)
FetchContent_MakeAvailable(sdl2 openal)

# --- PsyCross: copia do submodulo com o patch, na pasta de build ------------
set(PSYX_SRC ${CMAKE_SOURCE_DIR}/deps/PsyCross)
set(PSYX_PATCH ${CMAKE_SOURCE_DIR}/patches/psycross.patch)
set(PSYX ${CMAKE_BINARY_DIR}/PsyCross)
if(NOT EXISTS ${PSYX_SRC}/src/PsyX_main.cpp)
	message(FATAL_ERROR "PsyCross ausente. Execute: git submodule update --init")
endif()
set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS ${PSYX_PATCH})
find_package(Git REQUIRED)
execute_process(COMMAND ${GIT_EXECUTABLE} -C ${PSYX_SRC} rev-parse HEAD OUTPUT_VARIABLE PSYX_REV OUTPUT_STRIP_TRAILING_WHITESPACE)
file(SHA256 ${PSYX_PATCH} PSYX_HASH)
set(PSYX_STAMP "${PSYX_REV} ${PSYX_HASH}")
set(PSYX_OLD "")
if(EXISTS ${PSYX}.stamp)
	file(READ ${PSYX}.stamp PSYX_OLD)
endif()
if(NOT PSYX_OLD STREQUAL PSYX_STAMP)
	file(REMOVE_RECURSE ${PSYX})
	file(COPY ${PSYX_SRC}/src ${PSYX_SRC}/include DESTINATION ${PSYX})
	# --directory: a pasta de build pode estar dentro deste repositorio
	execute_process(COMMAND ${GIT_EXECUTABLE} init -q WORKING_DIRECTORY ${PSYX})
	execute_process(COMMAND ${GIT_EXECUTABLE} apply --ignore-whitespace ${PSYX_PATCH}
		WORKING_DIRECTORY ${PSYX} RESULT_VARIABLE PSYX_FAIL)
	if(PSYX_FAIL)
		message(FATAL_ERROR "O patch do PsyCross nao se aplica.")
	endif()
	file(WRITE ${PSYX}.stamp "${PSYX_STAMP}")
endif()

file(GLOB_RECURSE PSYX_C   ${PSYX}/src/*.c ${PSYX}/src/*.C)
file(GLOB_RECURSE PSYX_CPP ${PSYX}/src/*.cpp)
list(REMOVE_DUPLICATES PSYX_C)
set_source_files_properties(${PSYX_C} PROPERTIES LANGUAGE C)
add_library(psycross STATIC ${PSYX_C} ${PSYX_CPP})
set_target_properties(psycross PROPERTIES CXX_STANDARD 17)
target_include_directories(psycross
	PUBLIC ${PSYX}/include ${PSYX}/include/psx ${sdl2_SOURCE_DIR}/include
	PRIVATE ${openal_SOURCE_DIR}/include)
target_compile_definitions(psycross PUBLIC USE_EXTENDED_PRIM_POINTERS=0 _CRT_SECURE_NO_WARNINGS)
target_compile_options(psycross PRIVATE /w)
target_link_libraries(psycross PUBLIC ${sdl2_SOURCE_DIR}/lib/x86/SDL2.lib ${openal_SOURCE_DIR}/libs/Win32/OpenAL32.lib
	opengl32 dbghelp winmm user32)

# --- O jogo ------------------------------------------------------------------
# decomp/ fica identico ao original; os ajustes que o MSVC pede saem em copias.
file(GLOB GAME_C CONFIGURE_DEPENDS ${CMAKE_SOURCE_DIR}/decomp/*.c)
function(adapt name from to)
	set(src ${CMAKE_SOURCE_DIR}/decomp/${name}.c)
	set(out ${CMAKE_BINARY_DIR}/adapted/${name}.c)
	file(READ ${src} text)
	string(REPLACE "${from}" "${to}" new "${text}")
	if(new STREQUAL text)
		message(FATAL_ERROR "adapt: '${from}' nao esta em ${src}")
	endif()
	file(CONFIGURE OUTPUT ${out} CONTENT "${new}" @ONLY)
	list(REMOVE_ITEM GAME_C ${src})
	list(APPEND GAME_C ${out})
	set(GAME_C ${GAME_C} PARENT_SCOPE)
	set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS ${src})
endfunction()
# array de tamanho zero no meio da struct (extensao do GCC)
adapt(galaxian_update "u8 p1[0xCBC - 0xCBC];" "")
# nomes de musica longos passam do buffer: no PS1 caiam em pilha sem uso
adapt(hud_draw_bgm_title "char  line[32];" "char  line[64];")
# o texto ocupa o buffer inteiro e o terminador do sprintf cai no endereco de retorno
adapt(replay_save_pc "char buf[0x69798];" "char buf[0x69798 + 8];")
# retornam 16 / 8 bits, mas ha quem leia 32: no MIPS o registrador vem estendido
adapt(car_cars_collide "s16 car_cars_collide(" "s32 car_cars_collide(")
adapt(cd_music_status "u8 cd_music_status(" "s32 cd_music_status(")
adapt(sfx_set_volume "s16 sfx_set_volume(" "s32 sfx_set_volume(")
adapt(sfx_start "s16 sfx_start(" "s32 sfx_start(")

option(RR_COMPARE "Compara com o RidgeRacerRecomp (tools/comparacao)" OFF)
if(RR_COMPARE)
	adapt(game_main "input_update();" "rr_input_update();")
endif()

add_library(game OBJECT ${GAME_C})
target_include_directories(game PRIVATE ${CMAKE_SOURCE_DIR}/decomp)
target_compile_options(game PRIVATE /w /GS- /FI${CMAKE_SOURCE_DIR}/src/psx_prefix.h)

add_executable(rr src/main.c src/memory.c src/mips.c src/spu.c src/disc.c src/system.c src/video.c src/selftest.c
	src/gen/data_symbols.asm $<TARGET_OBJECTS:game>)
target_include_directories(rr PRIVATE src)
if(RR_COMPARE)
	target_sources(rr PRIVATE tools/comparacao/replay.c)
endif()
target_compile_options(rr PRIVATE $<$<COMPILE_LANGUAGE:C>:/wd4100>)
target_link_libraries(rr PRIVATE psycross legacy_stdio_definitions)
# endereco fixo: os simbolos D_XXXXXXXX sao absolutos; LARGEADDRESSAWARE: a RAM em 0x80000000
target_link_options(rr PRIVATE /FIXED /DYNAMICBASE:NO /LARGEADDRESSAWARE /SAFESEH:NO /MAP /ENTRY:mainCRTStartup /SUBSYSTEM:WINDOWS)

add_custom_command(TARGET rr POST_BUILD
	COMMAND ${CMAKE_COMMAND} -E copy_if_different ${sdl2_SOURCE_DIR}/lib/x86/SDL2.dll $<TARGET_FILE_DIR:rr>
	COMMAND ${CMAKE_COMMAND} -E copy_if_different ${openal_SOURCE_DIR}/bin/Win32/soft_oal.dll $<TARGET_FILE_DIR:rr>/OpenAL32.dll)
