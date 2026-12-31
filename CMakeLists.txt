cmake_minimum_required(VERSION 3.16)

project(
  prt
  VERSION "1.0.0"
  HOMEPAGE_URL ""
  DESCRIPTION "simple project management system"
  LANGUAGES CXX
)

# for vscode intellisense
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# enforcing C++ standard
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_subdirectory(entry)
