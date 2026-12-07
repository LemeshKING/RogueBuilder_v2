add_library(RogueBuilderRuntime INTERFACE)

add_library(
    RogueBuilder::Runtime
    ALIAS RogueBuilderRuntime
)

target_link_libraries(
    RogueBuilderRuntime
    INTERFACE
    RogueBuilder::Engine
)