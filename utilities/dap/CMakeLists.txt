#SRSDK Utilities - dap - CMakeLists.txt

if(CONFIG_DAP_ENABLED)
	target_sources(${TARGET} PRIVATE
	${CMAKE_CURRENT_LIST_DIR}/dap.c
	)

	target_include_directories(${TARGET} PUBLIC
	${CMAKE_CURRENT_LIST_DIR}
	)
endif()
