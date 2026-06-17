/*
 * SPDX-FileCopyrightText: 2023 Espressif Systems (Shanghai) CO LTD
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#pragma once

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Initialize video player and play the first video found on SD card
 */
void video_player_init(void);

/**
 * @brief Play a specific video file by name
 *
 * @param filename Video file name (e.g., "test.mjpeg")
 * @return true if video file found and playback started, false otherwise
 */
bool play_video_by_name(const char *filename);

/**
 * @brief Stop video playback and cleanup
 */
void stop_video_playback(void);

#ifdef __cplusplus
}
#endif
