cmake_minimum_required(VERSION 3.16)

project(PoolPlay VERSION 1.0.0.0)

FILE(
  GLOB
  SOURCES
  "src/main.cpp"
  "src/filereader.cpp"
)

# Compile executable
add_executable(app ${SOURCES})