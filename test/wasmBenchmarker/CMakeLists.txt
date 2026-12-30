cmake_minimum_required(VERSION 4.2 )
project( wasmBenchmarker C)
set(CMAKE_EXECUTABLE_SUFFIX ".wasm")

file(GLOB C_SRCS ctests/*.c)
foreach( c_src ${C_SRCS} )
    get_filename_component( testname ${c_src} NAME_WE )
    add_executable( ${testname} ${c_src} )
    if( ${testname} MATCHES "^simd" )
        target_compile_options( ${testname} PUBLIC -msimd128 )
    endif()
endforeach()

add_compile_options(
    "-s"
    "WASM=1"
    "-s"
    "EXPORTED_FUNCTIONS=_runtime"
    "-s"
    "EXPORTED_RUNTIME_METHODS=ccall,cwrap"
)
