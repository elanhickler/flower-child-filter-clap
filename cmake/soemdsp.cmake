add_library(soemdsp-fmd INTERFACE)
add_library(soemdsp::fmd ALIAS soemdsp-fmd)
target_include_directories(soemdsp-fmd INTERFACE "${CMAKE_SOURCE_DIR}/dsp" "${CMAKE_SOURCE_DIR}/dsp/include")
target_compile_features(soemdsp-fmd INTERFACE cxx_std_20)
