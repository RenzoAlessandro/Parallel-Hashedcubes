project(hashedcubes-threads)
cmake_minimum_required(VERSION 3.0)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
find_package(Threads)

# include_directories($(CMAKE_CURRENT_SOURCE_DIR)/source/test)
include_directories($(CMAKE_CURRENT_SOURCE_DIR)/include)

find_package(Boost 1.84.0 REQUIRED COMPONENTS program_options)
include_directories(${Boost_INCLUDE_DIR})
link_directories(${Boost_LIBRARY_DIR})

add_executable(${PROJECT_NAME} source/main.cpp)
#target_link_libraries(${PROJECT_NAME} Threads::Threads)

# link Boost libraries to target
# target_link_libraries(neighborhood_preservation ${Boost_LIBRARIES})
if(WIN32)
  target_link_libraries(${PROJECT_NAME} LINK_PUBLIC ${CMAKE_DL_LIBS} ${Boost_LIBRARIES} ${CMAKE_THREAD_LIBS_INIT})
elseif(APPLE)
  target_link_libraries(${PROJECT_NAME} LINK_PUBLIC ${Boost_LIBRARIES} ${CMAKE_THREAD_LIBS_INIT} Threads::Threads)
elseif(UNIX)
  target_link_libraries(${PROJECT_NAME} LINK_PUBLIC -static-libgcc -static-libstdc++ ${Boost_LIBRARIES} ${CMAKE_THREAD_LIBS_INIT})
endif()

find_package(Threads REQUIRED)
