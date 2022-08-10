cmake_minimum_required(VERSION 3.7.2)
#cmake_minimum_required(VERSION 3.20)
project(Project)

set(CMAKE_CXX_STANDARD 14)
#set(GRAPHLIB_DIR ${CMAKE_SOURCE_DIR}/lib/GraphLib)

#add_subdirectory(GraphLibUse)
add_subdirectory(unit-tests)
add_subdirectory(lib/googletest)
#add_subdirectory(${GRAPHLIB_DIR})

#file(GLOB GLSOURCES ${GRAPHLIB_DIR}/*.h ${GRAPHLIB_DIR}/*.cpp)
#file(GLOB HEADER_FILES include/*.h)
#file(GLOB SOURCE_FILES include/*.cpp)


add_executable(project ${HEADER_FILES} ${GLSOURCES} ${SOURCE_FILES} main.cpp include/Network.cpp include/Network.h include/UI.cpp include/UI.h include/Reader.h include/Reader.cpp include/Layer.h include/Layer.cpp)

target_compile_options(project PUBLIC -fopenmp -ffast-math -O2)
target_link_options(project PUBLIC -fopenmp)
target_include_directories(project PUBLIC ${GRAPHLIB_DIR})
target_include_directories(project PUBLIC include)