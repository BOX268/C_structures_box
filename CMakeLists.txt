cmake_minimum_required(VERSION 3.10.0)
project(CSB VERSION 0.1.0 LANGUAGES C)

option(CB_INTS_NORMAL "use the default defined types" ON)
option(DEBUG "enable compiler debug flags and a DEBUG preprocessor definition" OFF)

message("\n## C structures box library\n")

set(CMAKE_MESSAGE_LOG_LEVEL "DEBUG")
set(CSB_COMPILER_FLAGS "-Wall -Wextra -Wno-unused-parameter -u _printf_float")
if (DEBUG)
	message("\n###############################\n### debugging configuration ###\n###############################\n")
	# not to be mistaken with CSB_COMPILER_FLAGS
	set(CSB_COMPILER_FLAGS_VARIABLE "-g")
else()
	message("\n###############################\n### release   configuration ###\n###############################\n")
	# not to be mistaken with CSB_COMPILER_FLAGS
	set(CSB_COMPILER_FLAGS_VARIABLE "")
endif()
set(CMAKE_C_FLAGS  "${CMAKE_C_FLAGS} ${CSB_COMPILER_FLAGS_VARIABLE} ${CSB_COMPILER_FLAGS}")
message("compiler flags : ${CMAKE_C_FLAGS}")

if (CB_INTS_NORMAL)
	message("library using normal int types")
	# just uses the default in the c code
	#add_definitions(-Dcb_int=int)
	#add_definitions(-Dcb_uint=unsigned int)
endif()

# Enable compile command to ease indexing with e.g. clangd
set(CMAKE_EXPORT_COMPILE_COMMANDS TRUE)

set(CMAKE_PROJECT_NAME csb)
add_library(${CMAKE_PROJECT_NAME} STATIC)

set(CSB_INCLUDE_DIRECTORIES 
	${CMAKE_CURRENT_LIST_DIR}/inc/
	${CMAKE_CURRENT_LIST_DIR}/inc/gen/
	)

set(CSB_INCLUDE_DIRECTORIES ${CSB_INCLUDE_DIRECTORIES} PARENT_SCOPE)

target_include_directories(${CMAKE_PROJECT_NAME} PRIVATE
	${CSB_INCLUDE_DIRECTORIES}
)


target_sources(${CMAKE_PROJECT_NAME} PRIVATE

	${CMAKE_CURRENT_LIST_DIR}/src/csb_array.c
	${CMAKE_CURRENT_LIST_DIR}/src/csb_array_view_base.c
	${CMAKE_CURRENT_LIST_DIR}/src/csb_array_view.c
	${CMAKE_CURRENT_LIST_DIR}/src/csb_array_view_2D.c
	${CMAKE_CURRENT_LIST_DIR}/src/csb_array_view_3D.c
	${CMAKE_CURRENT_LIST_DIR}/src/csb_array_view_types.c
	${CMAKE_CURRENT_LIST_DIR}/src/csb_union_tree.c
	${CMAKE_CURRENT_LIST_DIR}/src/csb_statemachine.c
)

add_subdirectory("${CMAKE_CURRENT_LIST_DIR}/test/")

