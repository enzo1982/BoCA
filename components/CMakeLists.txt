# Components

foreach(type decoder deviceinfo dsp encoder extension muxer output playlist tagger verifier)
	add_subdirectory(${type})
endforeach()
