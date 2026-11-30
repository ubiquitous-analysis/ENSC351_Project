# Build the app, using the HAL

include_directories(include)
file(GLOB MY_SOURCES 
    "src/*.cpp"
    "src/*.c"
)
add_executable(beagleOutput ${MY_SOURCES})

# Make use of the HAL library
target_link_libraries(beagleOutput LINK_PRIVATE hal)

add_custom_command(TARGET beagleOutput POST_BUILD 
  COMMAND "${CMAKE_COMMAND}" -E copy 
     "$<TARGET_FILE:beagleOutput>"
     "~/ensc351/public/beagleOutput" 
  COMMENT "Copying ARM executable to public NFS directory")
