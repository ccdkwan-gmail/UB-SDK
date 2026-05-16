#ifndef MAX98091_H
#define MAX98091_H

#include "ub_sdk/platform/common.h"

/**
 * @brief Setup max98091 with provided parameters
 * 
 * @param samplerate sample rate in samples/sec
 * @param samplewidth sample width in bits/sample
 * @return true for successful setup
 * @return false for failed
 */
bool max98091_setup(uint32_t samplerate, uint32_t samplewidth);

/**
 * @brief Turn volume up
 */
void max98091_volup();

/**
 * @brief Turn volume down
 */
void max98091_voldown();

/**
 * @brief Mute
 */
void max98091_volmute();

/**
 * @brief Unmute
 */
void max98091_volunmute();

#endif /* MAX98091_H */
