set(APPS_DIR ./)

# 视频播放器源文件
set(VIDEO_PLAYER_SRCS
    video_player/VideoPlayer.cpp
    video_player/esp_lvgl_simple_player/esp_lvgl_simple_player.c
    video_player/esp_lvgl_simple_player/media_src_storage.c
)

# 图片显示器源文件
set(IMAGE_DISPLAY_SRCS
    image_display/ImageDisplay.cpp
)

idf_component_register(
    SRCS ${VIDEO_PLAYER_SRCS} ${IMAGE_DISPLAY_SRCS}
    INCLUDE_DIRS 
        ${APPS_DIR}
        video_player
        video_player/esp_lvgl_simple_player
        image_display
    REQUIRES 
        lvgl__lvgl
        esp_lvgl_port
        esp_driver_jpeg
        driver
        fatfs
        freertos
        esp_timer
        esp_system
    PRIV_REQUIRES
        esp_driver_jpeg
)

target_compile_options(
    ${COMPONENT_LIB}
    PRIVATE
    $<$<COMPILE_LANGUAGE:C>:
        -Wno-format
        -Wno-incompatible-pointer-types
        -Wno-int-conversion
    >
    $<$<COMPILE_LANGUAGE:CXX>:
        -Wno-format
        -Wno-conversion-null
        -Wno-attributes
        -Wno-write-strings
    >
    -DLV_LVGL_H_INCLUDE_SIMPLE
)
