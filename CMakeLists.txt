cmake_minimum_required(VERSION 3.15)
project(raylibhelloworld C)

set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)
if (MSVC)
	add_compile_options(/W4)
else()
	add_compile_options(-Wall -Wextra -Wno-unused-parameter)
endif()

# Crear ejecutable con la estructura modular
add_executable(raylibhelloworld
	src/main.c
	src/game.c
	src/render.c
	src/world.c
	src/player.c
	src/enemy.c
	src/hud.c
	src/assets.c
)

# Headers del proyecto
target_include_directories(raylibhelloworld PRIVATE ${CMAKE_SOURCE_DIR}/include)

# Enlazar raylib por ruta absoluta para evitar problemas de búsqueda (-lraylib)
if (WIN32)
	set(RAYLIB_LIB "${CMAKE_SOURCE_DIR}/lib/libraylib.a")
	if(NOT EXISTS "${RAYLIB_LIB}")
		message(WARNING "No se encontró libraylib.a en: ${RAYLIB_LIB}. Intentando usar raylib del sistema si existe.")
	endif()
	# Enlazar contra librerías del sistema de Windows necesarias por raylib
	target_link_libraries(raylibhelloworld PRIVATE
		${RAYLIB_LIB}
		opengl32
		gdi32
		winmm
		user32
		shell32
	)
		if (MINGW)
			target_link_libraries(raylibhelloworld PRIVATE m)
		endif()
	# Copiar raylib.dll si existe junto a la app (útil si el .a depende del .dll)
	set(RAYLIB_DLL "${CMAKE_SOURCE_DIR}/lib/raylib.dll")
	if (EXISTS ${RAYLIB_DLL})
		add_custom_command(TARGET raylibhelloworld POST_BUILD
			COMMAND ${CMAKE_COMMAND} -E copy_if_different
							"${RAYLIB_DLL}" "$<TARGET_FILE_DIR:raylibhelloworld>"
		)
	endif()

	# Copy runtime data folders (levels, assets) next to the exe for relative loads
	add_custom_command(TARGET raylibhelloworld POST_BUILD
		COMMAND ${CMAKE_COMMAND} -E make_directory "$<TARGET_FILE_DIR:raylibhelloworld>/levels"
		COMMAND ${CMAKE_COMMAND} -E copy_directory
						"${CMAKE_SOURCE_DIR}/levels" "$<TARGET_FILE_DIR:raylibhelloworld>/levels"
		COMMAND ${CMAKE_COMMAND} -E make_directory "$<TARGET_FILE_DIR:raylibhelloworld>/assets"
		COMMAND ${CMAKE_COMMAND} -E copy_directory
						"${CMAKE_SOURCE_DIR}/assets" "$<TARGET_FILE_DIR:raylibhelloworld>/assets"
	)
else()
	# Linux/macOS: intentar encontrar raylib instalado en el sistema
	find_library(RAYLIB_LIB raylib)
	if (NOT RAYLIB_LIB)
		message(FATAL_ERROR "No se encontró la librería raylib en el sistema. Instálala (ej: sudo apt install libraylib-dev) o coloca lib/libraylib.a")
	endif()
	target_link_libraries(raylibhelloworld PRIVATE ${RAYLIB_LIB} m)

	# Copy runtime data folders (levels, assets) next to the exe/app bundle
	add_custom_command(TARGET raylibhelloworld POST_BUILD
		COMMAND ${CMAKE_COMMAND} -E make_directory "$<TARGET_FILE_DIR:raylibhelloworld>/levels"
		COMMAND ${CMAKE_COMMAND} -E copy_directory
						"${CMAKE_SOURCE_DIR}/levels" "$<TARGET_FILE_DIR:raylibhelloworld>/levels"
		COMMAND ${CMAKE_COMMAND} -E make_directory "$<TARGET_FILE_DIR:raylibhelloworld>/assets"
		COMMAND ${CMAKE_COMMAND} -E copy_directory
						"${CMAKE_SOURCE_DIR}/assets" "$<TARGET_FILE_DIR:raylibhelloworld>/assets"
	)
endif()

# En Windows, definir ancho/alto por defecto si se quiere
target_compile_definitions(raylibhelloworld PRIVATE "RAYLIB_VERSION_HEADER=${CMAKE_SOURCE_DIR}/include/raylib.h")
