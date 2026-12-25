add_executable(ibkr_examples
    src/main.cpp
)

target_link_libraries(ibkr_examples PRIVATE Ib.C.Api.Client::Ib.C.Api.Client)
target_compile_features(ibkr_examples PRIVATE cxx_std_23)

set_target_properties(ibkr_examples PROPERTIES
    CXX_STANDARD_REQUIRED ON
    CXX_EXTENSIONS OFF
)
