
include(FetchContent)
set(FETCHCONTENT_QUIET OFF)

FetchContent_Declare(
        spdlog
        GIT_REPOSITORY https://github.com/gabime/spdlog.git
        GIT_TAG v1.17.0
        GIT_SHALLOW TRUE
)

set(SPDLOG_HEADER_ONLY ON CACHE BOOL "" FORCE)
set(SPDLOG_BUILD_SHARED OFF CACHE BOOL "" FORCE)
set(SPDLOG_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(SPDLOG_BUILD_EXAMPLE OFF CACHE BOOL "" FORCE)
set(SPDLOG_BUILD_BENCH OFF CACHE BOOL "" FORCE)

set(SPDLOG_USE_STD_FORMAT ON CACHE BOOL "" FORCE)

FetchContent_MakeAvailable(spdlog)


FetchContent_Declare(
        ctrlc
        GIT_REPOSITORY https://github.com/phi-amateur-radio-community/ctrlc.git
        GIT_TAG v1.0.3
        GIT_SHALLOW TRUE
)

FetchContent_MakeAvailable(ctrlc)


FetchContent_Declare(
        tomlplusplus
        GIT_REPOSITORY https://github.com/marzer/tomlplusplus.git
        GIT_TAG v3.4.0
        GIT_SHALLOW TRUE
)

FetchContent_MakeAvailable(tomlplusplus)
