cmake_minimum_required(VERSION 3.16)
project(Cdroid VERSION 0.1.0 LANGUAGES C CXX)

option(CDROID_BUILD_TESTS "Build Cdroid tests" ON)
option(CDROID_BUILD_SDL "Build the optional SDL2 backend and demo" OFF)

add_library(cdroid src/view.cpp src/c_api.cpp src/canvas.cpp src/linear_layout.cpp src/font.cpp src/text_view.cpp src/material_widgets.cpp src/scroll_view.cpp)
add_library(Cdroid::cdroid ALIAS cdroid)
target_compile_features(cdroid PUBLIC cxx_std_17)
target_include_directories(cdroid PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/third_party)
target_include_directories(cdroid PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>)
set_target_properties(cdroid PROPERTIES CXX_EXTENSIONS OFF POSITION_INDEPENDENT_CODE ON)

if(ANDROID)
    set(NATIVE_APP_GLUE_DIR "${CMAKE_ANDROID_NDK}/sources/android/native_app_glue")
    add_library(android_native_app_glue STATIC ${NATIVE_APP_GLUE_DIR}/android_native_app_glue.c)
    target_include_directories(android_native_app_glue PUBLIC ${NATIVE_APP_GLUE_DIR})
    add_library(cdroid_android SHARED android/native_main.cpp)
    target_link_libraries(cdroid_android PRIVATE Cdroid::cdroid android_native_app_glue android log)
    target_compile_features(cdroid_android PRIVATE cxx_std_17)
endif()

if(CDROID_BUILD_SDL)
    find_package(SDL2 REQUIRED)
    add_library(cdroid_sdl src/sdl_canvas.cpp)
    add_library(Cdroid::sdl ALIAS cdroid_sdl)
    target_compile_features(cdroid_sdl PUBLIC cxx_std_17)
    target_include_directories(cdroid_sdl PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
    target_link_libraries(cdroid_sdl PUBLIC Cdroid::cdroid)
    if(TARGET SDL2::SDL2)
        target_link_libraries(cdroid_sdl PUBLIC SDL2::SDL2)
    else()
        target_include_directories(cdroid_sdl PRIVATE ${SDL2_INCLUDE_DIRS})
        target_link_libraries(cdroid_sdl PUBLIC ${SDL2_LIBRARIES})
    endif()
    add_executable(cdroid_sdl_demo examples/sdl_demo.cpp)
    target_link_libraries(cdroid_sdl_demo PRIVATE Cdroid::sdl)
endif()

if(CDROID_BUILD_TESTS)
    enable_testing()
    add_executable(cdroid_view_test tests/view_test.cpp)
    target_link_libraries(cdroid_view_test PRIVATE Cdroid::cdroid)
    add_test(NAME cdroid_view_test COMMAND cdroid_view_test)
endif()

include(GNUInstallDirs)
install(TARGETS cdroid EXPORT CdroidTargets
    ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})
install(DIRECTORY include/ DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})
install(EXPORT CdroidTargets NAMESPACE Cdroid:: DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/Cdroid)
