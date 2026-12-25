cmake_minimum_required(VERSION 3.10.0)
project(lab5_smartptr VERSION 0.1.0 LANGUAGES C CXX)

include(FetchContent)
FetchContent_Declare(googletest
  GIT_REPOSITORY https://github.com/google/googletest.git
  GIT_TAG v1.14.0
)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

add_executable(lab5_smartptr main.cpp
    Unique_ptr.hpp
    Shared_prt.hpp)


enable_testing()

add_executable(tests tests.cpp)
target_link_libraries(tests PRIVATE gtest_main)
target_compile_features(tests PRIVATE cxx_std_20)

# target_compile_options(tests PRIVATE -fsanitize=address)
# target_link_options(tests PRIVATE -fsanitize=address)

include(GoogleTest)
gtest_discover_tests(tests)


set(CPACK_PACKAGE_NAME "lab5_smartptr")
set(CPACK_PACKAGE_VERSION "0.1.0")
set(CPACK_PACKAGE_VENDOR "slavik")
set(CPACK_DEBIAN_PACKAGE_MAINTAINER "vvk160@tpu.ru")
set(CPACK_GENERATOR "DEB")

if(DEFINED ENV{GITHUB_RUN_NUMBER})
    set(CPACK_PACKAGE_VERSION "0.1.0.$ENV{GITHUB_RUN_NUMBER}")
endif()

install(TARGETS tests RUNTIME DESTINATION bin)

include(CPack)