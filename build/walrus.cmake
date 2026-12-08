SET (WALRUS_INCDIRS
    ${WALRUS_INCDIRS}
    ${WALRUS_ROOT}/src/
    ${WALRUS_SLJIT_ROOT}/sljit_src/
    ${WALRUS_GCUTIL_ROOT}/include/
)

# Select configuration flags at build time for single- and multi-config generators.
IF (CMAKE_CXX_COMPILER_ID STREQUAL "MSVC" OR WALRUS_COMPILER_CLANG_CL)
    STRING (REPLACE "/O2" "/O1" WALRUS_CXXFLAGS_MINSIZEREL "${WALRUS_CXXFLAGS_RELEASE}")
ELSE()
    STRING (REPLACE "-O2" "-Os" WALRUS_CXXFLAGS_MINSIZEREL "${WALRUS_CXXFLAGS_RELEASE}")
ENDIF()
SET (WALRUS_CONFIG_CXXFLAGS)
# One flag per expression keeps lists intact on CMake 2.8.12 as well.
FOREACH (_walrus_flag ${WALRUS_CXXFLAGS_DEBUG})
    LIST (APPEND WALRUS_CONFIG_CXXFLAGS "$<$<CONFIG:Debug>:${_walrus_flag}>")
ENDFOREACH()
FOREACH (_walrus_flag ${WALRUS_CXXFLAGS_MINSIZEREL})
    LIST (APPEND WALRUS_CONFIG_CXXFLAGS "$<$<CONFIG:MinSizeRel>:${_walrus_flag}>")
ENDFOREACH()
FOREACH (_walrus_flag ${WALRUS_CXXFLAGS_RELEASE})
    LIST (APPEND WALRUS_CONFIG_CXXFLAGS "$<$<AND:$<NOT:$<CONFIG:Debug>>,$<NOT:$<CONFIG:MinSizeRel>>>:${_walrus_flag}>")
ENDFOREACH()
IF (WALRUS_BUILD_SHARED_LIBS)
    SET (WALRUS_CXXFLAGS ${WALRUS_CXXFLAGS} ${WALRUS_CXXFLAGS_SHAREDLIB})
    SET (WALRUS_LDFLAGS ${WALRUS_LDFLAGS} ${WALRUS_LDFLAGS_SHAREDLIB})
ELSE()
    SET (WALRUS_CXXFLAGS ${WALRUS_CXXFLAGS} ${WALRUS_CXXFLAGS_STATICLIB})
ENDIF()

IF (WALRUS_ASAN)
    SET (WALRUS_CXXFLAGS ${WALRUS_CXXFLAGS} -fsanitize=address)
    SET (WALRUS_LDFLAGS ${WALRUS_LDFLAGS} -lasan)
ENDIF()
IF (WALRUS_GOOGLE_PERF)
    SET (WALRUS_CXXFLAGS ${WALRUS_CXXFLAGS} -DWALRUS_GOOGLE_PERF)
    SET (WALRUS_LDFLAGS ${WALRUS_LDFLAGS} -lprofiler -lunwind -llzma)
ENDIF()
IF (WALRUS_COVERAGE)
    SET (WALRUS_CXXFLAGS ${WALRUS_CXXFLAGS} -O0 -fprofile-arcs -ftest-coverage)
    SET (WALRUS_LDFLAGS ${WALRUS_LDFLAGS} --coverage)
    SET (WALRUS_LIBRARIES ${WALRUS_LIBRARIES} gcov)
ENDIF()
IF (WALRUS_JITPERF)
    SET (WALRUS_CXXFLAGS ${WALRUS_CXXFLAGS} -DWALRUS_JITPERF)
ENDIF()

# Test instrumentation is compiled out of ordinary product builds.
IF (WALRUS_BUILD_API_TESTS)
    LIST (APPEND WALRUS_DEFINITIONS WALRUS_API_TESTS)
ENDIF()

