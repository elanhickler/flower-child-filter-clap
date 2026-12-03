add_library(soemdsp-flower-child INTERFACE)
add_library(soemdsp::flower_child ALIAS soemdsp-flower-child)
target_include_directories(soemdsp-flower-child INTERFACE "${CMAKE_SOURCE_DIR}/dsp" "${CMAKE_SOURCE_DIR}/dsp/include")
target_compile_features(soemdsp-flower-child INTERFACE cxx_std_20)
