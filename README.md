# Tympanum

Beta physical-modelling instrument for AU and VST3, built with JUCE 8 and Faust.

This identity build retains Organum's sound engine and controls. Tympanum's percussion models will be introduced in subsequent builds.

## Install or update

Run in Terminal:

```sh
curl -fsSL https://raw.githubusercontent.com/enemy-alias/tympanum/main/install.sh | bash
```

The installer downloads the newest release, installs Tympanum's AU and VST3 bundles for the current user, and validates the AU. It replaces only earlier Tympanum bundles.

- AU: `~/Library/Audio/Plug-Ins/Components/Tympanum.component`.
- VST3: `~/Library/Audio/Plug-Ins/VST3/Tympanum.vst3`.
- Saved presets: `~/Library/Audio/Presets/inter_mission/Tympanum/<name>.hyalo`, shown under *Servata*.

## Build

GitHub Actions builds universal Apple silicon and Intel binaries on `macos-15-intel`, runs the engine render test and AU validation, and publishes `TYMPANUM-AU.zip` and `TYMPANUM-VST3.zip` under the `latest` release.

Developer ID signing and notarisation are conditional on the existing Apple Developer secrets. Builds without those secrets use ad-hoc signing.

- `dsp/hyalophone.dsp`: inherited voice engine, retained for this identity build.
- `dsp/fx.dsp`: inherited shared effects.
- `Source/`: processor, editor, mechanisms, and Faust integration.
- `Resources/fonts/`: prepared Grenze and Grenze Gotisch fonts and their licences.

## Sources of musical data

- Kircher, *Musurgia universalis* (Rome, 1650), book 8, Arca musarithmica, Syntagma I, Pinax I and II: the tables in `Source/Kircher.h` were converted from the transcription in Andrew A. Cashner's *arca* (https://github.com/andrewacashner/kircher). Copyright (c) 2022 Andrew A. Cashner. Redistribution and use in source and binary forms, with or without modification, are permitted provided that the copyright notice, this list of conditions and the following disclaimer are retained; neither the name of the author nor the names of contributors may be used to endorse or promote products derived from this software without specific prior written permission. THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES ARE DISCLAIMED.
- *Musikalisches Würfelspiel*, K.516f (N. Simrock, Bonn): the 176 measures and the dice table in `Source/Wurfel.h` were converted from the ABC transcription in *mdg2abc* by Justine Leon A. Uro (https://github.com/justineuro/mdg2abc), licensed under CC BY 4.0 (https://creativecommons.org/licenses/by/4.0/).
- ISO 226:2003 equal-loudness parameters (Equal loudness setting).


Fonts: Grenze and Grenze Gotisch by Omnibus-Type, SIL Open Font License 1.1 (Resources/fonts). Weights fixed and lining figures set as default with fontTools.

