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

add_executable(App 
        src/main.cpp 
        src/shader.cpp  
        src/Vector2.cpp 
        src/ForceAccumulator.cpp
        includes/ForceGenerator.hpp
        src/ForceGenerator.cpp
        src/GravityForce.cpp
        includes/LinearForce.hpp
        src/LinearForce.cpp
        includes/LinearAccumulator.hpp
        includes/TorqueAccumulator.hpp
        src/LinearAccumulator.cpp
        src/TorqueAccumulator.cpp
        src/WorldObjectRenderer.cpp
        includes/RigidBody.hpp
        includes/WorldObject.hpp
        includes/WorldObjectRenderer.hpp
        src/WorldObject.cpp
        includes/RenderType.hpp
        includes/World.hpp
        src/World.cpp
        includes/PhysicsEngine.hpp
        src/PhysicsEngine.cpp
        includes/CollisionDetector.hpp
        src/CollisionDetector.cpp
        includes/Contact.hpp
        src/Contact.cpp
        src/CollisionResolver.cpp
        includes/CollisionResolver.hpp
)

target_include_directories(App PRIVATE
    includes
)

target_link_libraries(App PRIVATE
  glfw
  glad::glad
  glm::glm
)

# ------- TESTING -----------------

add_executable(Tests
    tests/Vector2.cpp
    tests/ForceAccumulator.cpp
    src/GravityForce.cpp
    src/Vector2.cpp
    src/LinearForce.cpp
    src/ForceAccumulator.cpp
    src/LinearAccumulator.cpp
    src/TorqueAccumulator.cpp
    tests/GravityForceTests.cpp
    tests/LinearForceTests.cpp
    tests/LinearAccumulator.cpp
)

target_include_directories(Tests PRIVATE
    includes
)

target_link_libraries(Tests PRIVATE
  gtest_main
  glm::glm
)

include(GoogleTest)

gtest_discover_tests(Tests)

add_test( 
  NAME Tests 
  COMMAND Tests

)