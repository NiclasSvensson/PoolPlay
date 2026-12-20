cmake_minimum_required(VERSION 3.16)

project(PoolPlay VERSION 1.0.0.0)

find_package(Boost REQUIRED COMPONENTS program_options)
find_package(SFML 3 COMPONENTS Graphics Window System REQUIRED)
#find_package(SFML REQUIRED COMPONENTS graphics audio)
find_package(OpenSSL REQUIRED)

FILE(
  GLOB
  SOURCES
  "src/main.cpp"
  "src/filereader.cpp"
  "src/matrix.cpp"
  "src/filewriter.cpp"
  "src/permutations.cpp"
  "src/webfetcher.cpp"
  "src/printer.cpp"
)

# Compile executable
add_executable(app ${SOURCES})

target_link_libraries(app Boost::program_options OpenSSL::SSL OpenSSL::Crypto sfml-graphics sfml-window sfml-system)
