# Build the app, using the HAL

include_directories(include)
file(GLOB MY_SOURCES 
    "src/*.cpp"
    "src/*.c"
)
add_executable(kanjamScoring ${MY_SOURCES})

# Make use of the HAL library
target_link_libraries(kanjamScoring LINK_PRIVATE hal)

add_custom_command(TARGET kanjamScoring POST_BUILD 
  COMMAND "${CMAKE_COMMAND}" -E copy 
     "$<TARGET_FILE:kanjamScoring>"
     "$ENV{HOME}/ensc351/public/myApps/kanjamScoring"
  COMMENT "Copying ARM executable to public NFS directory")

add_custom_command(TARGET kanjamScoring POST_BUILD
  COMMAND "${CMAKE_COMMAND}" -E copy_directory
    "${CMAKE_SOURCE_DIR}/../ENSC351_Project-scoreboard-server/server"
    "$ENV{HOME}/ensc351/public/myApps/scoreboard-server"
  COMMENT "Copying scoreboard server to public NFS directory")
