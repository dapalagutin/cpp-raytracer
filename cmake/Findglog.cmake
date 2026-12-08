find_library(glog_LIBRARIES
    NAMES glog
    PATHS /usr/lib /usr/local/lib /opt/homebrew/lib
)

find_path(glog_INCLUDE_DIR
    NAMES glog/logging.h
    PATHS /usr/include /usr/local/include /opt/homebrew/include
)

if(glog_LIBRARIES AND glog_INCLUDE_DIR)
    message(STATUS "Found glog: ${glog_LIBRARIES}; ${glog_INCLUDE_DIR}")
    set(glog_FOUND TRUE)
    if(NOT TARGET glog::glog)
        add_library(glog::glog SHARED IMPORTED)
        set_target_properties(glog::glog PROPERTIES
            IMPORTED_LOCATION ${glog_LIBRARIES}
            INTERFACE_INCLUDE_DIRECTORIES ${glog_INCLUDE_DIR}
        )
    endif()
    return()
endif()

message(STATUS "Building glog from source")
find_package(gflags REQUIRED)

include(FetchContent)

FetchContent_Declare(
    glog
    GIT_REPOSITORY https://github.com/google/glog.git
    GIT_TAG v0.6.0
    GIT_SHALLOW TRUE
)

FetchContent_MakeAvailable(glog)
set(glog_FOUND TRUE)
