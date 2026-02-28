cmake_minimum_required(VERSION 3.14)
project(LezSpelbookPlugin LANGUAGES CXX)

if(DEFINED ENV{LOGOS_MODULE_BUILDER_ROOT})
    include($ENV{LOGOS_MODULE_BUILDER_ROOT}/cmake/LogosModule.cmake)
else()
    message(FATAL_ERROR "LogosModule.cmake not found. Set LOGOS_MODULE_BUILDER_ROOT.")
endif()

logos_module(
    NAME lez_spelbook_module
    SOURCES
        src/lez_spelbook_module_interface.h
        src/lez_spelbook_module_plugin.h
        src/lez_spelbook_module_plugin.cpp
        src/spelbook_list_model.h
        src/spelbook_list_model.cpp
        qml/qml.qrc
)

# Link the vendored lez-registry-ffi library
add_library(lez_registry_ffi SHARED IMPORTED)
set_target_properties(lez_registry_ffi PROPERTIES
    IMPORTED_LOCATION "${CMAKE_CURRENT_SOURCE_DIR}/lib/liblez_registry_ffi.so"
    IMPORTED_NO_SONAME TRUE
)
target_link_libraries(lez_spelbook_module_module_plugin PRIVATE lez_registry_ffi)
