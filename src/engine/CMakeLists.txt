add_library(RogueBuilderEngine INTERFACE)

add_library(
    RogueBuilder::Engine
    ALIAS RogueBuilderEngine
)

target_include_directories(
    RogueBuilderEngine
    INTERFACE
    "${CMAKE_CURRENT_SOURCE_DIR}/include"
)

target_link_libraries(
    RogueBuilderEngine
    INTERFACE
    RogueBuilder::CompilerOptions
    SDL3::SDL3
    glm::glm
    nlohmann_json::nlohmann_json
    spdlog::spdlog
    glad_gl_core_33
    RogueBuilder::Stb
    OpenGL::GL
)