cmake_minimum_required(VERSION 3.13)
project(UnrealEngineSkyAtmosphere)
file(GLOB SOURCES_BASE  DX11Base/*.cpp)
file(GLOB SOURCES_APP   Application/*.cpp)
file(GLOB SOURCES_IMGUI imgui/*.cpp)
list(APPEND SOURCES_IMGUI imgui/examples/imgui_impl_dx11.cpp imgui/examples/imgui_impl_win32.cpp)
set(COMMON_LIBS kernel32 user32 gdi32 winspool comdlg32 advapi32 shell32 ole32 oleaut32 uuid odbc32 odbccp32 d3d11 d3dcompiler)
# either:
include(FetchContent)
FetchContent_Declare(DirectXMath
  GIT_REPOSITORY https://github.com/microsoft/DirectXMath.git
  GIT_TAG dec2020 # versions from 2020 compile with GCC or Clang, DirectXMath_SOURCE_DIR is set since the dec2020 tag
  EXCLUDE_FROM_ALL
)
FetchContent_MakeAvailable(DirectXMath)
# or: set(DirectXMath_SOURCE_DIR ${CMAKE_CURRENT_BINARY_DIR}/_deps/directxmath-src)
set(DIRECTXMATH_INCLUDE ${DirectXMath_SOURCE_DIR}/Inc)

add_library(DX11Base ${SOURCES_BASE})
target_compile_definitions(DX11Base PRIVATE UNICODE)
target_include_directories(DX11Base PRIVATE ${DIRECTXMATH_INCLUDE})
target_link_libraries(DX11Base PRIVATE ${COMMON_LIBS})

add_executable(${PROJECT_NAME} ${SOURCES_APP} ${SOURCES_IMGUI})
target_compile_definitions(${PROJECT_NAME} PRIVATE UNICODE IMGUI_IMPL_WIN32_DISABLE_GAMEPAD)
target_include_directories(${PROJECT_NAME} PRIVATE . imgui imgui/examples ${DIRECTXMATH_INCLUDE})
target_link_libraries(${PROJECT_NAME} PRIVATE DX11Base ${COMMON_LIBS})
if(MSVC)
  target_link_options(${PROJECT_NAME} PRIVATE /ENTRY:WinMainCRTStartup)
else()
  target_link_options(${PROJECT_NAME} PRIVATE -mwindows)
endif()

install(DIRECTORY Resources DESTINATION .)
install(TARGETS ${PROJECT_NAME} DESTINATION .)
