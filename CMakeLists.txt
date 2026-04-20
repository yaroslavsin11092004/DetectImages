cmake_minimum_required(VERSION 4.0)
project(VisualImage LANGUAGES CXX)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_POSITION_INDEPENDENT_CODE ON)
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)


if(NOT CMAKE_CXX_COMPILER_ID MATCHES "Clang")
    message(WARNING "Not using Clang compiler!")
endif()
find_package(OpenCV REQUIRED  core imgproc highgui videoio)

add_executable(exe 
	./source/main.cc 
	./source/lab2.cc
	./source/lab3.cc
)
target_include_directories(exe PRIVATE
	${OpenCV_INCLUDE_DIRS}
	./include 
)
target_link_libraries(exe 
	${OpenCV_LIBS}
	 opencv_core
    opencv_imgcodecs
    opencv_highgui
    opencv_imgproc)
