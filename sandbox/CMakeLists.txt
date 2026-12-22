cmake_minimum_required(VERSION 3.15.0)
project(sandbox LANGUAGES C)

add_executable(sandbox
    main.c
)

target_link_libraries(sandbox PRIVATE
    maxwell
)

add_custom_command(TARGET sandbox POST_BUILD
	COMMAND ${CMAKE_COMMAND} -E copy_directory
		"${CMAKE_CURRENT_SOURCE_DIR}/assets"
		"$<TARGET_FILE_DIR:sandbox>/assets")


