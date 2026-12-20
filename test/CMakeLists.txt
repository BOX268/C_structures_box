# this file builds all unit tests executables

cmake_minimum_required(VERSION 3.10.0)


set(EXEC_PREFIX test_)

# Enable compile command to ease indexing with e.g. clangd
set(CMAKE_EXPORT_COMPILE_COMMANDS TRUE)



# array tests
set(SUBPROJECT_NAME "${EXEC_PREFIX}array")
message(DEBUG ${SUBPROJECT_NAME})

add_executable(${SUBPROJECT_NAME})

target_link_libraries(${SUBPROJECT_NAME}
	PRIVATE ${CMAKE_PROJECT_NAME}
)

target_include_directories(${SUBPROJECT_NAME} PRIVATE

	${CMAKE_CURRENT_LIST_DIR}/../inc/
	${CMAKE_CURRENT_LIST_DIR}/../inc/gen/
)


target_sources(${SUBPROJECT_NAME} PRIVATE

	${CMAKE_CURRENT_LIST_DIR}/../test/src/test_array.c
)

# array 2D tests
set(SUBPROJECT_NAME "${EXEC_PREFIX}array_2D")
message(DEBUG ${SUBPROJECT_NAME})

add_executable(${SUBPROJECT_NAME})

target_link_libraries(${SUBPROJECT_NAME}
	PRIVATE ${CMAKE_PROJECT_NAME}
)

target_include_directories(${SUBPROJECT_NAME} PRIVATE

	${CMAKE_CURRENT_LIST_DIR}/../inc/
	${CMAKE_CURRENT_LIST_DIR}/../inc/gen/
)


target_sources(${SUBPROJECT_NAME} PRIVATE

	${CMAKE_CURRENT_LIST_DIR}/../test/src/test_array_2D.c
)


# union tree tests
set(SUBPROJECT_NAME "${EXEC_PREFIX}union_tree")
message(DEBUG ${SUBPROJECT_NAME})

add_executable(${SUBPROJECT_NAME})

target_link_libraries(${SUBPROJECT_NAME}
	PRIVATE ${CMAKE_PROJECT_NAME}
)

target_include_directories(${SUBPROJECT_NAME} PRIVATE

	${CMAKE_CURRENT_LIST_DIR}/../inc/
	${CMAKE_CURRENT_LIST_DIR}/../inc/gen/
)


target_sources(${SUBPROJECT_NAME} PRIVATE

	${CMAKE_CURRENT_LIST_DIR}/../test/src/test_union_tree.c
)

# statemachine tests
set(SUBPROJECT_NAME "${EXEC_PREFIX}statemachine")
message(DEBUG ${SUBPROJECT_NAME})

add_executable(${SUBPROJECT_NAME})

target_link_libraries(${SUBPROJECT_NAME}
	PRIVATE ${CMAKE_PROJECT_NAME}
)

target_include_directories(${SUBPROJECT_NAME} PRIVATE

	${CMAKE_CURRENT_LIST_DIR}/../inc/
	${CMAKE_CURRENT_LIST_DIR}/../inc/gen/
)


target_sources(${SUBPROJECT_NAME} PRIVATE

	${CMAKE_CURRENT_LIST_DIR}/../test/src/test_statemachine.c
)

# normal speed test
set(SUBPROJECT_NAME "${EXEC_PREFIX}normal_speed")
message(DEBUG ${SUBPROJECT_NAME})

add_executable(${SUBPROJECT_NAME})

target_link_libraries(${SUBPROJECT_NAME}
	PRIVATE ${CMAKE_PROJECT_NAME}
)

target_include_directories(${SUBPROJECT_NAME} PRIVATE

	${CMAKE_CURRENT_LIST_DIR}/../inc/
	${CMAKE_CURRENT_LIST_DIR}/../inc/gen/
)


target_sources(${SUBPROJECT_NAME} PRIVATE

	${CMAKE_CURRENT_LIST_DIR}/../test/src/test_speed_normal_array.c
)

# csb array view speed test
set(SUBPROJECT_NAME "${EXEC_PREFIX}csb_array_view_speed")
message(DEBUG ${SUBPROJECT_NAME})

add_executable(${SUBPROJECT_NAME})

target_link_libraries(${SUBPROJECT_NAME}
	PRIVATE ${CMAKE_PROJECT_NAME}
)

target_include_directories(${SUBPROJECT_NAME} PRIVATE

	${CMAKE_CURRENT_LIST_DIR}/../inc/
	${CMAKE_CURRENT_LIST_DIR}/../inc/gen/
)


target_sources(${SUBPROJECT_NAME} PRIVATE

	${CMAKE_CURRENT_LIST_DIR}/../test/src/test_speed_csb_array.c
)
