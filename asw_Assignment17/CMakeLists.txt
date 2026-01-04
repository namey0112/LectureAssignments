cmake_minimum_required(VERSION 3.10)
project(AutomotiveMusicPlayerEngine)

set(CMAKE_CXX_STANDARD 17)

# Shared library for ECU components
add_library(ecu_lib 
    src/ISensor.h 
    src/TemperatureSensor.h 
    src/TemperatureSensor.cpp 
    src/SpeedSensor.h 
    src/SpeedSensor.cpp 
    src/ECUManager.h 
    src/ECUManager.cpp 
    src/DataLoggingService.h 
    src/DataLoggingService.cpp 
    src/DiagnosticTool.h 
    src/DiagnosticTool.cpp
    src/SensorMemoryPool.h
    src/SensorMemoryPool.cpp
    src/ECUManagerPool.h
    src/ECUManagerPool.cpp)

# Main executable
add_executable(automotive_music_player_engine src/main.cpp)
target_link_libraries(automotive_music_player_engine ecu_lib)
