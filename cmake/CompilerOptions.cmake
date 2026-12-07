add_library(RogueBuilderCompilerOptions INTERFACE)

add_library(
	RogueBuilder::CompilerOptions
	ALIAS RogueBuilderCompilerOptions
)

target_compile_features(
	RogueBuilderCompilerOptions
	INTERFACE
	cxx_std_20
)

if(MSVC)
	target_compile_options(
		RogueBuilderCompilerOptions
		INTERFACE
		/W4
		/permissive-
		/Zc::__cplusplus
	)
	
else()
	target_compile_options(
		RogueBuilderCompilerOptions
		INTERFACE
		-Wall
		-Wextra
		-Wpedantic
		-Wconversion
		-Wsign-conversion
	)
	
endif()

target_compile_definitions(
	RogueBuilderCompilerOptions
	INTERFACE
	$<$<CONFIG:Debug>:ROGUEBUILDER_DEBUG>
	$<$<CONFIG:Release>:ROGUEBUILDER_RELEASE>
)