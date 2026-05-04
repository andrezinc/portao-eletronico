cmake_minimum_required(VERSION 3.18)

project(gate VERSION 1.0.0 DESCRIPTION "NOP C++ Framework Alarm Example")

# Faz o CMake gerar o arquivo que o clangd/YCM usa
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

include(FetchContent)

FetchContent_Declare(libnop
    GIT_REPOSITORY  https://nop.dainf.ct.utfpr.edu.br/nop-implementations/frameworks/nop-framework-cpp-4/nop-framework-cpp-4-kernel.git 
	GIT_TAG master
)

FetchContent_MakeAvailable(libnop)

add_executable(gate
    src/main.cpp
    include/alarm.h
)

target_compile_features(gate PRIVATE cxx_std_20)

# Includes do SEU projeto
target_include_directories(gate PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

# Linka o framework
target_link_libraries(gate PRIVATE
    libnop
)

# Se o YCM/clangd ainda não enxergar os headers do libnop,
# adicione o libnop como include de sistema:
if(EXISTS "${libnop_SOURCE_DIR}/include")
		    target_include_directories(gate SYSTEM PRIVATE
			        "${libnop_SOURCE_DIR}/include"
			    )
		endif()
