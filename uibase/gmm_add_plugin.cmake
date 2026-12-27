# gmm_add_plugin(<name> <sources>...): a plugin module built against uibase.
function(gmm_add_plugin NAME)
    set(_stamp "${CMAKE_CURRENT_BINARY_DIR}/${NAME}_gmm_stamp.cpp")
    file(CONFIGURE OUTPUT "${_stamp}" CONTENT
"#include <QtGlobal>
#include <uibase/gmm/version.h>
extern \"C\" Q_DECL_EXPORT unsigned gmm_uibase_api() { return GMM_UIBASE_API; }
")
    add_library(${NAME} MODULE ${ARGN} "${_stamp}")
    set_target_properties(${NAME} PROPERTIES PREFIX "" AUTOMOC ON)
    target_link_libraries(${NAME} PRIVATE uibase)
endfunction()
