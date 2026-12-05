cmake_minimum_required(VERSION 3.23)
project(ClinAssist)
add_executable(ClinAssist)
target_link_libraries(ClinAssist PRIVATE Drogon::Drogon)
find_package(Drogon CONFIG REQUIRED)
target_sources(ClinAssist
    PRIVATE
        backend/main.cpp
)
target_compile_features(ClinAssist PRIVATE cxx_std_20)
set_target_properties(ClinAssist PROPERTIES CXX_EXTENSIONS OFF)