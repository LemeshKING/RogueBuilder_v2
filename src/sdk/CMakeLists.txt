add_library(RogueBuilderSDK INTERFACE)

add_library(
    RogueBuilder::SDK
    ALIAS RogueBuilderSDK
)

target_include_directories(
    RogueBuilderSDK
    INTERFACE
    "${CMAKE_CURRENT_SOURCE_DIR}/include"
)