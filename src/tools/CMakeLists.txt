add_library(RogueBuilderTools INTERFACE)

add_library(
    RogueBuilder::Tools
    ALIAS RogueBuilderTools
)

target_link_libraries(
    RogueBuilderTools
    INTERFACE
    RogueBuilder::Engine
)