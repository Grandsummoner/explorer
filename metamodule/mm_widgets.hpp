#pragma once
// MetaModule-only widget substitutes for Explorer.
//
// Only included when building with -DMETAMODULE (see CMakeLists.txt in this
// folder). The VCV Rack build never sees this file.
//
// MetaModule draws Param/Jack/Light widgets itself (no NanoVG), so Explorer's
// hand-drawn widgets can't render there. Each class below keeps the SAME NAME
// and the SAME public fields the construction code in Explorer.cpp already
// sets, but uses the pattern proven on hardware by skyline-mm and the Spaces
// Command, Intel and Stellar ports: bundled-SVG jacks, plain VCVButton with a
// separate light child, and bundled-SVG knob.
//
// Known differences on device (the DSP is identical):
//  - STEREO / FREEZE / SHIMMER are round buttons with a light (blue / red /
//    yellow) instead of squares that fill navy / maroon / brass when lit.
//  - Knobs are bundled SvgKnob art at the original 5.6 mm size (dark body, light pointer).
//  - The "Delay Range" setting in appendContextMenu() is left untouched: the
//    MetaModule SDK shows a ported module's menu items under the module's
//    "Options" entry, so it should work on device (not yet tested there).
#include "plugin.hpp"

using namespace rack::componentlibrary;

struct StellarKnob : app::SvgKnob {
	StellarKnob() {
		minAngle = -0.8f * (float) M_PI;
		maxAngle = 0.8f * (float) M_PI;
		setSvg(APP->window->loadSvg(asset::plugin(pluginInstance, "res/ExplorerKnob.svg")));
	}
};

struct ExplorerPort : app::SvgPort {
	ExplorerPort() {
		setSvg(APP->window->loadSvg(asset::plugin(pluginInstance, "res/ExplorerJack.svg")));
	}
};
#define PJ301MPort ExplorerPort

struct StellarButton : VCVButton {
	Module* mod = nullptr;
	int lightId = -1;
	NVGcolor litColor{};    // ignored on MetaModule (light colour is chosen per button)
	NVGcolor unlitColor{};  // ignored on MetaModule
};

// Pulled into ExplorerWidget (see Explorer.cpp): hands the button to the stock
// addParam(), then adds its light as a separate child at the button centre.
#define MM_WIDGET_ADDPARAM_OVERLOADS \
    using ModuleWidget::addParam; \
    void addParam(StellarButton* b) { \
        ModuleWidget::addParam(static_cast<app::SvgSwitch*>(b)); \
        if (b->lightId < 0) return; \
        Vec c = b->box.pos.plus(b->box.size.div(2.f)); \
        if (b->lightId == Explorer::FREEZE_LIGHT) \
            addChild(createLightCentered<MediumSimpleLight<RedLight>>(c, b->mod, b->lightId)); \
        else if (b->lightId == Explorer::SHIMMER_LIGHT) \
            addChild(createLightCentered<MediumSimpleLight<YellowLight>>(c, b->mod, b->lightId)); \
        else \
            addChild(createLightCentered<MediumSimpleLight<BlueLight>>(c, b->mod, b->lightId)); \
    }
