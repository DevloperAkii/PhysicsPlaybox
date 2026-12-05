# CMakeList.txt : CMake project for PhysicsPlaybox, include source and define
# project specific logic here.
#

file(GLOB_RECURSE MY_SOURCES CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/source/*.cpp")
file(GLOB_RECURSE MY_HEADERS CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/source/*.h")

set(IMGUIZMO_SRC "${CMAKE_CURRENT_SOURCE_DIR}/../thirdparty/IMGUIZMO/src/ImGuizmo.cpp")

# Add source to this project's executable.
add_executable (PhysicsPlaybox "${MY_SOURCES}" "${MY_HEADERS}" "${IMGUIZMO_SRC}")

target_compile_definitions(PhysicsPlaybox PRIVATE GLFW_INCLUDE_NONE)
target_compile_definitions(PhysicsPlaybox PRIVATE RESOURCE_PATH="${CMAKE_CURRENT_SOURCE_DIR}/resources/")

target_include_directories(PhysicsPlaybox PRIVATE 
    "${CMAKE_CURRENT_SOURCE_DIR}/source"
    "${CMAKE_CURRENT_SOURCE_DIR}/../thirdparty/IMGUIZMO/src"
)

target_link_libraries(PhysicsPlaybox PRIVATE
    glfw
    glad 
    assimp 
    glm 
    imgui
    stbi
    reactphysics3d
    nlohmann
    nfd
)

if (CMAKE_VERSION VERSION_GREATER 3.12)
  set_property(TARGET PhysicsPlaybox PROPERTY CXX_STANDARD 23)
endif()

# TODO: Add tests and install targets if needed.
