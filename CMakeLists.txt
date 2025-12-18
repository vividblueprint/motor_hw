cmake_minimum_required(VERSION 3.10)
project(motor_hw)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

find_package(catkin REQUIRED
        COMPONENTS
        roscpp
        # legged_hw
        tf
        )

catkin_package(
        INCLUDE_DIRS
        include
        app
        CATKIN_DEPENDS
        roscpp
        # legged_hw
)

###########
## Build ##
###########

include_directories(
        include
        ${catkin_INCLUDE_DIRS}
        ${Boost_INCLUDE_DIR}
        app
        app/thirdparty/soem/soem
        app/thirdparty/soem/osal
        app/thirdparty/soem/osal/linux
        app/thirdparty/soem/oshw/linux
        app/thirdparty/cpp-readline/src
)

## Declare cpp executables
add_executable(motor_read_hw 
        src/motor_read_write.cpp)

## Specify libraries to link executable targets against
target_link_libraries(motor_read_hw
        ${catkin_LIBRARIES}
        ) 

# add
add_subdirectory(app/thirdparty)

find_package(Boost REQUIRED)

# set(CMAKE_CXX_STANDARD 17)

set(SOURCES app/motor_control.c
            app/motor_control.h
            app/math_ops.c
            app/math_ops.h
            app/transmit.cpp
            app/transmit.h
            app/config.h
            app/queue.h 
            app/command.cpp 
            app/command.h)

add_library(motor ${SOURCES})
target_link_libraries(motor soem)

# add_executable(master_stack_test main.cpp)
target_link_libraries(motor_read_hw motor soem cpp-readline)


#########################
###   CLANG TOOLING   ###
#########################
find_package(cmake_clang_tools QUIET)
if (cmake_clang_tools_FOUND)
    message(STATUS "Run clang tooling for target " motor_read_hw)
    add_clang_tooling(
            TARGETS motor_read_hw
            SOURCE_DIRS ${CMAKE_CURRENT_SOURCE_DIR}/src ${CMAKE_CURRENT_SOURCE_DIR}/include/motor_legged_bridge_hw
            CT_HEADER_DIRS ${CMAKE_CURRENT_SOURCE_DIR}/include/motor_legged_bridge_hw
            CF_WERROR
    )
endif (cmake_clang_tools_FOUND)

#############
## Install ##
#############

# Mark executables and/or libraries for installation

install(TARGETS motor_read_hw
        ARCHIVE DESTINATION ${CATKIN_PACKAGE_LIB_DESTINATION}
        LIBRARY DESTINATION ${CATKIN_PACKAGE_LIB_DESTINATION}
        RUNTIME DESTINATION ${CATKIN_PACKAGE_BIN_DESTINATION}
        )
# Mark cpp header files for installation
install(DIRECTORY include/${PROJECT_NAME}/
        DESTINATION ${CATKIN_PACKAGE_INCLUDE_DESTINATION}
        FILES_MATCHING PATTERN "*.h"
        )

# Mark other files for installation
install(DIRECTORY config launch lib
        DESTINATION ${CATKIN_PACKAGE_SHARE_DESTINATION}
        )



