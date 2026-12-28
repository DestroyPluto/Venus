cmake_minimum_required (VERSION 3.25)

# Tell cmake we want it to automate generating an export stub for the dll
SET(CMAKE_WINDOWS_EXPORT_ALL_SYMBOLS ON)

# Enable Hot Reload for MSVC compilers if supported.
if (POLICY CMP0141)
  cmake_policy(SET CMP0141 NEW)
  set(CMAKE_MSVC_DEBUG_INFORMATION_FORMAT "$<IF:$<AND:$<C_COMPILER_ID:MSVC>,$<CXX_COMPILER_ID:MSVC>>,$<$<CONFIG:Debug,RelWithDebInfo>:EditAndContinue>,$<$<CONFIG:Debug,RelWithDebInfo>:ProgramDatabase>>")
endif()

project(Engine)

add_library(Engine SHARED 
"source/Engine.cpp" 
"source/Keyboard.cpp"
"source/Entity.cpp"
 "include/Player.h" "source/Player.cpp" "include/EngineStructs.h"   "include/UIEntity.h" "source/UIEntity.cpp" "include/GUID.h" "source/GUID.cpp")

target_include_directories(Engine PUBLIC
	${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_libraries(Engine PUBLIC 
	Math
)