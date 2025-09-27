#ifndef __CORE_CONFIG_VALS_H__
#define __CORE_CONFIG_VALS_H__

#include <string>
#include "core_common.h"

namespace fmsmoov {

typedef struct {
    uint32_t device_id;
    std::wstring device_name;
    std::wstring device_uid;
} AUDIO_DEVICE;

typedef struct
{
    std::string cfg_file_path;
    std::string version;
    std::string cfg_name;
    bool enable_input_gain;
    std::pair<float, float> input_gain;
    bool enable_input_level;
    bool enable_stereo_enhance;
    float stereo_enhance_drive;
    bool enable_hf_enhance;
    bool enable_mb_crossover;
    AGC_PARAMS agc_params;
    MULTIBAND_PARAMS multiband_params;
    float clip_level;
    COMPRESSOR_PARAMS lookahead_limiter_params;
    bool enable_clipper;
    bool enable_output_gain;
    std::pair<float, float> output_gain;
    AUDIO_DEVICE audio_device_input;
    AUDIO_DEVICE audio_device_output;
} CORE_CONFIG_VALS;

} //fmsmoov

#endif /* __CORE_CONFIG_VALS_H__ */
