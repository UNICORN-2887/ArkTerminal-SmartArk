/*
 * SPDX-FileCopyrightText: 2023 Espressif Systems (Shanghai) CO LTD
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#include <stdio.h>
#include <algorithm>
#include <fcntl.h>
#include <dirent.h>
#include <string.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_check.h"
#include "esp_heap_caps.h"
#include "esp_lvgl_port.h"
#include "esp_lvgl_simple_player/media_src_storage.h"
#include "esp_lvgl_simple_player/esp_lvgl_simple_player.h"
#include "VideoPlayer.hpp"

#define TAG "AppVideoPlayer"

#define APP_SUPPORT_VIDEO_FILE_EXT  ".mjpeg"
#define SD_MOUNT_POINT              "/sdcard"
#define APP_MAX_VIDEO_NUM           (15)
#define APP_VIDEO_FRAME_BUF_SIZE    (480 * 800 * 2)  // 适配当前屏幕 480x800
#define APP_CACHE_BUF_SIZE          (64 * 1024)

static lv_obj_t *s_video_screen = NULL;
static esp_lvgl_simple_player_cfg_t player_cfg = {};

// 播放指定视频文件
static void play_video_file(const char *video_path)
{
    if (s_video_screen) {
        // 清理之前的播放器
        esp_lvgl_simple_player_del();
        lvgl_port_lock(0);
        lv_obj_del(s_video_screen);
        s_video_screen = NULL;
        lvgl_port_unlock();
    }

    // 创建新的容器
    lvgl_port_lock(0);
    s_video_screen = lv_obj_create(lv_scr_act());
    lv_obj_set_size(s_video_screen, 480, 800);  // 全屏
    lv_obj_set_pos(s_video_screen, 0, 0);
    lv_obj_set_style_bg_color(s_video_screen, lv_color_black(), 0);
    lv_obj_set_style_border_width(s_video_screen, 0, 0);
    lvgl_port_unlock();

    // 配置播放器
    memset(&player_cfg, 0, sizeof(player_cfg));
    player_cfg.video_path = video_path;
    player_cfg.screen = s_video_screen;
    player_cfg.buff_size = APP_VIDEO_FRAME_BUF_SIZE;
    player_cfg.cache_buff_size = APP_CACHE_BUF_SIZE;
    player_cfg.cache_buff_in_psram = true;
    player_cfg.screen_width = 480;
    player_cfg.screen_height = 800;
    player_cfg.bgm_path = NULL;  // 不使用背景音乐
    player_cfg.flags.hide_controls = true;
    player_cfg.flags.hide_slider = true;
    player_cfg.flags.auto_height = false;

    // 创建并启动播放器
    if (esp_lvgl_simple_player_create(&player_cfg)) {
        esp_lvgl_simple_player_play();
        ESP_LOGI(TAG, "Started playing: %s", video_path);
    }
}

// 查找并播放第一个视频文件
static void search_and_play_first_video(void)
{
    DIR *d = opendir(SD_MOUNT_POINT);
    if (!d) {
        ESP_LOGE(TAG, "Failed to open SD card directory: %s", SD_MOUNT_POINT);
        return;
    }

    struct dirent *dir;
    while ((dir = readdir(d)) != NULL) {
        if (dir->d_type != DT_DIR) {
            const char *ext = strrchr(dir->d_name, '.');
            if (ext && strcasecmp(ext, ".mjpeg") == 0) {
                static char video_path[300];
                snprintf(video_path, sizeof(video_path), "%s/%s", SD_MOUNT_POINT, dir->d_name);
                ESP_LOGI(TAG, "Found video file: %s", video_path);
                closedir(d);
                play_video_file(video_path);
                return;
            }
        }
    }
    closedir(d);
    ESP_LOGW(TAG, "No video files found in %s", SD_MOUNT_POINT);
}

// 查找并播放指定视频文件
bool play_video_by_name(const char *filename)
{
    if (!filename) {
        ESP_LOGE(TAG, "Filename is NULL");
        return false;
    }

    static char video_path[300];
    snprintf(video_path, sizeof(video_path), "%s/%s", SD_MOUNT_POINT, filename);

    // 检查文件是否存在
    FILE *f = fopen(video_path, "rb");
    if (f) {
        fclose(f);
        ESP_LOGI(TAG, "Playing video: %s", video_path);
        play_video_file(video_path);
        return true;
    } else {
        ESP_LOGE(TAG, "Video file not found: %s", video_path);
        return false;
    }
}

// 停止视频播放
void stop_video_playback(void)
{
    if (s_video_screen) {
        esp_lvgl_simple_player_stop();
        esp_lvgl_simple_player_del();
        
        lvgl_port_lock(0);
        lv_obj_del(s_video_screen);
        s_video_screen = NULL;
        lvgl_port_unlock();
        
        ESP_LOGI(TAG, "Video playback stopped");
    }
}

// 初始化并播放第一个视频
void video_player_init(void)
{
    ESP_LOGI(TAG, "Video player initializing...");
    search_and_play_first_video();
}
