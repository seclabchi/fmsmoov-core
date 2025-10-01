//
//  CoreConfig.cpp
//  MacSmoov
//
//  Created by Paul Zaremba on 4/13/24.
//

#include <stdio.h>
#include <iostream>
#include <fstream>
#include <locale>
#include <codecvt>
#include <string>
#include <exception>
#include "CoreConfig.h"

namespace YAML {
  template<>
  struct convert<COMPRESSOR_KNEE_TYPE> {
    static Node encode(const COMPRESSOR_KNEE_TYPE& rhs) {
      switch (rhs) {
          case COMPRESSOR_KNEE_TYPE::HARD_KNEE:   return Node("hard");
          case COMPRESSOR_KNEE_TYPE::SOFT_KNEE:   return Node("soft");
          default:                              return Node("unknown");
      }
    }

    static bool decode(const Node& node, COMPRESSOR_KNEE_TYPE& rhs) {
      if (!node.IsScalar()) {
        return false;
      }
      const std::string value = node.Scalar();
      if (value == "hard") {
          rhs = COMPRESSOR_KNEE_TYPE::HARD_KNEE;
      } else if (value == "soft") {
          rhs = COMPRESSOR_KNEE_TYPE::SOFT_KNEE;
      } else {
        return false;
      }
      return true;
    }
  };
}

namespace YAML {
  template<>
  struct convert<MAKEUP_GAIN_MODE> {
    static Node encode(const MAKEUP_GAIN_MODE& rhs) {
      switch (rhs) {
          case MAKEUP_GAIN_MODE::AUTO:    return Node("auto");
          case MAKEUP_GAIN_MODE::MANUAL:  return Node("manual");
          default:                       return Node("unknown");
      }
    }

    static bool decode(const Node& node, MAKEUP_GAIN_MODE& rhs) {
      if (!node.IsScalar()) {
        return false;
      }
      const std::string value = node.Scalar();
      if (value == "auto") {
          rhs = MAKEUP_GAIN_MODE::AUTO;
      } else if (value == "manual") {
          rhs = MAKEUP_GAIN_MODE::MANUAL;
      } else {
        return false;
      }
      return true;
    }
  };
}

namespace fmsmoov {

static CoreConfig* the_instance = nullptr;

/*
 * ===================================================================================
 * DEFAULT FALLBACK FACTORY SETTINGS.  These are loaded if a config file is not found.
 * ===================================================================================
 */

/*===================================*/
/* 2-BAND AGC                        */
/*===================================*/
static const AGC_PARAMS agc_params_default = {
    .enabled = true,
    .mute_lo = false,
    .mute_hi = false,
    .drive = 10.0,
    .thresh = -24.0,
    .release_master = 15.000,
    .release_bass = 15.000,
    .gate_thresh = -24.0,
    .bass_coupling = 0.3,
    .window_size = -3.0,
    .window_release = 60,
    .ratio = 1000.0,
    .bass_thresh = 0.0,
    .idle_gain = 0.0,
    .attack_master = 0.3,
    .attack_bass = 0.4,
    .bass_knee_type = COMPRESSOR_KNEE_TYPE::SOFT_KNEE,
    .bass_knee_width = 1.0,
    .master_knee_type = COMPRESSOR_KNEE_TYPE::SOFT_KNEE,
    .master_knee_width = 1.0,
    .bass_makeup_gain_mode = MAKEUP_GAIN_MODE::MANUAL,
    .bass_makeup_gain = 0.0,
    .master_makeup_gain_mode = MAKEUP_GAIN_MODE::MANUAL,
    .master_makeup_gain = 0.0
};

/*===================================*/
/* MULTIBAND COMPRESSORS             */
/*===================================*/

static const float multiband_drive = 10.0f;
static const float multiband_gate_thresh = -30.0f;

static const COMPRESSOR_PARAMS comp_params_b1_default = {
    .thresh = -24.0,
    .release = .100,
    .gate_thresh = multiband_gate_thresh,
    .ratio = 1.5,
    .attack = 0.100,
    .knee_type = COMPRESSOR_KNEE_TYPE::SOFT_KNEE,
    .knee_width = 3.0f,
    .idle_gain = 0.0f,
    .makeup_gain_mode = MAKEUP_GAIN_MODE::MANUAL,
    .makeup_gain = 0.0f
 };
 
static const COMPRESSOR_PARAMS comp_params_b2_default = {
    .thresh = -24.0,
    .release = .100,
    .gate_thresh = multiband_gate_thresh,
    .ratio = 1.5,
    .attack = 0.100,
    .knee_type = COMPRESSOR_KNEE_TYPE::SOFT_KNEE,
    .knee_width = 3.0f,
    .idle_gain = 0.0f,
    .makeup_gain_mode = MAKEUP_GAIN_MODE::MANUAL,
    .makeup_gain = 0.0f

 };
 
static const COMPRESSOR_PARAMS comp_params_b3_default = {
    .thresh = -24.0,
    .release = .100,
    .gate_thresh = multiband_gate_thresh,
    .ratio = 1.5,
    .attack = 0.100,
    .knee_type = COMPRESSOR_KNEE_TYPE::SOFT_KNEE,
    .knee_width = 3.0f,
    .idle_gain = 0.0f,
    .makeup_gain_mode = MAKEUP_GAIN_MODE::MANUAL,
    .makeup_gain = 0.0f
 };
 
static const COMPRESSOR_PARAMS comp_params_b4_default = {
    .thresh = -24.0,
    .release = .100,
    .gate_thresh = multiband_gate_thresh,
    .ratio = 1.5,
    .attack = 0.100,
    .knee_type = COMPRESSOR_KNEE_TYPE::SOFT_KNEE,
    .knee_width = 3.0f,
    .idle_gain = 0.0f,
    .makeup_gain_mode = MAKEUP_GAIN_MODE::MANUAL,
    .makeup_gain = 0.0f
 };
 
static const COMPRESSOR_PARAMS comp_params_b5_default = {
    .thresh = -24.0,
    .release = .100,
    .gate_thresh = multiband_gate_thresh,
    .ratio = 1.5,
    .attack = 0.100,
    .knee_type = COMPRESSOR_KNEE_TYPE::SOFT_KNEE,
    .knee_width = 3.0f,
    .idle_gain = 0.0f,
    .makeup_gain_mode = MAKEUP_GAIN_MODE::MANUAL,
    .makeup_gain = 0.0f
 };
 
