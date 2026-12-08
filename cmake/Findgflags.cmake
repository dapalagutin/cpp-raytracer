include(FetchContent)

FetchContent_Declare(
    gflags
    GIT_REPOSITORY https://github.com/gflags/gflags.git
    GIT_TAG v2.3.0
    GIT_SHALLOW TRUE
)

FetchContent_MakeAvailable(gflags)
