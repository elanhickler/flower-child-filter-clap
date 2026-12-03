#pragma once
#include <cmrc/cmrc.hpp>
#include <cstring>
CMRC_DECLARE(flower_child_artwork);
namespace FlowerChildArtwork {
inline auto backround_2x_png_file=cmrc::flower_child_artwork::get_filesystem().open("resources/legacy/backround_2x.png");
inline const char* backround_2x_png=backround_2x_png_file.begin();
inline const int backround_2x_pngSize=(int)backround_2x_png_file.size();
inline auto btn_left_trigger_always_64x44_2x_png_file=cmrc::flower_child_artwork::get_filesystem().open("resources/legacy/btn_left_trigger_always_64x44_2x.png");
inline const char* btn_left_trigger_always_64x44_2x_png=btn_left_trigger_always_64x44_2x_png_file.begin();
inline const int btn_left_trigger_always_64x44_2x_pngSize=(int)btn_left_trigger_always_64x44_2x_png_file.size();
inline auto btn_left_trigger_legato_64x22_2x_png_file=cmrc::flower_child_artwork::get_filesystem().open("resources/legacy/btn_left_trigger_legato_64x22_2x.png");
inline const char* btn_left_trigger_legato_64x22_2x_png=btn_left_trigger_legato_64x22_2x_png_file.begin();
inline const int btn_left_trigger_legato_64x22_2x_pngSize=(int)btn_left_trigger_legato_64x22_2x_png_file.size();
inline auto btn_mono_disabled_2x_png_file=cmrc::flower_child_artwork::get_filesystem().open("resources/legacy/btn_mono_disabled_2x.png");
inline const char* btn_mono_disabled_2x_png=btn_mono_disabled_2x_png_file.begin();
inline const int btn_mono_disabled_2x_pngSize=(int)btn_mono_disabled_2x_png_file.size();
inline auto btn_mono_enabled_1_2x_png_file=cmrc::flower_child_artwork::get_filesystem().open("resources/legacy/btn_mono_enabled_1_2x.png");
inline const char* btn_mono_enabled_1_2x_png=btn_mono_enabled_1_2x_png_file.begin();
inline const int btn_mono_enabled_1_2x_pngSize=(int)btn_mono_enabled_1_2x_png_file.size();
inline auto btn_right_trigger_always_64x22_2x_png_file=cmrc::flower_child_artwork::get_filesystem().open("resources/legacy/btn_right_trigger_always_64x22_2x.png");
inline const char* btn_right_trigger_always_64x22_2x_png=btn_right_trigger_always_64x22_2x_png_file.begin();
inline const int btn_right_trigger_always_64x22_2x_pngSize=(int)btn_right_trigger_always_64x22_2x_png_file.size();
inline auto btn_right_trigger_legato_64x22_2x_png_file=cmrc::flower_child_artwork::get_filesystem().open("resources/legacy/btn_right_trigger_legato_64x22_2x.png");
inline const char* btn_right_trigger_legato_64x22_2x_png=btn_right_trigger_legato_64x22_2x_png_file.begin();
inline const int btn_right_trigger_legato_64x22_2x_pngSize=(int)btn_right_trigger_legato_64x22_2x_png_file.size();
inline auto btn_stereo_disabled_2x_png_file=cmrc::flower_child_artwork::get_filesystem().open("resources/legacy/btn_stereo_disabled_2x.png");
inline const char* btn_stereo_disabled_2x_png=btn_stereo_disabled_2x_png_file.begin();
inline const int btn_stereo_disabled_2x_pngSize=(int)btn_stereo_disabled_2x_png_file.size();
inline auto btn_stereo_enabled_2x_png_file=cmrc::flower_child_artwork::get_filesystem().open("resources/legacy/btn_stereo_enabled_2x.png");
inline const char* btn_stereo_enabled_2x_png=btn_stereo_enabled_2x_png_file.begin();
inline const int btn_stereo_enabled_2x_pngSize=(int)btn_stereo_enabled_2x_png_file.size();
inline auto button_donate_png_file=cmrc::flower_child_artwork::get_filesystem().open("resources/legacy/button_donate.png");
inline const char* button_donate_png=button_donate_png_file.begin();
inline const int button_donate_pngSize=(int)button_donate_png_file.size();
inline auto drag_window_svg_file=cmrc::flower_child_artwork::get_filesystem().open("resources/legacy/drag_window.svg");
inline const char* drag_window_svg=drag_window_svg_file.begin();
inline const int drag_window_svgSize=(int)drag_window_svg_file.size();
inline auto ef_adsr_section_2x_png_file=cmrc::flower_child_artwork::get_filesystem().open("resources/legacy/ef_adsr_section_2x.png");
inline const char* ef_adsr_section_2x_png=ef_adsr_section_2x_png_file.begin();
inline const int ef_adsr_section_2x_pngSize=(int)ef_adsr_section_2x_png_file.size();
inline auto factory_icon_svg_file=cmrc::flower_child_artwork::get_filesystem().open("resources/legacy/factory_icon.svg");
inline const char* factory_icon_svg=factory_icon_svg_file.begin();
inline const int factory_icon_svgSize=(int)factory_icon_svg_file.size();
inline auto fcf_modes_buttons_png_file=cmrc::flower_child_artwork::get_filesystem().open("resources/legacy/fcf_modes_buttons.png");
inline const char* fcf_modes_buttons_png=fcf_modes_buttons_png_file.begin();
inline const int fcf_modes_buttons_pngSize=(int)fcf_modes_buttons_png_file.size();
inline auto knob_big_png_file=cmrc::flower_child_artwork::get_filesystem().open("resources/legacy/knob_big.png");
inline const char* knob_big_png=knob_big_png_file.begin();
inline const int knob_big_pngSize=(int)knob_big_png_file.size();
inline auto knob_big_ringpointer_svg_file=cmrc::flower_child_artwork::get_filesystem().open("resources/legacy/knob_big_ringpointer.svg");
inline const char* knob_big_ringpointer_svg=knob_big_ringpointer_svg_file.begin();
inline const int knob_big_ringpointer_svgSize=(int)knob_big_ringpointer_svg_file.size();
inline auto knob_curve_svg_file=cmrc::flower_child_artwork::get_filesystem().open("resources/legacy/knob_curve.svg");
inline const char* knob_curve_svg=knob_curve_svg_file.begin();
inline const int knob_curve_svgSize=(int)knob_curve_svg_file.size();
inline auto knob_send_svg_file=cmrc::flower_child_artwork::get_filesystem().open("resources/legacy/knob_send.svg");
inline const char* knob_send_svg=knob_send_svg_file.begin();
inline const int knob_send_svgSize=(int)knob_send_svg_file.size();
inline auto knob_small_png_file=cmrc::flower_child_artwork::get_filesystem().open("resources/legacy/knob_small.png");
inline const char* knob_small_png=knob_small_png_file.begin();
inline const int knob_small_pngSize=(int)knob_small_png_file.size();
inline auto knob_small_ringpointer_svg_file=cmrc::flower_child_artwork::get_filesystem().open("resources/legacy/knob_small_ringpointer.svg");
inline const char* knob_small_ringpointer_svg=knob_small_ringpointer_svg_file.begin();
inline const int knob_small_ringpointer_svgSize=(int)knob_small_ringpointer_svg_file.size();
inline auto load_icon_svg_file=cmrc::flower_child_artwork::get_filesystem().open("resources/legacy/load_icon.svg");
inline const char* load_icon_svg=load_icon_svg_file.begin();
inline const int load_icon_svgSize=(int)load_icon_svg_file.size();
inline auto logo_svg_file=cmrc::flower_child_artwork::get_filesystem().open("resources/legacy/logo.svg");
inline const char* logo_svg=logo_svg_file.begin();
inline const int logo_svgSize=(int)logo_svg_file.size();
inline auto RobotoBold_ttf_file=cmrc::flower_child_artwork::get_filesystem().open("resources/legacy/RobotoBold.ttf");
inline const char* RobotoBold_ttf=RobotoBold_ttf_file.begin();
inline const int RobotoBold_ttfSize=(int)RobotoBold_ttf_file.size();
inline auto RobotoRegular_ttf_file=cmrc::flower_child_artwork::get_filesystem().open("resources/legacy/RobotoRegular.ttf");
inline const char* RobotoRegular_ttf=RobotoRegular_ttf_file.begin();
inline const int RobotoRegular_ttfSize=(int)RobotoRegular_ttf_file.size();
inline auto save_icon_svg_file=cmrc::flower_child_artwork::get_filesystem().open("resources/legacy/save_icon.svg");
inline const char* save_icon_svg=save_icon_svg_file.begin();
inline const int save_icon_svgSize=(int)save_icon_svg_file.size();
inline auto ShareTechMonoRegular_ttf_file=cmrc::flower_child_artwork::get_filesystem().open("resources/legacy/ShareTechMonoRegular.ttf");
inline const char* ShareTechMonoRegular_ttf=ShareTechMonoRegular_ttf_file.begin();
inline const int ShareTechMonoRegular_ttfSize=(int)ShareTechMonoRegular_ttf_file.size();
inline auto TekoLight_ttf_file=cmrc::flower_child_artwork::get_filesystem().open("resources/legacy/TekoLight.ttf");
inline const char* TekoLight_ttf=TekoLight_ttf_file.begin();
inline const int TekoLight_ttfSize=(int)TekoLight_ttf_file.size();
inline auto TekoMedium_ttf_file=cmrc::flower_child_artwork::get_filesystem().open("resources/legacy/TekoMedium.ttf");
inline const char* TekoMedium_ttf=TekoMedium_ttf_file.begin();
inline const int TekoMedium_ttfSize=(int)TekoMedium_ttf_file.size();
inline auto user_icon_svg_file=cmrc::flower_child_artwork::get_filesystem().open("resources/legacy/user_icon.svg");
inline const char* user_icon_svg=user_icon_svg_file.begin();
inline const int user_icon_svgSize=(int)user_icon_svg_file.size();
inline auto valuebox_bottom_png_file=cmrc::flower_child_artwork::get_filesystem().open("resources/legacy/valuebox_bottom.png");
inline const char* valuebox_bottom_png=valuebox_bottom_png_file.begin();
inline const int valuebox_bottom_pngSize=(int)valuebox_bottom_png_file.size();
inline auto CleanStart_json_file=cmrc::flower_child_artwork::get_filesystem().open("resources/presets/Clean Start.json");
inline const char* CleanStart_json=CleanStart_json_file.begin();
inline const int CleanStart_jsonSize=(int)CleanStart_json_file.size();
inline auto EnvelopeSweep_json_file=cmrc::flower_child_artwork::get_filesystem().open("resources/presets/Envelope Sweep.json");
inline const char* EnvelopeSweep_json=EnvelopeSweep_json_file.begin();
inline const int EnvelopeSweep_jsonSize=(int)EnvelopeSweep_json_file.size();
inline auto HumanVoice_json_file=cmrc::flower_child_artwork::get_filesystem().open("resources/presets/Human Voice.json");
inline const char* HumanVoice_json=HumanVoice_json_file.begin();
inline const int HumanVoice_jsonSize=(int)HumanVoice_json_file.size();
inline auto SuperLoveBass_json_file=cmrc::flower_child_artwork::get_filesystem().open("resources/presets/SuperLove Bass.json");
inline const char* SuperLoveBass_json=SuperLoveBass_json_file.begin();
inline const int SuperLoveBass_jsonSize=(int)SuperLoveBass_json_file.size();
inline auto TriangleGrowl_json_file=cmrc::flower_child_artwork::get_filesystem().open("resources/presets/Triangle Growl.json");
inline const char* TriangleGrowl_json=TriangleGrowl_json_file.begin();
inline const int TriangleGrowl_jsonSize=(int)TriangleGrowl_json_file.size();
inline auto YellowjacketBite_json_file=cmrc::flower_child_artwork::get_filesystem().open("resources/presets/Yellowjacket Bite.json");
inline const char* YellowjacketBite_json=YellowjacketBite_json_file.begin();
inline const int YellowjacketBite_jsonSize=(int)YellowjacketBite_json_file.size();
inline const char* getNamedResource(const char* name,int& size) {
if(std::strcmp(name,"CleanStart_json")==0){size=CleanStart_jsonSize;return CleanStart_json;}
if(std::strcmp(name,"EnvelopeSweep_json")==0){size=EnvelopeSweep_jsonSize;return EnvelopeSweep_json;}
if(std::strcmp(name,"HumanVoice_json")==0){size=HumanVoice_jsonSize;return HumanVoice_json;}
if(std::strcmp(name,"SuperLoveBass_json")==0){size=SuperLoveBass_jsonSize;return SuperLoveBass_json;}
if(std::strcmp(name,"TriangleGrowl_json")==0){size=TriangleGrowl_jsonSize;return TriangleGrowl_json;}
if(std::strcmp(name,"YellowjacketBite_json")==0){size=YellowjacketBite_jsonSize;return YellowjacketBite_json;}
size=0;return nullptr;}
}
