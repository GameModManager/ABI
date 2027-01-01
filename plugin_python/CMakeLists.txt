# MO2's Python plugin support (modorganizer-plugin_python, GPL-3.0-or-later),
# ported to Linux. Produces <plugins>/plugin_python.so, a proxy plugin, and the
# mobase module in <plugins>/python/. Needs find_package(Python3), pybind11 and
# the uibase target from the including project; set GMM_PLUGIN_PYTHON_OUTPUT.
find_package(Qt6 REQUIRED COMPONENTS Widgets Network QuickWidgets)

execute_process(
    COMMAND ${Python3_EXECUTABLE} -c "import PyQt6.QtCore, PyQt6.sip"
    RESULT_VARIABLE _gmm_no_pyqt OUTPUT_QUIET ERROR_QUIET)
find_program(GMM_SIP_MODULE sip-module)
if(_gmm_no_pyqt OR NOT GMM_SIP_MODULE)
    message(WARNING "MO2 Python plugins are not built: they need PyQt6 for "
        "${Python3_EXECUTABLE} and sip-module")
    return()
endif()

set(_sip "${CMAKE_CURRENT_BINARY_DIR}/sip.h")
add_custom_command(OUTPUT ${_sip}
    COMMAND ${GMM_SIP_MODULE} --sip-h PyQt6.sip --target-dir ${CMAKE_CURRENT_BINARY_DIR})

file(GLOB _qt_sources CONFIGURE_DEPENDS pybind11-qt/*.cpp)
add_library(gmm_pybind11_qt STATIC ${_qt_sources} ${_sip})
set_target_properties(gmm_pybind11_qt PROPERTIES POSITION_INDEPENDENT_CODE ON AUTOMOC OFF)
target_include_directories(gmm_pybind11_qt PUBLIC pybind11-qt/include
    PRIVATE ${CMAKE_CURRENT_BINARY_DIR})
target_compile_definitions(gmm_pybind11_qt PUBLIC QT_NO_KEYWORDS)
target_link_libraries(gmm_pybind11_qt PUBLIC pybind11::module Qt6::Widgets)

file(GLOB _mobase_sources CONFIGURE_DEPENDS
    mobase/*.cpp mobase/*.h mobase/wrappers/*.cpp mobase/wrappers/*.h
    pybind11-utils/*.cpp)
pybind11_add_module(mobase MODULE NO_EXTRAS ${_mobase_sources})
set_target_properties(mobase PROPERTIES AUTOMOC ON
    CXX_VISIBILITY_PRESET hidden
    LIBRARY_OUTPUT_DIRECTORY ${GMM_PLUGIN_PYTHON_OUTPUT}/python)
target_compile_features(mobase PRIVATE cxx_std_23)
target_include_directories(mobase PRIVATE mobase pybind11-utils/include)
target_link_libraries(mobase PRIVATE gmm_pybind11_qt uibase
    Qt6::Widgets Qt6::Network Qt6::QuickWidgets)

gmm_add_plugin(plugin_python
    proxy/proxypython.cpp proxy/proxypython.h
    runner/pythonrunner.cpp runner/pythonutils.cpp)
set_target_properties(plugin_python PROPERTIES
    LIBRARY_OUTPUT_DIRECTORY ${GMM_PLUGIN_PYTHON_OUTPUT})
target_compile_features(plugin_python PRIVATE cxx_std_23)
target_include_directories(plugin_python PRIVATE pybind11-utils/include)
target_link_libraries(plugin_python PRIVATE gmm_pybind11_qt pybind11::embed
    ${CMAKE_DL_LIBS})
add_dependencies(plugin_python mobase)

file(GLOB _shims CONFIGURE_DEPENDS shims/*.py)
foreach(_shim IN LISTS _shims)
    get_filename_component(_name ${_shim} NAME)
    configure_file(${_shim} ${GMM_PLUGIN_PYTHON_OUTPUT}/python/${_name} COPYONLY)
endforeach()
