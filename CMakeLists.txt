cmake_minimum_required(VERSION 3.21)
project(fltk-css VERSION 0.3.3 LANGUAGES CXX)
if(APPLE)
    enable_language(OBJCXX)
endif()

option(BUILD_SHARED_LIBS "Build fltk-css as a shared library" ON)
option(FLTK_CSS_FETCH_FLTK "Download FLTK 1.4.5 when no installed FLTK is found" ON)
option(FLTK_CSS_BUILD_EXAMPLE "Build the theme gallery" ON)
option(FLTK_CSS_NATIVE_TESTS "Build local native widget tests (requires a display)" OFF)
include(CTest)

find_package(FLTK 1.4.5 CONFIG QUIET)
if(NOT FLTK_FOUND)
    if(NOT FLTK_CSS_FETCH_FLTK)
        message(FATAL_ERROR "FLTK 1.4.5 or newer is required. Set FLTK_DIR or enable FLTK_CSS_FETCH_FLTK.")
    endif()
    include(FetchContent)
    set(FLTK_BUILD_TEST OFF CACHE BOOL "" FORCE)
    set(FLTK_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
    set(FLTK_BUILD_FLUID OFF CACHE BOOL "" FORCE)
    set(FLTK_BUILD_FLTK_OPTIONS OFF CACHE BOOL "" FORCE)
    set(FLTK_BUILD_GL OFF CACHE BOOL "" FORCE)
    set(FLTK_BUILD_FORMS OFF CACHE BOOL "" FORCE)
    set(FLTK_BUILD_HTML_DOCS OFF CACHE BOOL "" FORCE)
    set(FLTK_BUILD_PDF_DOCS OFF CACHE BOOL "" FORCE)
    set(FLTK_BUILD_SHARED_LIBS ${BUILD_SHARED_LIBS} CACHE BOOL "" FORCE)
    FetchContent_Declare(fltk
        GIT_REPOSITORY https://github.com/fltk/fltk.git
        GIT_TAG release-1.4.5 GIT_SHALLOW TRUE)
    FetchContent_MakeAvailable(fltk)
endif()

foreach(theme light dark classic office)
    string(TOUPPER "${theme}" upper)
    set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/themes/${theme}.css")
    file(READ "${CMAKE_CURRENT_SOURCE_DIR}/themes/${theme}.css" FLTK_CSS_THEME_${upper})
endforeach()
configure_file(fltk_css_themes.h.in generated/fltk_css_themes.h @ONLY)

add_library(fltk-css fltk_css_themes.cpp fltk_css.cpp fltk_css_widgets.cpp fltk_css_scheme.cpp fltk_css.h fltk_css_widgets.h fltk_tristate_check_button.h fltk-css_global.h)
add_library(fltk-css::fltk-css ALIAS fltk-css)
target_compile_features(fltk-css PUBLIC cxx_std_17)
target_compile_definitions(fltk-css PRIVATE FLTK_CSS_LIBRARY)
if(NOT BUILD_SHARED_LIBS)
    target_compile_definitions(fltk-css PUBLIC FLTK_CSS_STATIC)
endif()
target_include_directories(fltk-css PRIVATE "${CMAKE_CURRENT_BINARY_DIR}/generated")
target_include_directories(fltk-css PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>
    $<INSTALL_INTERFACE:include>)
if(BUILD_SHARED_LIBS)
    if(NOT TARGET fltk::fltk-shared)
        message(FATAL_ERROR "Shared fltk-css needs shared FLTK. Build FLTK with FLTK_BUILD_SHARED_LIBS=ON, or set BUILD_SHARED_LIBS=OFF.")
    endif()
    target_link_libraries(fltk-css PUBLIC fltk::fltk-shared)
else()
    target_link_libraries(fltk-css PUBLIC fltk::fltk)
endif()
if(MSVC)
    target_compile_options(fltk-css PRIVATE /W4 /utf-8)
else()
    target_compile_options(fltk-css PRIVATE -Wall -Wextra -Wpedantic)
endif()

if(FLTK_CSS_BUILD_EXAMPLE)
    add_executable(fltk-css-gallery WIN32 MACOSX_BUNDLE examples/gallery.cpp)
    target_link_libraries(fltk-css-gallery PRIVATE fltk-css)
    if(MSVC)
        # FLTK's shared library cannot provide the static library's WinMain shim.
        target_link_options(fltk-css-gallery PRIVATE /ENTRY:mainCRTStartup)
    endif()
    add_custom_target(fltk-css-themes
        COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_CURRENT_SOURCE_DIR}/examples/themes" "$<TARGET_FILE_DIR:fltk-css-gallery>/themes")
    add_dependencies(fltk-css-gallery fltk-css-themes)
    if(WIN32 AND BUILD_SHARED_LIBS)
        add_custom_command(TARGET fltk-css-gallery POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
            $<TARGET_RUNTIME_DLLS:fltk-css-gallery> $<TARGET_FILE_DIR:fltk-css-gallery>
            COMMAND_EXPAND_LISTS)
    endif()
endif()

if(BUILD_TESTING)
    add_executable(fltk-css-tests tests/styles.cpp)
    target_link_libraries(fltk-css-tests PRIVATE fltk-css)
    add_test(NAME css-contracts COMMAND fltk-css-tests
        "${CMAKE_CURRENT_SOURCE_DIR}/examples/themes/dark.css"
        "${CMAKE_CURRENT_SOURCE_DIR}/examples/themes/light.css")
    if(FLTK_CSS_NATIVE_TESTS)
        add_executable(fltk-css-tristate-tests tests/tristate.cpp)
        target_link_libraries(fltk-css-tristate-tests PRIVATE fltk-css)
        add_test(NAME css-tristate-contracts COMMAND fltk-css-tristate-tests)
        set_tests_properties(css-tristate-contracts PROPERTIES TIMEOUT 30)
        add_executable(fltk-css-native-tests tests/native_styles.cpp)
        target_link_libraries(fltk-css-native-tests PRIVATE fltk-css)
        add_test(NAME css-native-contracts COMMAND fltk-css-native-tests)
        set_tests_properties(css-native-contracts PROPERTIES TIMEOUT 30)
        if(WIN32 AND BUILD_SHARED_LIBS)
            add_custom_command(TARGET fltk-css-tristate-tests POST_BUILD
                COMMAND ${CMAKE_COMMAND} -E copy_if_different
                $<TARGET_RUNTIME_DLLS:fltk-css-tristate-tests> $<TARGET_FILE_DIR:fltk-css-tristate-tests>
                COMMAND_EXPAND_LISTS)
            add_custom_command(TARGET fltk-css-native-tests POST_BUILD
                COMMAND ${CMAKE_COMMAND} -E copy_if_different
                $<TARGET_RUNTIME_DLLS:fltk-css-native-tests> $<TARGET_FILE_DIR:fltk-css-native-tests>
                COMMAND_EXPAND_LISTS)
        endif()
    endif()
    if(WIN32 AND BUILD_SHARED_LIBS)
        add_custom_command(TARGET fltk-css-tests POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
            $<TARGET_RUNTIME_DLLS:fltk-css-tests> $<TARGET_FILE_DIR:fltk-css-tests>
            COMMAND_EXPAND_LISTS)
    endif()
endif()

include(GNUInstallDirs)
include(CMakePackageConfigHelpers)
install(TARGETS fltk-css EXPORT fltk-css-targets
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR})
install(FILES fltk_css.h fltk_css_widgets.h fltk_tristate_check_button.h fltk-css_global.h DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})
install(EXPORT fltk-css-targets NAMESPACE fltk-css:: DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/fltk-css)
configure_package_config_file(cmake/fltk-css-config.cmake.in
    "${CMAKE_CURRENT_BINARY_DIR}/fltk-css-config.cmake"
    INSTALL_DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/fltk-css)
write_basic_package_version_file("${CMAKE_CURRENT_BINARY_DIR}/fltk-css-config-version.cmake"
    COMPATIBILITY SameMajorVersion)
install(FILES "${CMAKE_CURRENT_BINARY_DIR}/fltk-css-config.cmake"
    "${CMAKE_CURRENT_BINARY_DIR}/fltk-css-config-version.cmake"
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/fltk-css)
install(FILES LICENSE DESTINATION ${CMAKE_INSTALL_DATADIR}/licenses/fltk-css)

install(DIRECTORY themes/ DESTINATION ${CMAKE_INSTALL_DATADIR}/fltk-css/themes FILES_MATCHING PATTERN "*.css")
