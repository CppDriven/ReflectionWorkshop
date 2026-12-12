cmake_minimum_required(VERSION 4.5 FATAL_ERROR)

project(ReflectionWokShop LANGUAGES CXX)

set (CMAKE_CXX_STANDARD 26)
set (CMAKE_CXX_EXTENSIONS OFF)
set (CMAKE_CXX_STANDARD_REQUIRED ON)

if(CMAKE_CXX_COMPILER_ID MATCHES Clang)
set (MY_CXX_FLAGS
    "-Wall \
    -Wextra \
    -Wnon-virtual-dtor \
    -Wsuggest-override \
    -pedantic \
    -pedantic-errors"
    )
else()
set (MY_CXX_FLAGS
    "-Wall \
    -Wextra \
    -Werror \
    -Wnon-virtual-dtor \
    -Wsuggest-override \
    -pedantic \
    -pedantic-errors \
    -freflection"
    )
endif()


set (CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} ${MY_CXX_FLAGS}")

#unfortunately this is needed on windows, seems a lot of things are still stuck in the separate experimental library (this was created at the gcc 16.2 time frame)
if(MINGW AND CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
    link_libraries(stdc++exp)
endif()

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_subdirectory(ConstExprLoop)
add_subdirectory(DefineStaticArray)
add_subdirectory(SillyBasics)
add_subdirectory(PrintEnumerators)
add_subdirectory(EnumToString)
add_subdirectory(ContainsPadding)
add_subdirectory(UniversalFormatter)
add_subdirectory(ProgramOptions)
add_subdirectory(ProgramOptions2)
add_subdirectory(HinnantTable)
add_subdirectory(Annotations)
add_subdirectory(NamespaceMembers)
add_subdirectory(IsCompleteType)
add_subdirectory(Generation1)
add_subdirectory(Generation2)
#SOA-AOS to add
