# ParseConfigHeader.cmake
 
function(parse_config_header HEADER_FILE)
    # Ensure the header file exists
    if(NOT EXISTS "${HEADER_FILE}")
        message(FATAL_ERROR "Header file not found: ${HEADER_FILE}")
    endif()
 
    # Read the contents of the header file
    file(READ "${HEADER_FILE}" HEADER_CONTENT)
 
    # Parse the macros and values
    string(REGEX MATCHALL "#define[ \t]+([A-Za-z0-9_]+)[ \t]+\"?([^\"\n]*)\"?" MACRO_MATCHES "${HEADER_CONTENT}")
 
    # Iterate over the matches and define CMake variables
    foreach(MATCH ${MACRO_MATCHES})
        string(REGEX REPLACE "#define[ \t]+([A-Za-z0-9_]+)[ \t]+\"?([^\"\n]*)\"?" "\\1" MACRO_NAME "${MATCH}")
        string(REGEX REPLACE "#define[ \t]+([A-Za-z0-9_]+)[ \t]+\"?([^\"\n]*)\"?" "\\2" MACRO_VALUE "${MATCH}")
 
        # Set the macro as a variable in the calling scope
        set(${MACRO_NAME} "${MACRO_VALUE}" PARENT_SCOPE)
    endforeach()
endfunction()