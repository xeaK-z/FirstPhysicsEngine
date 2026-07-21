cmake_minimum_required(VERSION 3.10)
project(FirstPhysicsEngine)

set(CMAKE_CXX_STANDARD 17)
set(This V2)

find_package(glfw3 CONFIG REQUIRED)
find_package(glad CONFIG REQUIRED)
find_package(glm CONFIG REQUIRED)

include(FetchContent)
FetchContent_Declare(
  googletest
  # Specify the commit you depend on and update it regularly.
  URL https://github.com/google/googletest/archive/5376968f6948923e2411081fd9372e71a59d8e77.zip
)
# For Windows: Prevent overriding the parent project's compiler/linker settings
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

enable_testing()

# ------- APP --------------

#add_executable(FirstPhysicsEngine src/main.cpp
 # src/Vector2.hpp)


# ------- TESTING -----------------


add_executable(${This} src/main.cpp src/shader.cpp tests/Vector2.cpp src/Vector2.cpp
 
)

target_include_directories(${This} PRIVATE
    includes
)

target_link_libraries(${This} PRIVATE
  glfw
  glad::glad
  gtest_main
  glm::glm
)


add_test(
    NAME ${This}
    COMMAND ${This}
)