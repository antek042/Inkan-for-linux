cmake_minimum_required(VERSION 3.13)
project(InkanForLinux)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Włącz testowanie
enable_testing()

# Pobierz Google Test
include(FetchContent)
FetchContent_Declare(
  googletest
  GIT_REPOSITORY https://github.com/google/googletest.git
  GIT_TAG v1.14.0
)
# Dla Windows: zapobiega nadpisywaniu flag kompilatora rodzica
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

set(SOURCE_FILES
src/main.cpp
src/device.cpp
)

add_executable(InkanForLinux ${SOURCE_FILES})

include_directories(inc)

# Dodaj testy
add_subdirectory(tests)