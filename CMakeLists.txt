# CMakeList.txt : Top-level CMake project file, do global configuration
# and include sub-projects here.
#
cmake_minimum_required (VERSION 3.10)

# Enable Hot Reload for MSVC compilers if supported.
if (POLICY CMP0141)
  cmake_policy(SET CMP0141 NEW)
  set(CMAKE_MSVC_DEBUG_INFORMATION_FORMAT "$<IF:$<AND:$<C_COMPILER_ID:MSVC>,$<CXX_COMPILER_ID:MSVC>>,$<$<CONFIG:Debug,RelWithDebInfo>:EditAndContinue>,$<$<CONFIG:Debug,RelWithDebInfo>:ProgramDatabase>>")
endif()

project ("PhysicsPlaybox")

# Include sub-projects.
add_subdirectory ("PhysicsPlaybox")

add_subdirectory("thirdparty/GLFW")
add_subdirectory("thirdparty/GLAD")
add_subdirectory("thirdparty/GLM")
add_subdirectory("thirdparty/ASSMIP")
add_subdirectory("thirdparty/IMGUI")
add_subdirectory("thirdparty/STB_IMAGE")
add_subdirectory("thirdparty/REACTPHYSICS3D")
add_subdirectory("thirdparty/NLOHMANN")
add_subdirectory("thirdparty/NFDE")