# SOURCE FILES
FILE (GLOB_RECURSE WALRUS_SRC ${WALRUS_ROOT}/src/*.cpp)
LIST (REMOVE_ITEM WALRUS_SRC ${WALRUS_ROOT}/src/shell/Shell.cpp)
LIST (REMOVE_ITEM WALRUS_SRC ${WALRUS_ROOT}/src/api/wasm.cpp)

SET (WALRUS_SRC_LIST
    ${WALRUS_SRC}
)

# Dependencies must be linkable into shared Walrus libraries too.
SET (WALRUS_THIRDPARTY_CFLAGS ${WALRUS_THIRDPARTY_CFLAGS} ${WALRUS_CXXFLAGS_SHAREDLIB})

# wasi-threads runs Wasm on several threads that share one GC heap.
IF (WALRUS_GC AND WALRUS_WASI)
    SET (WALRUS_GC_THREADS ON)
ENDIF()

FUNCTION (WALRUS_ADD_GCUTIL)
    SET (GCUTIL_CFLAGS ${WALRUS_THIRDPARTY_CFLAGS})
    IF (WALRUS_SMALL_CONFIG)
        SET (GCUTIL_CFLAGS ${GCUTIL_CFLAGS} -DSMALL_CONFIG -DMAX_HEAP_SECTS=512)
    ENDIF()

    # MSVC has no __atomic builtins, so the GC takes its atomic operations from libatomic_ops instead.
    SET (GCUTIL_USE_LIBATOMIC_OPS OFF)
    IF (WALRUS_GC_THREADS)
        SET (GCUTIL_CFLAGS ${GCUTIL_CFLAGS} -DGC_THREADS=1)
        IF (CMAKE_C_COMPILER_ID STREQUAL "MSVC")
            SET (GCUTIL_USE_LIBATOMIC_OPS ON)
        ELSE()
            SET (GCUTIL_CFLAGS ${GCUTIL_CFLAGS} -DGC_BUILTIN_ATOMIC=1)
        ENDIF()
    ENDIF()

    SET (GCUTIL_BUILD_SHARED_LIBS ${WALRUS_BUILD_GC_SHARED_LIBS})
    SET (COMPILER_CLANG_CL ${WALRUS_COMPILER_CLANG_CL})
    ADD_SUBDIRECTORY (${WALRUS_ROOT}/third_party/GCutil ${CMAKE_CURRENT_BINARY_DIR}/third_party/GCutil)

    IF (GCUTIL_USE_LIBATOMIC_OPS)
        # Only the headers are needed on MSVC.
        INCLUDE (FetchContent)
        FETCHCONTENT_POPULATE (libatomic_ops
            QUIET
            GIT_REPOSITORY https://github.com/ivmai/libatomic_ops.git
            GIT_TAG v7.10.0
            SOURCE_DIR ${CMAKE_CURRENT_BINARY_DIR}/_deps/libatomic_ops-src
            BINARY_DIR ${CMAKE_CURRENT_BINARY_DIR}/_deps/libatomic_ops-build
            SUBBUILD_DIR ${CMAKE_CURRENT_BINARY_DIR}/_deps/libatomic_ops-subbuild
        )
        TARGET_INCLUDE_DIRECTORIES (gc-lib PRIVATE ${libatomic_ops_SOURCE_DIR}/src)
    ENDIF()
ENDFUNCTION()
IF (WALRUS_GC)
    # avoid adding it twice when escargot already provides it
    IF (NOT TARGET gc-lib)
        WALRUS_ADD_GCUTIL()
    ENDIF()
    LIST (APPEND WALRUS_LIBRARIES gc-lib)
    LIST (APPEND WALRUS_DEFINITIONS -DENABLE_GC)
    IF (WALRUS_GC_THREADS)
        # GC_NO_THREAD_DECLS keeps gc.h from including the whole windows.h into every file on Windows.
        LIST (APPEND WALRUS_DEFINITIONS -DGC_THREADS=1 -DGC_NO_THREAD_REDIRECTS=1 -DGC_NO_THREAD_DECLS=1)
    ENDIF()
ENDIF()

# wabt
FUNCTION (WALRUS_ADD_WABT)
    SET (WABT_ARCH ${WALRUS_ARCH})
    SET (WABT_CXX_FLAGS ${WALRUS_THIRDPARTY_CFLAGS} ${WALRUS_CONFIG_CXXFLAGS})
    SET (WABT_DEFINITIONS ${WALRUS_DEFINITIONS})
    SET (WABT_WITH_EXCEPTIONS ON)
    ADD_SUBDIRECTORY (${WALRUS_ROOT}/third_party/wabt ${CMAKE_CURRENT_BINARY_DIR}/third_party/wabt)
ENDFUNCTION()
WALRUS_ADD_WABT()
SET (WALRUS_LIBRARIES ${WALRUS_LIBRARIES} wabt)

IF (WALRUS_WASI)
    # uvwasi and nntrainer
    IF (WALRUS_ARCH STREQUAL "x86")
        SET (UVWASI_BUILD_X86 ON)
    ENDIF()
    ADD_SUBDIRECTORY (${WALRUS_ROOT}/third_party/uvwasi ${CMAKE_CURRENT_BINARY_DIR}/third_party/uvwasi)
    LIST (APPEND WALRUS_INCDIRS ${WALRUS_THIRD_PARTY_ROOT}/uvwasi/uvwasi/src)
    SET (WALRUS_DEFINITIONS ${WALRUS_DEFINITIONS} -DENABLE_WASI)
    SET (WALRUS_LIBRARIES ${WALRUS_LIBRARIES} uvwasi_a)
    IF (WALRUS_WASI_NN AND WASI_NN_BACKEND STREQUAL "nntrainer")
        SET (WALRUS_DEFINITIONS ${WALRUS_DEFINITIONS} -DENABLE_WASI_NN)
        INCLUDE(FetchContent)
        FETCHCONTENT_DECLARE(
                nntrainer
                GIT_REPOSITORY https://github.com/nntrainer/nntrainer.git
                GIT_TAG 5ad6032a7dd36c97c1450370d052c3f46b680d98
        )
        FETCHCONTENT_MAKEAVAILABLE(nntrainer)

        LIST (APPEND WALRUS_INCDIRS ${nntrainer_SOURCE_DIR}/api/ ${nntrainer_SOURCE_DIR}/api/ccapi/include/)
        SET (WALRUS_DEFINITIONS ${WALRUS_DEFINITIONS} -DWASINN_NNTRAINER=1)
    ENDIF()
ENDIF()

# BUILD
IF (WALRUS_BUILD_SHARED_LIBS)
    ADD_LIBRARY (${WALRUS_TARGET} SHARED ${WALRUS_SRC_LIST} ${WALRUS_ROOT}/src/api/wasm.cpp)
ELSE()
    ADD_LIBRARY (${WALRUS_TARGET} STATIC ${WALRUS_SRC_LIST} ${WALRUS_ROOT}/src/api/wasm.cpp)
ENDIF()
TARGET_LINK_LIBRARIES (${WALRUS_TARGET} PRIVATE ${WALRUS_LIBRARIES} ${WALRUS_LDFLAGS} ${WALRUS_EXTERNAL_LDFLAGS})
IF (WALRUS_BUILD_SHARED_LIBS AND WALRUS_HOST STREQUAL "android")
    TARGET_LINK_LIBRARIES (${WALRUS_TARGET} PRIVATE -shared)
ENDIF()
SET_TARGET_PROPERTIES (${WALRUS_TARGET} PROPERTIES POSITION_INDEPENDENT_CODE ON)
TARGET_INCLUDE_DIRECTORIES (${WALRUS_TARGET} PRIVATE ${WALRUS_INCDIRS} PUBLIC ${WALRUS_ROOT}/src/api/)
TARGET_COMPILE_DEFINITIONS (${WALRUS_TARGET} PRIVATE ${WALRUS_DEFINITIONS})
TARGET_COMPILE_OPTIONS (${WALRUS_TARGET} PRIVATE ${WALRUS_CONFIG_CXXFLAGS} ${WALRUS_CXXFLAGS} ${WALRUS_EXTERNAL_CXXFLAGS})

IF (WALRUS_ENABLE_SHELL)
    # The shell uses internal C++ APIs, which the wasm-c-api shared library
    # deliberately hides. Reuse the core sources for a shared-library build.
    IF (WALRUS_BUILD_SHARED_LIBS)
        ADD_EXECUTABLE (walrus_shell ${WALRUS_SRC_LIST} ${WALRUS_ROOT}/src/shell/Shell.cpp)
        TARGET_LINK_LIBRARIES (walrus_shell PRIVATE ${WALRUS_LIBRARIES} ${WALRUS_LDFLAGS} ${WALRUS_EXTERNAL_LDFLAGS})
    ELSE()
        ADD_EXECUTABLE (walrus_shell ${WALRUS_ROOT}/src/shell/Shell.cpp)
        TARGET_LINK_LIBRARIES (walrus_shell PRIVATE ${WALRUS_TARGET})
    ENDIF()
    SET_TARGET_PROPERTIES (walrus_shell PROPERTIES OUTPUT_NAME walrus)
    # Avoid colliding with walrus.lib (the DLL import library) on Windows.
    IF (WIN32)
        SET_TARGET_PROPERTIES (walrus_shell PROPERTIES ARCHIVE_OUTPUT_NAME walrus_shell)
    ENDIF()
    TARGET_LINK_LIBRARIES (walrus_shell PRIVATE ${WALRUS_LIBRARIES})
    IF (WALRUS_SHELL_LDFLAGS)
        # Slash-prefixed MSVC options are treated as paths by TARGET_LINK_LIBRARIES.
        SET_PROPERTY (TARGET walrus_shell APPEND_STRING PROPERTY LINK_FLAGS " ${WALRUS_SHELL_LDFLAGS}")
    ENDIF()
    TARGET_INCLUDE_DIRECTORIES (walrus_shell PRIVATE ${WALRUS_INCDIRS} ${WALRUS_ROOT}/third_party/wabt/include ${CMAKE_CURRENT_BINARY_DIR}/third_party/wabt/include)
    TARGET_COMPILE_DEFINITIONS (walrus_shell PRIVATE ${WALRUS_DEFINITIONS})
    TARGET_COMPILE_OPTIONS (walrus_shell PRIVATE ${WALRUS_CONFIG_CXXFLAGS} ${WALRUS_CXXFLAGS} ${WALRUS_CXXFLAGS_SHELL} ${WALRUS_EXTERNAL_CXXFLAGS} ${WALRUS_PROFILER_FLAGS})
    IF (WALRUS_WASI_NN AND WASI_NN_BACKEND STREQUAL "nntrainer")
        TARGET_LINK_LIBRARIES (walrus_shell PRIVATE ${WALRUS_THIRD_PARTY_ROOT}/nntrainer/libnntrainer.so ${WALRUS_THIRD_PARTY_ROOT}/nntrainer/libccapi-nntrainer.so)
    ENDIF()
ENDIF()

IF (WALRUS_BUILD_API_TESTS)
    ENABLE_TESTING()
    ADD_LIBRARY (walrus-api-test-wat STATIC ${WALRUS_ROOT}/test/api/wat.cpp)
    SET_TARGET_PROPERTIES (walrus-api-test-wat PROPERTIES CXX_STANDARD 11 CXX_STANDARD_REQUIRED ON)
    TARGET_INCLUDE_DIRECTORIES (walrus-api-test-wat PRIVATE ${WALRUS_ROOT}/src/api ${WALRUS_ROOT}/third_party/wabt/include ${CMAKE_CURRENT_BINARY_DIR}/third_party/wabt/include)
    TARGET_COMPILE_DEFINITIONS (walrus-api-test-wat PRIVATE WALRUS_API_WAT_DIR="${WALRUS_ROOT}/test/api/wat")
    TARGET_LINK_LIBRARIES (walrus-api-test-wat PRIVATE wabt)
    ADD_EXECUTABLE (wasm-c-api-jit-regressions ${WALRUS_ROOT}/test/api/jit_regressions.c)
    TARGET_LINK_LIBRARIES (wasm-c-api-jit-regressions walrus-api-test-wat ${WALRUS_TARGET})
    ADD_TEST (NAME wasm-c-api-jit-regressions COMMAND wasm-c-api-jit-regressions)
    ADD_EXECUTABLE (wasm-c-api-parser-regressions ${WALRUS_ROOT}/test/api/parser_regressions.c)
    TARGET_LINK_LIBRARIES (wasm-c-api-parser-regressions walrus-api-test-wat ${WALRUS_TARGET})
    ADD_TEST (NAME wasm-c-api-parser-regressions COMMAND wasm-c-api-parser-regressions)
    ADD_EXECUTABLE (wasm-c-api-store-collection ${WALRUS_ROOT}/test/api/store_collection.c)
    TARGET_LINK_LIBRARIES (wasm-c-api-store-collection ${WALRUS_TARGET})
    IF (WALRUS_GC)
        TARGET_COMPILE_DEFINITIONS (wasm-c-api-store-collection PRIVATE WALRUS_GC_TESTS)
        ADD_EXECUTABLE (wasm-c-api-gc-references ${WALRUS_ROOT}/test/api/gc_references.c)
        TARGET_LINK_LIBRARIES (wasm-c-api-gc-references walrus-api-test-wat ${WALRUS_TARGET})
        ADD_TEST (NAME wasm-c-api-gc-references COMMAND wasm-c-api-gc-references)
        ADD_EXECUTABLE (wasm-c-api-ref-type-regressions ${WALRUS_ROOT}/test/api/ref_type_regressions.c)
        TARGET_LINK_LIBRARIES (wasm-c-api-ref-type-regressions walrus-api-test-wat ${WALRUS_TARGET})
        ADD_TEST (NAME wasm-c-api-globaltype-simplification COMMAND wasm-c-api-ref-type-regressions globaltype-simplification)
        ADD_TEST (NAME wasm-c-api-defined-funcref-roundtrip COMMAND wasm-c-api-ref-type-regressions defined-funcref-roundtrip)
        ADD_TEST (NAME wasm-c-api-reflected-host-signature COMMAND wasm-c-api-ref-type-regressions reflected-host-signature)
        ADD_TEST (NAME wasm-c-api-missing-type-info COMMAND wasm-c-api-ref-type-regressions missing-type-info)
    ENDIF()
    ADD_TEST (NAME wasm-c-api-store-collection COMMAND wasm-c-api-store-collection)
    ADD_EXECUTABLE (wasm-c-api-store-lifetime ${WALRUS_ROOT}/test/api/store_lifetime.c)
    TARGET_LINK_LIBRARIES (wasm-c-api-store-lifetime ${WALRUS_TARGET})
    ADD_TEST (NAME wasm-c-api-store-lifetime COMMAND wasm-c-api-store-lifetime)
    ADD_EXECUTABLE (wasm-c-api-function-references ${WALRUS_ROOT}/test/api/function_references.c)
    TARGET_LINK_LIBRARIES (wasm-c-api-function-references ${WALRUS_TARGET})
    ADD_TEST (NAME wasm-c-api-function-references COMMAND wasm-c-api-function-references)
    ADD_EXECUTABLE (wasm-c-api-foreign-references ${WALRUS_ROOT}/test/api/foreign_references.c)
    TARGET_LINK_LIBRARIES (wasm-c-api-foreign-references walrus-api-test-wat ${WALRUS_TARGET})
    ADD_TEST (NAME wasm-c-api-foreign-references COMMAND wasm-c-api-foreign-references)

    ADD_EXECUTABLE (wasm-c-api-trap-messages ${WALRUS_ROOT}/test/api/trap_messages.c)
    TARGET_LINK_LIBRARIES (wasm-c-api-trap-messages ${WALRUS_TARGET})
    ADD_TEST (NAME wasm-c-api-trap-messages COMMAND wasm-c-api-trap-messages)

    IF (NOT WIN32)
        ADD_EXECUTABLE (wasm-c-api-stack-limit ${WALRUS_ROOT}/test/api/stack_limit.c)
        TARGET_LINK_LIBRARIES (wasm-c-api-stack-limit ${WALRUS_TARGET} pthread)
        ADD_TEST (NAME wasm-c-api-stack-limit COMMAND wasm-c-api-stack-limit)
    ENDIF()

    ADD_EXECUTABLE (wasm-c-api-wasm3 ${WALRUS_ROOT}/test/api/wasm3.c)
    TARGET_LINK_LIBRARIES (wasm-c-api-wasm3 ${WALRUS_TARGET})
    ADD_TEST (NAME wasm-c-api-wasm3 COMMAND wasm-c-api-wasm3)

    function(WALRUS_C_API_EXAMPLE NAME)
        set(EXENAME wasm-c-api-${NAME})
        add_executable(${EXENAME} ${WALRUS_THIRD_PARTY_ROOT}/wasm-c-api/example/${NAME}.c)
        if (CMAKE_C_COMPILER_ID STREQUAL "MSVC" OR WALRUS_COMPILER_CLANG_CL)
            set_target_properties(${EXENAME} PROPERTIES COMPILE_FLAGS "-wd4311")
        else ()
            set_target_properties(${EXENAME} PROPERTIES COMPILE_FLAGS "-std=gnu11 -Wno-pointer-to-int-cast -g3")
        endif ()

        target_link_libraries(${EXENAME} ${WALRUS_TARGET})
    endfunction()

    WALRUS_C_API_EXAMPLE(callback)
#WALRUS_C_API_EXAMPLE(finalize)
    WALRUS_C_API_EXAMPLE(global)
    WALRUS_C_API_EXAMPLE(hello)
#WALRUS_C_API_EXAMPLE(hostref)
    WALRUS_C_API_EXAMPLE(multi)
    WALRUS_C_API_EXAMPLE(memory)
    WALRUS_C_API_EXAMPLE(reflect)
#WALRUS_C_API_EXAMPLE(serialize)
#WALRUS_C_API_EXAMPLE(start)
    WALRUS_C_API_EXAMPLE(table)
#WALRUS_C_API_EXAMPLE(trap)
#WALRUS_C_API_EXAMPLE(threads)
ENDIF()
