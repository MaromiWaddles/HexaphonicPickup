cmake_minimum_required(VERSION 3.22)

project(MidiGuitar)


file(GLOB pitchLib "pitchLib/source/*.*pp")
file(GLOB midiLib "midifile-master/src/*.cpp")

add_library(midiLib STATIC ${midiLib})
target_include_directories(midiLib PUBLIC midifile-master/include)

add_library(pitchLib STATIC ${pitchLib})
target_include_directories(pitchLib PUBLIC pitchLib/include)
target_link_libraries(pitchLib PUBLIC midiLib) #Linking midiLib so that pitchLib can use it

#often not needed, feel free to ignore this line and comment it out if need be
set(CMAKE_SKIP_RPATH TRUE)

#function to add multiple executables
function(add_test_exe name source)
    add_executable(${name} ${source})
    target_link_libraries(${name} PRIVATE pitchLib)
endfunction()

#Puts executable in top folder with cmakelist (not needed yet (maybe at all))
#set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR})


add_test_exe(TestMidiOutput TestMidiOutput.cpp)
add_test_exe(GuitarTest GuitarTest.cpp)
add_test_exe(TestDetection TestDetection.cpp)
