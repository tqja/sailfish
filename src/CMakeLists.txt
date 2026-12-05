add_library(sailfish_core STATIC
        core/util/unique_fd.h
        core/capture/gsr_ipc.cpp
        core/capture/gsr_ipc.h
        core/capture/recorder.cpp
        core/capture/recorder.h
        core/capture/gsr_process.cpp
        core/capture/gsr_process.h
        core/capture/recorder_config.cpp
        core/capture/recorder_config.h
)

target_include_directories(sailfish_core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(sailfish_core PUBLIC nlohmann_json::nlohmann_json)

add_executable(sailfish main.cpp
        core/games/game_detector.cpp
        core/games/game_detector.h)
target_link_libraries(sailfish PRIVATE sailfish_core)