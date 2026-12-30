add_library(waycast_options INTERFACE)

target_compile_options(waycast_options
  INTERFACE
    $<$<CXX_COMPILER_ID:GNU,Clang>:
      -Wall
      -Wextra
      -Wpedantic
      -Wshadow
      -Wformat=2
      -Wundef
      -Wcast-align
      -Wold-style-cast
      -Woverloaded-virtual
      -Wnon-virtual-dtor
      -Wimplicit-fallthrough
      -Wnull-dereference
      -Wconversion
      -Wsign-conversion
      -Wdouble-promotion
    >
    $<$<CXX_COMPILER_ID:GNU>:
      -Wduplicated-cond
      -Wduplicated-branches
      -Wlogical-op
      -Wuseless-cast
      -Wno-interference-size
    >
    $<$<BOOL:${MINGW}>:-mms-bitfields> # flag propagated by DirectXMath
    $<$<AND:$<CONFIG:Release>,$<CXX_COMPILER_ID:GNU,Clang>>:-march=native>
)
