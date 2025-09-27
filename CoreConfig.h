//
//  CoreConfig.h
//  MacSmoov
//
//  Created by Paul Zaremba on 4/13/24.
//

#ifndef CoreConfig_h
#define CoreConfig_h

#include <iostream>
#include <vector>
#include <functional>
#include <yaml-cpp/yaml.h>
#include "CoreConfigVals.h"

namespace fmsmoov {

class CoreConfig {
public:
    static CoreConfig* get_instance();
    ~CoreConfig();
    static void release();
    void add_changed_callback(const std::function<void()>);
    void remove_changed_callback(const std::function<void()>);
    bool is_valid();
    void set_audio_devices(const AUDIO_DEVICE& dev_info_input, const AUDIO_DEVICE& dev_info_output);
    void get_input_device(AUDIO_DEVICE& _in_dev);
    void set_input_device(const AUDIO_DEVICE& _in_dev);
    void get_output_device(AUDIO_DEVICE& _out_dev);
    void set_output_device(const AUDIO_DEVICE& _out_dev);
    void set_input_gain_enabled(bool enabled);
    bool get_input_gain_enabled();
    void get_input_gain(std::pair<float, float>& gain);
    void set_input_gain(const std::pair<float, float>& gain);
    bool get_input_level_enabled();
    void set_input_level_enabled(bool enabled);
    bool get_stereo_enhance_enabled();
    void set_stereo_enhance_enabled(bool enabled);
    float get_stereo_enhance_drive();
    void set_stereo_enhance_drive(float _drive);
    bool get_2band_agc_enabled();
    void set_2band_agc_enabled(bool _enabled);
    void get_agc_params(AGC_PARAMS& params);
    bool set_agc_params(const AGC_PARAMS& params);
    bool get_hf_enhance_enabled();
    void set_hf_enhance_enabled(bool enabled);
    bool get_mb_crossover_enabled();
    void set_mb_crossover_enabled(bool enabled);
    bool get_mb_compressor_enabled();
    void set_mb_compressor_enabled(bool enabled);
    bool get_mb_limiter_enabled();
    void set_mb_limiter_enabled(bool enabled);
    void get_mb_params(MULTIBAND_PARAMS& params);
    bool set_mb_params(const MULTIBAND_PARAMS& params);
    float get_mb_comp_band34_coupling();
    void set_mb_comp_band34_coupling(float _coupling);
    float get_mb_comp_band45_coupling();
    void set_mb_comp_band45_coupling(float _coupling);
    float get_mb_comp_band32_coupling();
    void set_mb_comp_band32_coupling(float _coupling);
    float get_mb_comp_band23_coupling();
    void set_mb_comp_band23_coupling(float _coupling);
    float get_mb_comp_band21_coupling();
    void set_mb_comp_band21_coupling(float _coupling);
    void get_lookahead_limiter_params(COMPRESSOR_PARAMS& _params);
    void set_lookahead_limiter_params(const COMPRESSOR_PARAMS& _params);
    bool get_clipper_enabled();
    void set_clipper_enabled(bool _enable);
    float get_clip_level();
    void set_clip_level(float _clip_level);
    void set_output_gain_enabled(bool enabled);
    bool get_output_gain_enabled();
    void get_output_gain(std::pair<float, float>& gain);
    void set_output_gain(const std::pair<float, float>& gain);
    bool load(const std::wstring& filename);
    bool save(const std::wstring& filename = std::wstring());
    void set(const CORE_CONFIG_VALS& _vals);
    void get(CORE_CONFIG_VALS& _vals);
    
private:
    CoreConfig();
    std::vector <std::function<void()>>* changed_callbacks;
    bool valid;
    CORE_CONFIG_VALS vals;
    YAML::Node yaml_node;
};

}

#endif /* CoreConfig_h */