 /*===================================*/
 /* LIMITERS                          */
 /*===================================*/


static const COMPRESSOR_PARAMS lim_params_b1_default = {
    .thresh = -24.0,
    .release = .020,
    .gate_thresh = multiband_gate_thresh,
    .ratio = 10,
    .attack = .020,
    .knee_type = COMPRESSOR_KNEE_TYPE::SOFT_KNEE,
    .knee_width = 3.0f,
    .idle_gain = 0.0f,
    .makeup_gain_mode = MAKEUP_GAIN_MODE::MANUAL,
    .makeup_gain = 0.0f
 };
 
static const COMPRESSOR_PARAMS lim_params_b2_default = {
    .thresh = -24.0,
    .release = .020,
    .gate_thresh = multiband_gate_thresh,
    .ratio = 10,
    .attack = .020,
    .knee_type = COMPRESSOR_KNEE_TYPE::SOFT_KNEE,
    .knee_width = 3.0f,
    .idle_gain = 0.0f,
    .makeup_gain_mode = MAKEUP_GAIN_MODE::MANUAL,
    .makeup_gain = 0.0f
 };
 
static const COMPRESSOR_PARAMS lim_params_b3_default = {
    .thresh = -24.0,
    .release = .020,
    .gate_thresh = multiband_gate_thresh,
    .ratio = 10,
    .attack = .020,
    .knee_type = COMPRESSOR_KNEE_TYPE::SOFT_KNEE,
    .knee_width = 3.0f,
    .idle_gain = 0.0f,
    .makeup_gain_mode = MAKEUP_GAIN_MODE::MANUAL,
    .makeup_gain = 0.0f
 };
 
static const COMPRESSOR_PARAMS lim_params_b4_default = {
    .thresh = -24.0,
    .release = .020,
    .gate_thresh = multiband_gate_thresh,
    .ratio = 10,
    .attack = .020,
    .knee_type = COMPRESSOR_KNEE_TYPE::SOFT_KNEE,
    .knee_width = 3.0f,
    .idle_gain = 0.0f,
    .makeup_gain_mode = MAKEUP_GAIN_MODE::MANUAL,
    .makeup_gain = 0.0f
 };
 
static const COMPRESSOR_PARAMS lim_params_b5_default = {
    .thresh = -24.0,
    .release = .020,
    .gate_thresh = multiband_gate_thresh,
    .ratio = 10,
    .attack = .020,
    .knee_type = COMPRESSOR_KNEE_TYPE::SOFT_KNEE,
    .knee_width = 3.0f,
    .idle_gain = 0.0f,
    .makeup_gain_mode = MAKEUP_GAIN_MODE::MANUAL,
    .makeup_gain = 0.0f
 };

static const COMPRESSOR_PARAMS lookahead_limiter_params_default = {
    .thresh = -9.0f,
    .release = .040,
    .gate_thresh = -100.0f,
    .ratio = 1000,
    .attack = .015,
    .knee_type = COMPRESSOR_KNEE_TYPE::SOFT_KNEE,
    .knee_width = 1.0f,
    .idle_gain = 0.0f,
    .makeup_gain_mode = MAKEUP_GAIN_MODE::MANUAL,
    .makeup_gain = 0.0f
};
 
static const MULTIBAND_PARAMS multiband_params_default = {
    .enabled = true,
    .drive = 12.0f,
    .gate_thresh = -40.0f,
    .limiters_enabled = true,
    .master_post_gain = 0.0f,
    .band1_solo = false,
    .band1_mute = false,
    .band2_solo = false,
    .band2_mute = false,
    .band3_solo = false,
    .band3_mute = false,
    .band4_solo = false,
    .band4_mute = false,
    .band5_solo = false,
    .band5_mute = false,
    .band1_compressor_enabled = true,
    .band2_compressor_enabled = true,
    .band3_compressor_enabled = true,
    .band4_compressor_enabled = true,
    .band5_compressor_enabled = true,
    .comp_params = {
        comp_params_b1_default,
        comp_params_b2_default,
        comp_params_b3_default,
        comp_params_b4_default,
        comp_params_b5_default
    },
    .lim_params = {
        lim_params_b1_default,
        lim_params_b2_default,
        lim_params_b3_default,
        lim_params_b4_default,
        lim_params_b5_default
    }
 };
 

CoreConfig::CoreConfig() {

    changed_callbacks = new std::vector<std::function<void()>>();

    vals = CORE_CONFIG_VALS {
        .cfg_file_path = std::string(),
        .version = "0.0",
        .cfg_name = "default",
        .enable_input_gain = true,
        .input_gain = {0.0, 0.0},
        .enable_input_level = true,
        .enable_hf_enhance = false,
        .enable_mb_crossover = false,
        .agc_params = agc_params_default,
        .multiband_params = multiband_params_default,
        .lookahead_limiter_params = lookahead_limiter_params_default
    };

    valid = false;
}

CoreConfig::~CoreConfig() {
    delete changed_callbacks;
}

CoreConfig* CoreConfig::get_instance() {
    if(nullptr == the_instance) {
        the_instance = new CoreConfig();
    }
    
    return the_instance;
}

void CoreConfig::release() {
    if (the_instance) {
        delete the_instance;
    }
    the_instance = NULL;
}

void CoreConfig::add_changed_callback(const std::function<void()> cb) {
    changed_callbacks->push_back(cb);
}

void CoreConfig::remove_changed_callback(const std::function<void()> cb) {
    throw std::logic_error("Not implemented.");
}

bool CoreConfig::is_valid() {
    return valid;
}

void CoreConfig::set_audio_devices(const AUDIO_DEVICE& dev_info_input, const AUDIO_DEVICE& dev_info_output) {
    set_input_device(dev_info_input);
    set_output_device(dev_info_output);
    save();
}

void CoreConfig::get_input_device(AUDIO_DEVICE& _in_dev) {
    _in_dev = vals.audio_device_input;
}

void CoreConfig::set_input_device(const AUDIO_DEVICE& _in_dev) {
    vals.audio_device_input = _in_dev;
    save();
}

void CoreConfig::get_output_device(AUDIO_DEVICE& _out_dev) {
    _out_dev = vals.audio_device_output;
}

void CoreConfig::set_output_device(const AUDIO_DEVICE& _out_dev) {
    vals.audio_device_output = _out_dev;
    save();
}

void CoreConfig::set_input_gain_enabled(bool enabled) {
    vals.enable_input_gain = enabled;
    save();
}

bool CoreConfig::get_input_gain_enabled() {
    return vals.enable_input_gain;
}

void CoreConfig::get_input_gain(std::pair<float, float>& gain) {
    gain = vals.input_gain;
}

void CoreConfig::set_input_gain(const std::pair<float, float>& gain) {
    vals.input_gain = gain;
    save();
}

bool CoreConfig::get_input_level_enabled() {
    return vals.enable_input_level;
}

void CoreConfig::set_input_level_enabled(bool enabled) {
    vals.enable_input_level = enabled;
    save();
}

bool CoreConfig::get_stereo_enhance_enabled() {
    return vals.enable_stereo_enhance;
}

void CoreConfig::set_stereo_enhance_enabled(bool enabled) {
    vals.enable_stereo_enhance = enabled;
    save();
}

float CoreConfig::get_stereo_enhance_drive() {
    return vals.stereo_enhance_drive;
}

void CoreConfig::set_stereo_enhance_drive(float _drive) {
    vals.stereo_enhance_drive = _drive;
    save();
}

bool CoreConfig::get_2band_agc_enabled() {
    return vals.agc_params.enabled;
}

void CoreConfig::set_2band_agc_enabled(bool _enabled) {
    vals.agc_params.enabled = _enabled;
    save();
}

void CoreConfig::get_agc_params(AGC_PARAMS& params) {
    params = vals.agc_params;
}

bool CoreConfig::set_agc_params(const AGC_PARAMS& params) {
    vals.agc_params = params;
    save();
    return true;
}

bool CoreConfig::get_hf_enhance_enabled() {
    return vals.enable_hf_enhance;
}

void CoreConfig::set_hf_enhance_enabled(bool enabled) {
    vals.enable_hf_enhance = enabled;
    save();
}

bool CoreConfig::get_mb_crossover_enabled() {
    return vals.enable_mb_crossover;
}

void CoreConfig::set_mb_crossover_enabled(bool enabled) {
    vals.enable_mb_crossover = enabled;
    save();
}

bool CoreConfig::get_mb_compressor_enabled() {
    return vals.multiband_params.enabled;
}

void CoreConfig::set_mb_compressor_enabled(bool enabled) {
    vals.multiband_params.enabled = enabled;
    save();
}

bool CoreConfig::get_mb_limiter_enabled() {
    return vals.multiband_params.limiters_enabled;
}

void CoreConfig::set_mb_limiter_enabled(bool enabled) {
    vals.multiband_params.limiters_enabled = enabled;
    save();
}

void CoreConfig::get_mb_params(MULTIBAND_PARAMS& params) {
    params = vals.multiband_params;
}

bool CoreConfig::set_mb_params(const MULTIBAND_PARAMS& params) {
    vals.multiband_params = params;
    save();
    return true;
}

void CoreConfig::get_lookahead_limiter_params(COMPRESSOR_PARAMS& _params) {
    _params = vals.lookahead_limiter_params;
}

void CoreConfig::set_lookahead_limiter_params(const COMPRESSOR_PARAMS& _params) {
    vals.lookahead_limiter_params = _params;
    save();
}

float CoreConfig::get_clip_level() {
    return vals.clip_level;
}
void CoreConfig::set_clip_level(float _clip_level) {
    vals.clip_level = _clip_level;
    save();
}

bool CoreConfig::get_output_gain_enabled() {
    return vals.enable_output_gain;
}

void CoreConfig::set_output_gain_enabled(bool enabled) {
    vals.enable_output_gain = enabled;
    save();
}

void CoreConfig::get_output_gain(std::pair<float, float>& gain) {
    gain = vals.output_gain;
}

void CoreConfig::set_output_gain(const std::pair<float, float>& gain) {
    vals.output_gain = gain;
    save();
}

/*
 * TODO: Rework the config file read
 * This entire section is hokey, we don't need to iterate through the map
 * looking for the keys.  The keys should be determinate.  Also, there's absolutely
 * no exception handling so if the config file read blows up the whole thing won't
 * work right.
 */
bool CoreConfig::load(const std::wstring &filename) {
    
    std::wstring_convert<std::codecvt_utf8<wchar_t>> converter;
    vals.cfg_file_path = converter.to_bytes(filename);
    
    std::ifstream cfg_file_stream;
    
    try {
        std::cout << "Reading config from " << vals.cfg_file_path << std::endl;
        
        cfg_file_stream.open(vals.cfg_file_path);
        if(cfg_file_stream.fail()) {
            std::cerr << "Can't open config file for reasons..." << strerror(errno) << std::endl;
            throw std::ios_base::failure("Can't open config file.");
        }
        else {
            std::wstring_convert<std::codecvt_utf8_utf16<wchar_t>> converter;

            yaml_node = YAML::LoadFile(vals.cfg_file_path);
            
            //std::cout << "Config YAML Dump:\n=================\n" << YAML::Dump(yaml_node).c_str() << std::endl;
            
            YAML::Node audio_devices_node = yaml_node["audio_devices"];
            YAML::Node input_devices_node = audio_devices_node["input"];
            vals.audio_device_input.device_name = converter.from_bytes(input_devices_node["device_name"].as<std::string>());
            vals.audio_device_input.device_id = input_devices_node["device_id"].as<uint32_t>();
            vals.audio_device_input.device_uid = converter.from_bytes(input_devices_node["device_uid"].as<std::string>());
            
            YAML::Node output_devices_node = audio_devices_node["output"];
            vals.audio_device_output.device_name = converter.from_bytes(output_devices_node["device_name"].as<std::string>());
            vals.audio_device_output.device_id = output_devices_node["device_id"].as<uint32_t>();
            vals.audio_device_output.device_uid = converter.from_bytes(output_devices_node["device_uid"].as<std::string>());
            
            YAML::Node input_gain_node = yaml_node["input_gain"];
            vals.enable_input_gain = input_gain_node["enabled"].as<bool>();
            float input_gain_L = input_gain_node["L"].as<float>();
            float input_gain_R = input_gain_node["R"].as<float>();
            vals.input_gain = std::make_pair(input_gain_L, input_gain_R);
            
            YAML::Node input_level = yaml_node["input_level"];
            vals.enable_input_level = input_level["enabled"].as<bool>();
            
            YAML::Node stereo_enhance_node = yaml_node["stereo_enhance"];
            vals.enable_stereo_enhance = stereo_enhance_node["enabled"].as<bool>();
            vals.stereo_enhance_drive = stereo_enhance_node["drive"].as<float>();
            
            std::cout << "Reading AGC Params..." << std::endl;
            
            /* Read AGC Params */
            YAML::Node agc = yaml_node["agc_params"];
            vals.agc_params.enabled = agc["enabled"].as<bool>();
            vals.agc_params.mute_lo = agc["mute_lo"].as<bool>();
            vals.agc_params.mute_hi = agc["mute_hi"].as<bool>();
            vals.agc_params.drive = agc["drive"].as<float>();
            vals.agc_params.thresh = agc["thresh"].as<float>();
            vals.agc_params.release_master = agc["release_master"].as<float>();
            vals.agc_params.release_bass = agc["release_bass"].as<float>();
            vals.agc_params.gate_thresh = agc["gate_thresh"].as<float>();
            vals.agc_params.bass_coupling = agc["bass_coupling"].as<float>();
            vals.agc_params.window_size = agc["window_size"].as<float>();
            vals.agc_params.window_release = agc["window_release"].as<float>();
            vals.agc_params.ratio = agc["ratio"].as<float>();
            vals.agc_params.bass_thresh = agc["bass_thresh"].as<float>();
            vals.agc_params.idle_gain = agc["idle_gain"].as<float>();
            vals.agc_params.attack_master = agc["attack_master"].as<float>();
            vals.agc_params.attack_bass = agc["attack_bass"].as<float>();
            vals.agc_params.bass_knee_type = agc["bass_knee_type"].as<COMPRESSOR_KNEE_TYPE>();
            vals.agc_params.bass_knee_width = agc["bass_knee_width"].as<float>();
            vals.agc_params.master_knee_type = agc["master_knee_type"].as<COMPRESSOR_KNEE_TYPE>();
            vals.agc_params.master_knee_width = agc["master_knee_width"].as<float>();
            vals.agc_params.bass_makeup_gain_mode = agc["bass_makeup_gain_mode"]. as<MAKEUP_GAIN_MODE>();
            vals.agc_params.bass_makeup_gain = agc["bass_makeup_gain"].as<float>();
            vals.agc_params.master_makeup_gain_mode = agc["master_makeup_gain_mode"]. as<MAKEUP_GAIN_MODE>();
            vals.agc_params.master_makeup_gain = agc["master_makeup_gain"].as<float>();
        
            std::cout << "Loaded 2-band AGC settings." << std::endl;
            
            YAML::Node hf_enhance = yaml_node["hf_enhance"];
            vals.enable_hf_enhance = hf_enhance["enabled"].as<bool>();
            
            YAML::Node mb_crossover = yaml_node["multiband_crossover"];
            vals.enable_mb_crossover = mb_crossover["enabled"].as<bool>();
            
            /* Read multiband params */
            
            YAML::Node mb_params = yaml_node["multiband_params"];
            
            vals.multiband_params.enabled = mb_params["enabled"].as<bool>();
            vals.multiband_params.drive = mb_params["drive"].as<float>();
            vals.multiband_params.gate_thresh = mb_params["gate_thresh"].as<float>();
            vals.multiband_params.limiters_enabled = mb_params["limiters_enabled"].as<bool>();
            vals.multiband_params.master_post_gain = mb_params["master_post_gain"].as<float>();
            vals.multiband_params.band1_solo = mb_params["band1_solo"].as<bool>();
            vals.multiband_params.band1_mute = mb_params["band1_mute"].as<bool>();
            vals.multiband_params.band2_solo = mb_params["band2_solo"].as<bool>();
            vals.multiband_params.band2_mute = mb_params["band2_mute"].as<bool>();
            vals.multiband_params.band3_solo = mb_params["band3_solo"].as<bool>();
            vals.multiband_params.band3_mute = mb_params["band3_mute"].as<bool>();
            vals.multiband_params.band4_solo = mb_params["band4_solo"].as<bool>();
            vals.multiband_params.band4_mute = mb_params["band4_mute"].as<bool>();
            vals.multiband_params.band5_solo = mb_params["band5_solo"].as<bool>();
            vals.multiband_params.band5_mute = mb_params["band5_mute"].as<bool>();
            
            vals.multiband_params.band1_comp_lim_offset = mb_params["band1_comp_lim_offset"].as<float>();
            vals.multiband_params.band2_comp_lim_offset = mb_params["band2_comp_lim_offset"].as<float>();
            vals.multiband_params.band3_comp_lim_offset = mb_params["band3_comp_lim_offset"].as<float>();
            vals.multiband_params.band4_comp_lim_offset = mb_params["band4_comp_lim_offset"].as<float>();
            vals.multiband_params.band5_comp_lim_offset = mb_params["band5_comp_lim_offset"].as<float>();
            
            /* Read compressor bands */
            
            YAML::Node compressors = yaml_node["multiband_params"]["compressors"];
            
            vals.multiband_params.band1_compressor_enabled = compressors["band1_compressor_enabled"].as<bool>();
            vals.multiband_params.band2_compressor_enabled = compressors["band2_compressor_enabled"].as<bool>();
            vals.multiband_params.band3_compressor_enabled = compressors["band3_compressor_enabled"].as<bool>();
            vals.multiband_params.band4_compressor_enabled = compressors["band4_compressor_enabled"].as<bool>();
            vals.multiband_params.band5_compressor_enabled = compressors["band5_compressor_enabled"].as<bool>();
            vals.multiband_params.band34_coupling = compressors["band34_coupling"].as<float>();
            vals.multiband_params.band45_coupling = compressors["band45_coupling"].as<float>();
            vals.multiband_params.band32_coupling = compressors["band32_coupling"].as<float>();
            vals.multiband_params.band23_coupling = compressors["band23_coupling"].as<float>();
            vals.multiband_params.band21_coupling = compressors["band21_coupling"].as<float>();
            
            auto comp_bands = compressors["bands"];

            COMPRESSOR_PARAMS comp_params;
            
            for(std::size_t band_num = 0; band_num < comp_bands.size(); band_num++) {
                
                std::cout << "Reading compressor band " << band_num + 1 << " settings..." << std::endl;
                
                YAML::Node band_settings = comp_bands[band_num];
                
                for(YAML::iterator band_settings_it = band_settings.begin(); band_settings_it != band_settings.end(); ++band_settings_it) {
                    std::string key = band_settings_it->first.as<std::string>();
                    YAML::Node value = band_settings_it->second;
                    
                    //std::cout << "Found setting " << key << std::endl;
                    
                    if(!key.compare("band")) {
                        //don't care, just for human readable purposes
                    }
                    else if(!key.compare("thresh")) {
                        comp_params.thresh = value.as<float>();
                    }
                    else if(!key.compare("gate_thresh")) {
                        comp_params.gate_thresh = value.as<float>();
                    }
                    else if(!key.compare("release")) {
                        comp_params.release = value.as<float>();
                    }
                    else if(!key.compare("ratio")) {
                        comp_params.ratio = value.as<float>();
                    }
                    else if(!key.compare("attack")) {
                        comp_params.attack = value.as<float>();
                    }
                    else if(!key.compare("knee_type")) {
                        comp_params.knee_type = value.as<COMPRESSOR_KNEE_TYPE>();
                    }
                    else if(!key.compare("knee_width")) {
                        comp_params.knee_width = value.as<float>();
                    }
                    else if(!key.compare("idle_gain")) {
                        comp_params.idle_gain = value.as<float>();
                    }
                    else if(!key.compare("makeup_gain_mode")) {
                        comp_params.makeup_gain_mode = value.as<MAKEUP_GAIN_MODE>();
                    }
                    else if(!key.compare("makeup_gain")) {
                        comp_params.makeup_gain = value.as<float>();
                    }
                    else {
                        //unknown cfg element in COMPRESSOR params
                        std::cout << "UNKNOWN ELEMENT " << key << " IN COMPRESSOR PARAMS" << std::endl;
                    }
                }
                
                vals.multiband_params.comp_params[band_num] = comp_params;
                std::cout << "Read compressor params for band " << band_num + 1 << std::endl;
                
            }
            
            /* Need to populate each compressor band gate threshold based on upper-level config.  This is probably
              * inefficient and might need to change later.
              */
            vals.multiband_params.comp_params[0].gate_thresh = mb_params["gate_thresh"].as<float>();
            vals.multiband_params.comp_params[1].gate_thresh = mb_params["gate_thresh"].as<float>();
            vals.multiband_params.comp_params[2].gate_thresh = mb_params["gate_thresh"].as<float>();
            vals.multiband_params.comp_params[3].gate_thresh = mb_params["gate_thresh"].as<float>();
            vals.multiband_params.comp_params[4].gate_thresh = mb_params["gate_thresh"].as<float>();
            
            
            /* Read Limiter Bands */
            YAML::Node limiters = yaml_node["multiband_params"]["limiters"];
            
            vals.multiband_params.band1_limiter_enabled = limiters["band1_limiter_enabled"].as<bool>();
            vals.multiband_params.band2_limiter_enabled = limiters["band2_limiter_enabled"].as<bool>();
            vals.multiband_params.band3_limiter_enabled = limiters["band3_limiter_enabled"].as<bool>();
            vals.multiband_params.band4_limiter_enabled = limiters["band4_limiter_enabled"].as<bool>();
            vals.multiband_params.band5_limiter_enabled = limiters["band5_limiter_enabled"].as<bool>();
            
            auto lim_bands = limiters["bands"];
            
            COMPRESSOR_PARAMS lim_params;
            
            for(std::size_t band_num = 0; band_num < lim_bands.size(); band_num++) {
                
                std::cout << "Reading limiter band " << band_num + 1 << " settings..." << std::endl;
                
                YAML::Node band_settings = lim_bands[band_num];
                
                for(YAML::iterator band_settings_it = band_settings.begin(); band_settings_it != band_settings.end(); ++band_settings_it) {
                    std::string key = band_settings_it->first.as<std::string>();
                    YAML::Node value = band_settings_it->second;
                    
                    //std::cout << "Found setting " << key << std::endl;
                    
                    if(!key.compare("band")) {
                        //don't care, just for human readable purposes
                    }
                    else if(!key.compare("thresh")) {
                        lim_params.thresh = value.as<float>();
                    }
                    else if(!key.compare("gate_thresh")) {
                        lim_params.gate_thresh = value.as<float>();
                    }
                    else if(!key.compare("release")) {
                        lim_params.release = value.as<float>();
                    }
                    else if(!key.compare("ratio")) {
                        lim_params.ratio = value.as<float>();
                    }
                    else if(!key.compare("attack")) {
                        lim_params.attack = value.as<float>();
                    }
                    else if(!key.compare("knee_type")) {
                        lim_params.knee_type = value.as<COMPRESSOR_KNEE_TYPE>();
                    }
                    else if(!key.compare("knee_width")) {
                        lim_params.knee_width = value.as<float>();
                    }
                    else if(!key.compare("idle_gain")) {
                        lim_params.idle_gain = value.as<float>();
                    }
                    else if(!key.compare("makeup_gain_mode")) {
                        lim_params.makeup_gain_mode = value.as<MAKEUP_GAIN_MODE>();
                    }
                    else if(!key.compare("makeup_gain")) {
                        lim_params.makeup_gain = value.as<float>();
                    }
                    else {
                        //unknown cfg element in COMPRESSOR params
                        std::cout << "UNKNOWN ELEMENT " << key << " IN LIMITER PARAMS" << std::endl;
                    }
                }
                
                vals.multiband_params.lim_params[band_num] = lim_params;
                std::cout << "Read limiter params for band " << band_num + 1 << std::endl;
            }
            
            /* Finished reading limiter bands, now populate each band by calculating the offset between the
              * respective compressor target as the limiters threshold
              * TODO: move this logic somewhere else?  Need to re-layer the settings read/write.  It's all
              * over the place
              */
            
            //multiband_params.lim_params[0].thresh = multiband_params.comp_params[0].thresh + multiband_params.band1_comp_lim_offset;
            //multiband_params.lim_params[1].thresh = multiband_params.comp_params[1].thresh + multiband_params.band2_comp_lim_offset;
            //multiband_params.lim_params[2].thresh = multiband_params.comp_params[2].thresh + multiband_params.band3_comp_lim_offset;
            //multiband_params.lim_params[3].thresh = multiband_params.comp_params[3].thresh + multiband_params.band4_comp_lim_offset;
            //multiband_params.lim_params[4].thresh = multiband_params.comp_params[4].thresh + multiband_params.band5_comp_lim_offset;
            
            YAML::Node lookahead_limiter_node = yaml_node["lookahead_limiter"];
            for(YAML::iterator ll_settings_it = lookahead_limiter_node.begin(); ll_settings_it != lookahead_limiter_node.end(); ++ll_settings_it) {
                std::string key = ll_settings_it->first.as<std::string>();
                YAML::Node value = ll_settings_it->second;
                
                //std::cout << "Found setting " << key << std::endl;
                
                if(!key.compare("thresh")) {
                    vals.lookahead_limiter_params.thresh = value.as<float>();
                }
                else if(!key.compare("gate_thresh")) {
                    vals.lookahead_limiter_params.gate_thresh = value.as<float>();
                }
                else if(!key.compare("release")) {
                    vals.lookahead_limiter_params.release = value.as<float>();
                }
                else if(!key.compare("ratio")) {
                    vals.lookahead_limiter_params.ratio = value.as<float>();
                }
                else if(!key.compare("attack")) {
                    vals.lookahead_limiter_params.attack = value.as<float>();
                }
                else if(!key.compare("knee_type")) {
                    vals.lookahead_limiter_params.knee_type = value.as<COMPRESSOR_KNEE_TYPE>();
                }
                else if(!key.compare("knee_width")) {
                    vals.lookahead_limiter_params.knee_width = value.as<float>();
                }
                else if(!key.compare("idle_gain")) {
                    vals.lookahead_limiter_params.idle_gain = value.as<float>();
                }
                else if(!key.compare("makeup_gain_mode")) {
                    vals.lookahead_limiter_params.makeup_gain_mode = value.as<MAKEUP_GAIN_MODE>();
                }
                else if(!key.compare("makeup_gain")) {
                    vals.lookahead_limiter_params.makeup_gain = value.as<float>();
                }
                else {
                    //unknown cfg element in COMPRESSOR params
                    std::cout << "UNKNOWN ELEMENT " << key << " IN LOOKAHEAD_LIMITER PARAMS" << std::endl;
                }
            }
            
            YAML::Node clipper_node = yaml_node["clipper"];
            vals.enable_clipper = clipper_node["enabled"].as<bool>();
            vals.clip_level = clipper_node["clip_level"].as<float>();
            
            YAML::Node output_gain_node = yaml_node["output_gain"];
            vals.enable_output_gain = output_gain_node["enabled"].as<bool>();
            float output_gain_L = output_gain_node["L"].as<float>();
            float output_gain_R = output_gain_node["R"].as<float>();
            vals.output_gain = std::make_pair(output_gain_L, output_gain_R);
        }
        
        cfg_file_stream.close();
    }
    catch(const std::exception& ex) {
        std::cerr << "CONFIG FILE READ FAILED: " << ex.what() << std::endl;
        cfg_file_stream.close();
        return false;
    }
    
    return true;
}

bool CoreConfig::save(const std::wstring& file_path) {
    
    std::ofstream cfg_file_stream;

    for (const auto& callback : *changed_callbacks) {
        callback();
    }
    
    try {

        if (!vals.cfg_file_path.compare(std::string())) {
            //config file path is empty
            std::cerr << "Config file path is empty, cannot save." << std::endl;
            return false;
        }

        std::cout << "Writing config to " << vals.cfg_file_path << std::endl;
        
        //std::cout << "Config YAML Dump:\n=================\n" << YAML::Dump(yaml_node).c_str() << std::endl;
        
        cfg_file_stream.open(vals.cfg_file_path.c_str());
        if(cfg_file_stream.fail()) {
            std::cout << "Can't open config file for reasons..." << strerror(errno) << std::endl;
        }
        else {

            std::wstring_convert<std::codecvt_utf8<wchar_t>> converter;

            YAML::Node audio_devices_node = yaml_node["audio_devices"];
            YAML::Node audio_input_devices_node = audio_devices_node["input"];
            
            audio_input_devices_node["device_name"] = converter.to_bytes(vals.audio_device_input.device_name);
            audio_input_devices_node["device_id"] = vals.audio_device_input.device_id;
            audio_input_devices_node["device_uid"] = converter.to_bytes(vals.audio_device_input.device_uid);
            
            YAML::Node audio_output_devices_node = audio_devices_node["output"];
            
            audio_output_devices_node["device_name"] = converter.to_bytes(vals.audio_device_output.device_name);
            audio_output_devices_node["device_id"] = vals.audio_device_output.device_id;
            audio_output_devices_node["device_uid"] = converter.to_bytes(vals.audio_device_output.device_uid);
            
            YAML::Node input_gain_node = yaml_node["input_gain"];
            input_gain_node["enabled"] = vals.enable_input_gain;
            input_gain_node["L"] = vals.input_gain.first;
            input_gain_node["R"] = vals.input_gain.second;
            
            YAML::Node input_level = yaml_node["input_level"];
            input_level["enabled"] = vals.enable_input_level;
            
            YAML::Node stereo_enhance = yaml_node["stereo_enhance"];
            stereo_enhance["enabled"] = vals.enable_stereo_enhance;
            stereo_enhance["drive"] = vals.stereo_enhance_drive;
                        
            /* Read AGC Params */
            YAML::Node agc = yaml_node["agc_params"];
            agc["enabled"] = vals.agc_params.enabled;
            agc["mute_lo"] = vals.agc_params.mute_lo;
            agc["mute_hi"] = vals.agc_params.mute_hi;
            agc["drive"] = vals.agc_params.drive;
            agc["thresh"] = vals.agc_params.thresh;
            agc["release_master"] = vals.agc_params.release_master;
            agc["release_bass"] = vals.agc_params.release_bass;
            agc["gate_thresh"] = vals.agc_params.gate_thresh;
            agc["bass_coupling"] = vals.agc_params.bass_coupling;
            agc["window_size"] = vals.agc_params.window_size;
            agc["window_release"] = vals.agc_params.window_release;
            agc["ratio"] = vals.agc_params.ratio;
            agc["bass_thresh"] = vals.agc_params.bass_thresh;
            agc["idle_gain"] = vals.agc_params.idle_gain;
            agc["attack_master"] = vals.agc_params.attack_master;
            agc["attack_bass"] = vals.agc_params.attack_bass;
            agc["bass_knee_type"] = vals.agc_params.bass_knee_type;
            agc["bass_knee_width"] = vals.agc_params.bass_knee_width;
            agc["master_knee_type"] = vals.agc_params.master_knee_type;
            agc["master_knee_width"] = vals.agc_params.master_knee_width;
            agc["bass_makeup_gain_mode"] = vals.agc_params.bass_makeup_gain_mode;
            agc["bass_makeup_gain"] = vals.agc_params.bass_makeup_gain;
            agc["master_makeup_gain_mode"] = vals.agc_params.master_makeup_gain_mode;
            agc["master_makeup_gain"] = vals.agc_params.master_makeup_gain;
        
            std::cout << "Saved 2-band AGC settings." << std::endl;
            
            YAML::Node hf_enhance = yaml_node["hf_enhance"];
            hf_enhance["enabled"] = vals.enable_hf_enhance;
            
            YAML::Node mb_crossover = yaml_node["multiband_crossover"];
            mb_crossover["enabled"] = vals.enable_mb_crossover;
            
            /* Write multiband params */
            
            YAML::Node multiband_params_node = yaml_node["multiband_params"];
            
            multiband_params_node["enabled"] = vals.multiband_params.enabled;
            multiband_params_node["drive"] = vals.multiband_params.drive;
            multiband_params_node["gate_thresh"] = vals.multiband_params.gate_thresh;
            multiband_params_node["limiters_enabled"] = vals.multiband_params.limiters_enabled;
            multiband_params_node["master_post_gain"] = vals.multiband_params.master_post_gain;
            
            multiband_params_node["band1_solo"] = vals.multiband_params.band1_solo;
            multiband_params_node["band1_mute"] = vals.multiband_params.band1_mute;
            multiband_params_node["band2_solo"] = vals.multiband_params.band2_solo;
            multiband_params_node["band2_mute"] = vals.multiband_params.band2_mute;
            multiband_params_node["band3_solo"] = vals.multiband_params.band3_solo;
            multiband_params_node["band3_mute"] = vals.multiband_params.band3_mute;
            multiband_params_node["band4_solo"] = vals.multiband_params.band4_solo;
            multiband_params_node["band4_mute"] = vals.multiband_params.band4_mute;
            multiband_params_node["band5_solo"] = vals.multiband_params.band5_solo;
            multiband_params_node["band5_mute"] = vals.multiband_params.band5_mute;
            
            multiband_params_node["band1_comp_lim_offset"] = vals.multiband_params.band1_comp_lim_offset;
            multiband_params_node["band2_comp_lim_offset"] = vals.multiband_params.band2_comp_lim_offset;
            multiband_params_node["band3_comp_lim_offset"] = vals.multiband_params.band3_comp_lim_offset;
            multiband_params_node["band4_comp_lim_offset"] = vals.multiband_params.band4_comp_lim_offset;
            multiband_params_node["band5_comp_lim_offset"] = vals.multiband_params.band5_comp_lim_offset;
            
            YAML::Node compressors_node = multiband_params_node["compressors"];
            compressors_node["band1_compressor_enabled"] = vals.multiband_params.band1_compressor_enabled;
            compressors_node["band2_compressor_enabled"] = vals.multiband_params.band2_compressor_enabled;
            compressors_node["band3_compressor_enabled"] = vals.multiband_params.band3_compressor_enabled;
            compressors_node["band4_compressor_enabled"] = vals.multiband_params.band4_compressor_enabled;
            compressors_node["band5_compressor_enabled"] = vals.multiband_params.band5_compressor_enabled;
            compressors_node["band34_coupling"] = vals.multiband_params.band34_coupling;
            compressors_node["band45_coupling"] = vals.multiband_params.band45_coupling;
            compressors_node["band32_coupling"] = vals.multiband_params.band32_coupling;
            compressors_node["band23_coupling"] = vals.multiband_params.band23_coupling;
            compressors_node["band21_coupling"] = vals.multiband_params.band21_coupling;
            
            YAML::Node comp_bands = compressors_node["bands"];
            
            /* Write compressor bands */
            
            for(std::size_t band = 0; band < 5; band++) {
                YAML::Node band_settings;
                band_settings["band"] = band + 1;
                band_settings["thresh"] = vals.multiband_params.comp_params[band].thresh;
                band_settings["gate_thresh"] = vals.multiband_params.comp_params[band].gate_thresh;
                band_settings["release"] = vals.multiband_params.comp_params[band].release;
                band_settings["ratio"] = vals.multiband_params.comp_params[band].ratio;
                band_settings["attack"] = vals.multiband_params.comp_params[band].attack;
                band_settings["knee_type"] = vals.multiband_params.comp_params[band].knee_type;
                band_settings["knee_width"] = vals.multiband_params.comp_params[band].knee_width;
                band_settings["idle_gain"] = vals.multiband_params.comp_params[band].idle_gain;
                band_settings["makeup_gain_mode"] = vals.multiband_params.comp_params[band].makeup_gain_mode;
                band_settings["makeup_gain"] = vals.multiband_params.comp_params[band].makeup_gain;
                comp_bands[band] = band_settings;
            }
            
            YAML::Node limiters_node = multiband_params_node["limiters"];
            limiters_node["band1_limiter_enabled"] = vals.multiband_params.band1_limiter_enabled;
            limiters_node["band2_limiter_enabled"] = vals.multiband_params.band2_limiter_enabled;
            limiters_node["band3_limiter_enabled"] = vals.multiband_params.band3_limiter_enabled;
            limiters_node["band4_limiter_enabled"] = vals.multiband_params.band4_limiter_enabled;
            limiters_node["band5_limiter_enabled"] = vals.multiband_params.band5_limiter_enabled;
            
            YAML::Node lim_bands = limiters_node["bands"];
            
            /* Write limiter bands */
            
            for(std::size_t band = 0; band < 5; band++) {
                YAML::Node band_settings;
                band_settings["band"] = band + 1;
                band_settings["thresh"] = vals.multiband_params.lim_params[band].thresh;
                band_settings["gate_thresh"] = vals.multiband_params.lim_params[band].gate_thresh;
                band_settings["release"] = vals.multiband_params.lim_params[band].release;
                band_settings["ratio"] = vals.multiband_params.lim_params[band].ratio;
                band_settings["attack"] = vals.multiband_params.lim_params[band].attack;
                band_settings["knee_type"] = vals.multiband_params.lim_params[band].knee_type;
                band_settings["knee_width"] = vals.multiband_params.lim_params[band].knee_width;
                band_settings["idle_gain"] = vals.multiband_params.lim_params[band].idle_gain;
                band_settings["makeup_gain_mode"] = vals.multiband_params.lim_params[band].makeup_gain_mode;
                band_settings["makeup_gain"] = vals.multiband_params.lim_params[band].makeup_gain;
                lim_bands[band] = band_settings;
            }
            
            YAML::Node lookahead_limiter_settings = yaml_node["lookahead_limiter"];
            lookahead_limiter_settings["thresh"] = vals.lookahead_limiter_params.thresh;
            lookahead_limiter_settings["gate_thresh"] = vals.lookahead_limiter_params.gate_thresh;
            lookahead_limiter_settings["release"] = vals.lookahead_limiter_params.release;
            lookahead_limiter_settings["ratio"] = vals.lookahead_limiter_params.ratio;
            lookahead_limiter_settings["attack"] = vals.lookahead_limiter_params.attack;
            lookahead_limiter_settings["knee_type"] = vals.lookahead_limiter_params.knee_type;
            lookahead_limiter_settings["knee_width"] = vals.lookahead_limiter_params.knee_width;
            lookahead_limiter_settings["idle_gain"] = vals.lookahead_limiter_params.idle_gain;
            lookahead_limiter_settings["makeup_gain_mode"] = vals.lookahead_limiter_params.makeup_gain_mode;
            lookahead_limiter_settings["makeup_gain"] = vals.lookahead_limiter_params.makeup_gain;
            
            YAML::Node clipper_node = yaml_node["clipper"];
            clipper_node["enabled"] = vals.enable_clipper;
            clipper_node["clip_level"] = vals.clip_level;
            
            YAML::Node output_gain_node = yaml_node["output_gain"];
            output_gain_node["enabled"] = vals.enable_output_gain;
            output_gain_node["L"] = vals.output_gain.first;
            output_gain_node["R"] = vals.output_gain.second;
            
            YAML::Emitter emitter(cfg_file_stream);
            emitter << yaml_node;
        }
        cfg_file_stream.close();
    }
    catch(const std::exception& ex) {
        std::cout << "CONFIG FILE WRITE FAILED: " << ex.what() << std::endl;
        cfg_file_stream.close();
        return false;
    }
    
    return true;
}

void CoreConfig::set(const CORE_CONFIG_VALS& _vals) {
    vals = _vals;
    save();
}

void CoreConfig::get(CORE_CONFIG_VALS& _vals) {
    _vals = vals;
}



} /* fmsmoov */




/*  This was pulled from the AGCControlsView source file.
 *  just parking it here in case these are good settings.
AGC_PARAMS factory_agc_params = {
    .enabled = true,
    .mute_lo = false,
    .mute_hi = false,
    .drive = -40.0,
    .release_master = 0.542,
    .release_bass = 0.542,
    .gate_thresh = -35.0,
    .bass_coupling = 0.3,
    .window_size = -3.0,
    .window_release = 60,
    .ratio = 200.0,
    .bass_thresh = 0.0,
    .idle_gain = 0.0,
    .attack_master = 8.685,
    .attack_bass = 8.685,
    .post_gain = 17.0
};
*/
