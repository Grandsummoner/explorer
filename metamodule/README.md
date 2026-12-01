# Explorer for MetaModule

Separate build of the same source (`../src`) as a 4ms MetaModule plugin.
The VCV Rack build (`Makefile`, `.github/workflows/release.yml`) is unchanged.

## Build in CI
Push to GitHub: `.github/workflows/metamodule.yml` builds it and uploads
`Explorer-vX.Y.Z.mmplugin` as an artifact (tag a `v*` release to attach it to the
release). Put the `.mmplugin` in a `metamodule-plugins` folder on the MetaModule's
SD card or USB drive.

## Build locally
Needs cmake >= 3.22, ninja, and `arm-none-eabi-gcc` 12.2/12.3/15.3.

    git clone --recursive https://github.com/4ms/metamodule-plugin-sdk ../metamodule-plugin-sdk
    cmake -S metamodule -B build -G Ninja \
      -DMETAMODULE_SDK_DIR=$(pwd)/../metamodule-plugin-sdk \
      -DINSTALL_DIR=$(pwd)/metamodule-plugins
    cmake --build build

## What differs from the Rack version
Only widgets (see `mm_widgets.hpp`); the module/DSP code is shared. MetaModule draws
knobs/buttons/lights itself, so the custom NanoVG widgets are swapped for ones built
the same way as skyline-mm (proven on hardware): jacks are `app::SvgPort` using a
bundled SVG (`svg/ExplorerJack.svg`, pre-rendered at device pixel size (mm x 1.868) to `assets/ExplorerJack.png`),
buttons are `VCVButton` with a separate light, knobs are `SvgKnob` with bundled art (original size, dark body).

Differences on device: STEREO / FREEZE / SHIMMER are round buttons with a light
(blue / red / yellow) instead of squares that fill when lit; knobs are bundled art at the
original 5.6 mm size. The "Delay Range" setting stays in `appendContextMenu()` unchanged; the SDK shows
a ported module's menu items under the module's "Options" entry on the device. The panel PNG in `assets/` is rendered from
`res/Explorer.svg` at 240px height (re-render if you change the panel). Only
`plugin.cpp`, `Explorer.cpp` and `cloud_delay.cpp` are built, same as the Rack Makefile.
