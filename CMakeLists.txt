cmake_minimum_required(VERSION 3.15)

set(PROJECT_NAME BareTUI-16-C)
project(${PROJECT_NAME} C)

include("${CMAKE_CURRENT_LIST_DIR}/sources.cmake")

add_library(${PROJECT_NAME} OBJECT ${BARETUI_C_SOURCES})

target_include_directories(${PROJECT_NAME} PUBLIC "${BARETUI_INCLUDE_DIR}")

set_target_properties(${PROJECT_NAME} PROPERTIES
        C_STANDARD 99
        C_STANDARD_REQUIRED ON
        C_EXTENSIONS OFF
)

function(define_filename_macro target)
    get_target_property(sources ${target} SOURCES)
    if (sources)
        foreach(src IN LISTS sources)
            get_filename_component(basename ${src} NAME)
            set_property(SOURCE ${src} APPEND PROPERTY COMPILE_DEFINITIONS "__FILENAME__=\"${basename}\"")
        endforeach()
    endif()
endfunction()

define_filename_macro(${PROJECT_NAME})

if (PROJECT_IS_TOP_LEVEL)
    add_subdirectory(Simulator)
endif ()

