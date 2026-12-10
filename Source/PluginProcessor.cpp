#include "PluginProcessor.h"
#include "Wurfel.h"
#include "PluginEditor.h"
#include <juce_dsp/juce_dsp.h>

//==============================================================================
const std::vector<ParamDef>& HyaloProcessor::paramDefs()
{
    static const std::vector<ParamDef> defs = {
        { "pressure",   "Pressure",           "Pressure",             0.0f,  1.0f,  0.65f, -1.0f,  "",   false },
        { "moisture",   "Moisture-Slip",      "Moisture / Slip",      0.0f,  1.0f,  0.25f, -1.0f,  "",   false },
        { "grit",       "Friction Grit-Slip", "Friction Grit / Slip", 0.0f,  1.0f,  0.5f,  -1.0f,  "",   false },
        { "bowspeed",   "Bow Speed",          "Bow Speed",            0.0f,  1.0f,  0.5f,  -1.0f,  "",   false },
        { "morph",      "Material Morph",     "Material Morph",       0.0f,  3.0f,  0.0f,  -1.0f,  "",   false },
        { "thickness",  "Glass Thickness",    "Glass Thickness",      0.0f,  1.0f,  0.4f,  -1.0f,  "",   false },
        { "stiffness",  "Membrane Stiffness", "Membrane Stiffness",   0.0f,  1.0f,  0.5f,  -1.0f,  "",   false },
        { "drift",      "Clockwork Drift",    "Clockwork Drift",      0.0f,  1.0f,  0.35f, -1.0f,  "",   false },
        { "driftrate",  "Drift Rate",         "Drift Rate",           0.02f, 4.0f,  0.5f,   0.5f,  "Hz", false },
        { "resonance",  "Resonance-Feedback", "Resonance / Feedback", 0.0f,  0.98f, 0.6f,  -1.0f,  "",   false },
        { "attack",     "Attack",             "Attack",               0.001f,4.0f,  0.08f,  0.3f,  "s",  false },
        { "release",    "Release",            "Release",              0.01f, 8.0f,  1.2f,   1.0f,  "s",  false },
        { "case",       "Case Resonance",     "Case",                 0.0f,  1.0f,  0.5f,  -1.0f,  "",   false },
        { "bray",       "Bray Buzz",          "Bray",                 0.0f,  1.0f,  0.35f, -1.0f,  "",   false },
        { "chladni",    "Chladni Modes",      "Chladni",              0.0f,  1.0f,  0.0f,  -1.0f,  "",   false },
        { "laybell",    "Bell Layer",         "Bell Layer",           0.0f,  1.0f,  0.0f,  -1.0f,  "",   false },
        { "laymemb",    "Membrane Layer",     "Membrane Layer",       0.0f,  1.0f,  0.0f,  -1.0f,  "",   false },
        { "layrod",     "Rod Layer",          "Rod Layer",            0.0f,  1.0f,  0.0f,  -1.0f,  "",   false },
        { "laytongue",  "Tongue Layer",       "Tongue Layer",         0.0f,  1.0f,  0.0f,  -1.0f,  "",   false },
        { "chexp",      "Chladni Exponent",   "Chladni Exponent",     1.4f,  2.4f,  1.9f,  -1.0f,  "",   false },
        { "vowel",      "Vowel",              "Vowel",               -1.0f,  1.0f,  0.0f,  -1.0f,  "",   false },
        { "swell",      "Swell Ratio",        "Overtone",             2.0f, 16.0f,  5.0f,  -1.0f,  "",   false },
        { "overlvl",    "Overtone Level",     "Overtone Level",       0.0f,  4.0f,  1.0f,  -1.0f,  "",   false },
        { "dronelvl",   "",                   "Drone",                0.0f,  1.0f,  0.0f,  -1.0f,  "",   false },
        { "dronenote",  "",                   "Drone Note",           0.0f, 11.0f,  0.0f,  -1.0f,  "",   false },
        { "droneoct",   "",                   "Drone Octave",         1.0f,  4.0f,  2.0f,  -1.0f,  "",   false },
        { "dronefifth", "",                   "Drone Fifth",          0.0f,  1.0f,  0.0f,  -1.0f,  "",   false },
        { "dronewidth", "",                   "Drone Width",          0.0f,  1.0f,  0.5f,  -1.0f,  "",   false },
        { "dronedepth", "",                   "Drone Depth",          0.0f,  1.0f,  0.0f,  -1.0f,  "",   false },
        { "glasslvl",   "Glass Level",        "Glass Level",          0.0f,  1.0f,  1.0f,  -1.0f,  "",   false },
        { "jacklvl",    "Jack Level",         "Jacks",                0.0f,  1.0f,  0.0f,  -1.0f,  "",   false },
        { "pluckpos",   "Pluck Position",     "Pluck Position",       0.04f, 0.5f,  0.13f, -1.0f,  "",   false },
        { "quill",      "Quill Hardness",     "Quill",                0.0f,  1.0f,  0.6f,  -1.0f,  "",   false },
        { "buff",       "Buff Stop",          "Buff Stop",            0.0f,  1.0f,  0.0f,  -1.0f,  "",   false },
        { "comblvl",    "Comb Level",         "Comb",                 0.0f,  1.0f,  0.0f,  -1.0f,  "",   false },
        { "tinehard",   "Tine Hardness",      "Tine Hardness",        0.0f,  1.0f,  0.5f,  -1.0f,  "",   false },
        { "tinedecay",  "Tine Decay",         "Tine Decay",           0.3f, 10.0f,  3.0f,   2.0f,  "s",  false },
        { "pipelvl",    "Pipe Level",         "Pipes",                0.0f,  1.0f,  0.0f,  -1.0f,  "",   false },
        { "pipereg",    "Pipe Register",      "Pipe Register",        0.0f,  2.0f,  1.0f,  -1.0f,  "",   false },
        { "pipeflue",   "Pipe Flue",          "Pipe Flue",            0.0f,  1.0f,  0.5f,  -1.0f,  "",   false },
        { "chiff",      "Chiff",              "Chiff",                0.0f,  1.0f,  0.4f,  -1.0f,  "",   false },
        { "pedal",      "Pedal",              "Pedal 16ft",           0.0f,  1.0f,  0.0f,  -1.0f,  "",   false },
        { "choirs",     "Choirs",             "Choirs",               0.0f,  3.0f,  1.0f,  -1.0f,  "",   false },
        { "actlvl",     "Action Level",       "Action Level",         0.0f,  1.0f,  0.0f,  -1.0f,  "",   false },
        { "acttype",    "Action",             "Action",               0.0f,  4.0f,  0.0f,  -1.0f,  "",   false },
        { "actvar",     "Action Variation",   "Action Variation",     0.0f,  1.0f,  0.5f,  -1.0f,  "",   false },
        { "bglvl",      "Background",         "Background",           0.0f,  1.0f,  0.0f,  -1.0f,  "",   true  },
        { "space",      "Space",              "Space",                0.0f,  5.0f,  0.0f,  -1.0f,  "",   true  },
        { "echotype",   "Echo Type",          "Echo Type",            0.0f,  3.0f,  0.0f,  -1.0f,  "",   true  },
        { "roomtone",   "Room Tone",          "Room Tone",            0.0f,  1.0f,  0.0f,  -1.0f,  "",   true  },
        { "trim",       "Output Trim",        "Output Trim",        -24.0f, 18.0f,  0.0f,  -1.0f,  "dB", true  },
        { "sand",       "Sand",               "Sand",                 0.0f,  1.0f,  0.0f,  -1.0f,  "",   true  },
        { "grainms",    "Grain Size",         "Grain Size",          10.0f,400.0f, 80.0f,  80.0f,  "ms", true  },
        { "density",    "Grain Density",      "Grain Density",        1.0f, 80.0f, 12.0f,  12.0f,  "",   true  },
        { "scatter",    "Scatter",            "Scatter",              0.0f,  1.0f,  0.5f,  -1.0f,  "",   true  },
        { "gpitch",     "Grain Pitch",        "Grain Pitch",          0.0f, 12.0f,  0.0f,  -1.0f,  "st", true  },
        { "freeze",     "Freeze",             "Freeze",               0.0f,  1.0f,  0.0f,  -1.0f,  "",   true  },
        { "figures",    "",                   "Barrels Play",         0.0f,  1.0f,  0.0f,  -1.0f,  "",   false },
        { "sing",       "",                   "Ark Sings",            0.0f,  2.0f,  0.0f,  -1.0f,  "",   false },
        { "janissary",  "Janissary",          "Janissary",            0.0f,  1.0f,  0.0f,  -1.0f,  "",   true  },
        { "janmode",    "",                   "Janissary Strike",     0.0f,  1.0f,  1.0f,  -1.0f,  "",   false },
        { "combstyle",  "Comb Style",         "Comb Style",           0.0f,  1.0f,  0.0f,  -1.0f,  "",   true  },
        { "master",     "",                   "Master Volume",      -48.0f,  6.0f,  0.0f,  -1.0f,  "dB", false },
        { "janinst",    "",                   "Janissary Instrument", 0.0f,  4.0f,  0.0f,  -1.0f,  "",   false },
        { "echodiv",    "",                   "Echo Sync",            0.0f,  8.0f,  0.0f,  -1.0f,  "",   false },
        { "echowarp",   "",                   "Echo Warp",            0.0f,  1.0f,  0.0f,  -1.0f,  "",   false },
        { "glassw", "Glass Width", "Glass Width", 0.0f, 1.0f, 0.5f, -1.0f, "", true },
        { "glassd", "Glass Depth", "Glass Depth", 0.0f, 1.0f, 0.0f, -1.0f, "", true },
        { "jackw", "Jacks Width", "Jacks Width", 0.0f, 1.0f, 0.5f, -1.0f, "", true },
        { "jackd", "Jacks Depth", "Jacks Depth", 0.0f, 1.0f, 0.0f, -1.0f, "", true },
        { "combw", "Comb Width", "Comb Width", 0.0f, 1.0f, 0.5f, -1.0f, "", true },
        { "combd", "Comb Depth", "Comb Depth", 0.0f, 1.0f, 0.0f, -1.0f, "", true },
        { "pipew", "Pipes Width", "Pipes Width", 0.0f, 1.0f, 0.5f, -1.0f, "", true },
        { "piped", "Pipes Depth", "Pipes Depth", 0.0f, 1.0f, 0.0f, -1.0f, "", true },
        { "mwidth",     "",                   "Width",                0.0f,  1.0f,  0.5f,  -1.0f,  "",   false },
        { "mdepth",     "",                   "Depth",                0.0f,  1.0f,  0.0f,  -1.0f,  "",   false },
        { "voices",     "",                   "Voices",               0.0f,  4.0f,  1.0f,  -1.0f,  "",   false },
        { "mpe",        "",                   "MPE",                  0.0f,  1.0f,  0.0f,  -1.0f,  "",   false },
        { "latch",      "",                   "Latch",                0.0f,  1.0f,  0.0f,  -1.0f,  "",   false },
        { "lift",       "Lift",               "Lift",                 0.0f,  1.0f,  0.0f,  -1.0f,  "",   false },
        { "warmup",     "Warm-up",            "Warm-up",              0.0f,  1.0f,  0.0f,  -1.0f,  "",   false },
        { "shell",      "Shell",              "Shell",                0.0f,  1.0f,  0.0f,  -1.0f,  "",   false },
        { "water",      "Water",              "Water",                0.0f,  1.0f,  0.0f,  -1.0f,  "",   false },
        { "irreg",      "Irregularity",       "Irregularity",         0.0f,  1.0f,  0.0f,  -1.0f,  "",   false },
        { "lute",       "Lute Stop",          "Lute Stop",            0.0f,  1.0f,  0.0f,  -1.0f,  "",   false },
        { "pipespeech", "Pipe Speech",        "Pipe Speech",          0.0f,  1.0f,  0.0f,  -1.0f,  "",   false },
        { "reedstop",   "Reed Stop",          "Reed Stop",            0.0f,  2.0f,  0.0f,  -1.0f,  "",   false },
        { "bellows",    "",                   "Bellows",              0.0f,  1.0f,  0.0f,  -1.0f,  "",   false },
        { "sympathy",   "",                   "Sympathy",             0.0f,  1.0f,  0.0f,  -1.0f,  "",   false },
        { "keyspread",  "",                   "Key Spread",           0.0f,  1.0f,  0.0f,  -1.0f,  "",   false },
        { "oversample", "",                   "Oversampling",         0.0f,  1.0f,  0.0f,  -1.0f,  "",   false },
        { "eqloud",     "",                   "Equal Loudness",       0.0f,  1.0f,  0.0f,  -1.0f,  "",   false },
        { "dicebias",   "",                   "Dice Weight",         -1.0f,  1.0f,  0.0f,  -1.0f,  "",   false },
        { "excite",     "",                   "Excite",               0.0f,  1.0f,  0.0f,  -1.0f,  "",   false },
        { "tpm",        "",                   "Barrel Speed",         0.0f, 60.0f,  0.0f,  -1.0f,  "",   false },
        { "shift",      "",                   "Barrel Shift",         0.0f,  1.0f,  0.0f,  -1.0f,  "",   false },
        { "seedlock",   "",                   "Repeatable Throws",    0.0f,  1.0f,  0.0f,  -1.0f,  "",   false },
        { "dronefollow","",                   "Drone Follows",        0.0f,  1.0f,  0.0f,  -1.0f,  "",   false },
        { "orrmoves",   "",                   "Orrery Moves",         0.0f,  2.0f,  0.0f,  -1.0f,  "",   false },
        { "pendsync",   "",                   "Pendulum Sync",        0.0f,  6.0f,  0.0f,  -1.0f,  "",   false },
        { "orrsync",    "",                   "Orrery Sync",          0.0f,  6.0f,  0.0f,  -1.0f,  "",   false },
        { "grainsync",  "",                   "Grain Sync",           0.0f,  5.0f,  0.0f,  -1.0f,  "",   false },
        { "arktable",   "",                   "Ark Tables",           0.0f,  1.0f,  0.0f,  -1.0f,  "",   false },
        { "exttune",    "",                   "External Tuning",      0.0f,  1.0f,  0.0f,  -1.0f,  "",   false },
        { "trumpet",    "Trumpet",            "Trumpet",              0.0f,  1.0f,  0.0f,  -1.0f,  "",   true  },
        { "treadle",    "",                   "Treadle",              0.0f,  1.0f,  0.0f,  -1.0f,  "",   false },
        { "florid",     "",                   "Ark Style",            0.0f,  1.0f,  0.0f,  -1.0f,  "",   false },
        { "pendamt",    "",                   "Pendulum",             0.0f,  1.0f,  0.0f,  -1.0f,  "",   false },
        { "pendrate",   "",                   "Pendulum Rate",        0.1f,  4.0f,  1.0f,   1.0f,  "",   false },
        { "pendlen",    "",                   "Pendulum Arms",        0.3f,  2.0f,  1.0f,  -1.0f,  "",   false },
        { "pendswing",  "",                   "Pendulum Swing",       0.05f, 1.0f,  0.6f,  -1.0f,  "",   false },
        { "orramt",     "",                   "Orrery",               0.0f,  1.0f,  0.0f,  -1.0f,  "",   false },
        { "orryear",    "",                   "Orrery Year",          2.0f,240.0f, 30.0f,  30.0f,  "s",  false },
        { "railon",     "",                   "Rail On",              0.0f,  1.0f,  1.0f,  -1.0f,  "",   false },
        { "spinon",     "",                   "Spindle On",           0.0f,  1.0f,  1.0f,  -1.0f,  "",   false },
        { "caseon",     "",                   "Case On",              0.0f,  1.0f,  1.0f,  -1.0f,  "",   false },
        { "jackon",     "",                   "Jacks On",             0.0f,  1.0f,  1.0f,  -1.0f,  "",   false },
        { "combon",     "",                   "Comb On",              0.0f,  1.0f,  1.0f,  -1.0f,  "",   false },
        { "panon",      "",                   "Panharmonicon On",     0.0f,  1.0f,  1.0f,  -1.0f,  "",   false },
        { "acton",      "",                   "Action On",            0.0f,  1.0f,  1.0f,  -1.0f,  "",   false },
        { "roomon",     "",                   "Room On",              0.0f,  1.0f,  1.0f,  -1.0f,  "",   false },
        { "sandon",     "",                   "Sand On",              0.0f,  1.0f,  1.0f,  -1.0f,  "",   false },
        { "pendon",     "",                   "Pendulum On",          0.0f,  1.0f,  1.0f,  -1.0f,  "",   false },
        { "orron",      "",                   "Orrery On",            0.0f,  1.0f,  1.0f,  -1.0f,  "",   false },
        { "droneon",    "",                   "Drone On",             0.0f,  1.0f,  1.0f,  -1.0f,  "",   false },
        { "idle",       "",                   "When Idle",            0.0f,  1.0f,  1.0f,  -1.0f,  "",   false },
        { "searchdist", "",                   "Search Distance",      0.0f,  1.0f,  0.5f,  -1.0f,  "",   false },
        { "keeproom",   "",                   "Keep Room",            0.0f,  1.0f,  1.0f,  -1.0f,  "",   false },
        { "keepstops",  "",                   "Keep Stops",           0.0f,  1.0f,  0.0f,  -1.0f,  "",   false },
        { "keeptuning", "",                   "Keep Tuning",          0.0f,  1.0f,  1.0f,  -1.0f,  "",   false },
        { "echo",       "Echo",               "Echo",                 0.0f,  1.0f,  0.0f,  -1.0f,  "",   true  },
        { "echotime",   "Echo Time",          "Echo Time",           40.0f,1500.0f, 380.0f, 300.0f, "ms", true  },
        { "pedalnoise", "Pedal Noise",        "Pedal Noise",          0.0f,  1.0f,  0.0f,  -1.0f,  "",   true  },
        { "barrels",    "",                   "Barrels",              0.0f,  1.0f,  0.0f,  -1.0f,  "",   false },
        { "seqmode",    "",                   "Barrels or Dice",      0.0f,  2.0f,  0.0f,  -1.0f,  "",   false },
        { "chance",     "",                   "Chance",               0.0f,  1.0f,  0.3f,  -1.0f,  "",   false },
        { "every",      "",                   "Every",                1.0f,  8.0f,  2.0f,  -1.0f,  "bars", false },
        { "gradus",     "",                   "Gradus",               2.0f, 12.0f,  6.0f,  -1.0f,  "",   false },
        { "bdepth",     "",                   "Barrel Depth",         0.0f,  1.0f,  0.6f,  -1.0f,  "",   false },
        { "arkon",      "",                   "Ark",                  0.0f,  1.0f,  0.0f,  -1.0f,  "",   false },
        { "strict",     "",                   "Strict Latin",         0.0f,  1.0f,  1.0f,  -1.0f,  "",   false },
        { "syllable",   "",                   "Syllable",             0.0f,  2.0f,  1.0f,  -1.0f,  "",   false },
        { "arkdepth",   "",                   "Ark Depth",            0.0f,  1.0f,  0.6f,  -1.0f,  "",   false },
        { "temper",     "Temperament",        "Temperament",          0.0f,  6.0f,  1.0f,  -1.0f,  "",   false },
        { "homekey",    "Home Key",           "Home Key",             0.0f, 11.0f,  0.0f,  -1.0f,  "",   false },
        { "level",      "Level",              "Level",                0.0f,  1.0f,  0.7f,  -1.0f,  "",   false },
        { "third",      "Third Sound",        "Third Sound",          0.0f,  1.0f,  0.3f,  -1.0f,  "",   true  },
        { "revmix",     "Reverb Mix",         "Reverb Mix",           0.0f,  1.0f,  0.3f,  -1.0f,  "",   true  },
        { "revdecay",   "Reverb Decay",       "Reverb Decay",         0.5f, 12.0f,  3.5f,   3.0f,  "s",  true  },
    };
    return defs;
}

static juce::String materialName (float v)
{
    static const char* names[] = { "Glass", "Mercury", "Spring", "Free reed" };
    const int i = juce::jlimit (0, 3, (int) std::round (v));
    return juce::String (names[i]) + " " + juce::String (v, 2);
}

// the section each setting belongs to, as the editor shows them
juce::String HyaloProcessor::sectionOf (const juce::String& id)
{
    static const std::pair<const char*, const char*> table[] = {
        { "pressure", "Finger" }, { "moisture", "Finger" }, { "grit", "Finger" }, { "bowspeed", "Finger" }, { "attack", "Finger" }, { "release", "Finger" }, { "lift", "Finger" }, { "warmup", "Finger" },
        { "resonance", "Spindle" }, { "drift", "Spindle" }, { "driftrate", "Spindle" }, { "swell", "Spindle" }, { "overlvl", "Spindle" }, { "third", "Spindle" }, { "treadle", "Spindle" }, { "bellows", "Spindle" }, { "irreg", "Spindle" },
        { "morph", "Sounding body" }, { "chladni", "Sounding body" }, { "chexp", "Sounding body" }, { "thickness", "Sounding body" }, { "stiffness", "Sounding body" }, { "vowel", "Sounding body" }, { "shell", "Sounding body" }, { "water", "Sounding body" },
        { "laybell", "Sounding body" }, { "laymemb", "Sounding body" }, { "layrod", "Sounding body" }, { "laytongue", "Sounding body" },
        { "case", "Case" }, { "bray", "Case" }, { "glasslvl", "Case" }, { "level", "Case" }, { "sympathy", "Case" }, { "keyspread", "Case" }, { "eqloud", "Case" }, { "excite", "Case" },
        { "jacklvl", "Jacks" }, { "choirs", "Jacks" }, { "pluckpos", "Jacks" }, { "quill", "Jacks" }, { "buff", "Jacks" }, { "lute", "Jacks" },
        { "comblvl", "Comb" }, { "combstyle", "Comb" }, { "tinehard", "Comb" }, { "tinedecay", "Comb" },
        { "pipelvl", "Panharmonicon" }, { "pipereg", "Panharmonicon" }, { "pipeflue", "Panharmonicon" }, { "chiff", "Panharmonicon" }, { "pedal", "Panharmonicon" }, { "pipespeech", "Panharmonicon" },
        { "trumpet", "Panharmonicon" }, { "reedstop", "Panharmonicon" }, { "janissary", "Panharmonicon" }, { "janinst", "Panharmonicon" }, { "janmode", "Panharmonicon" },
        { "acttype", "Action" }, { "actlvl", "Action" }, { "actvar", "Action" }, { "bglvl", "Action" }, { "pedalnoise", "Action" },
        { "space", "Room" }, { "revmix", "Room" }, { "revdecay", "Room" }, { "echotype", "Room" }, { "echo", "Room" }, { "echodiv", "Room" }, { "echotime", "Room" }, { "echowarp", "Room" }, { "mwidth", "Room" }, { "mdepth", "Room" },
        { "sand", "Sand" }, { "grainms", "Sand" }, { "density", "Sand" }, { "scatter", "Sand" }, { "gpitch", "Sand" }, { "freeze", "Sand" }, { "grainsync", "Sand" },
        { "pendamt", "Pendulum" }, { "pendrate", "Pendulum" }, { "pendsync", "Pendulum" }, { "pendlen", "Pendulum" }, { "pendswing", "Pendulum" },
        { "orramt", "Orrery" }, { "orryear", "Orrery" }, { "orrsync", "Orrery" }, { "orrmoves", "Orrery" },
        { "dronelvl", "Drone" }, { "dronenote", "Drone" }, { "dronefollow", "Drone" }, { "droneoct", "Drone" }, { "dronefifth", "Drone" }, { "dronewidth", "Drone" }, { "dronedepth", "Drone" }, { "roomtone", "Drone" }, { "idle", "Drone" },
        { "barrels", "Barrels" }, { "seqmode", "Barrels" }, { "chance", "Barrels" }, { "every", "Barrels" }, { "gradus", "Barrels" }, { "bdepth", "Barrels" }, { "figures", "Barrels" }, { "latch", "Barrels" },
        { "dicebias", "Barrels" }, { "tpm", "Barrels" }, { "shift", "Barrels" },
        { "arkon", "Ark" }, { "strict", "Ark" }, { "florid", "Ark" }, { "syllable", "Ark" }, { "arkdepth", "Ark" }, { "sing", "Ark" }, { "arktable", "Ark" },
        { "temper", "Tuning" }, { "homekey", "Tuning" }, { "exttune", "Tuning" },
        { "searchdist", "Wuerfelspiel" }, { "keeproom", "Wuerfelspiel" }, { "keepstops", "Wuerfelspiel" }, { "keeptuning", "Wuerfelspiel" } };
    for (auto& [k, v] : table) if (id == k) return v;
    if (id.endsWith ("on")) return "Switches";
    return "Instrument";
}

juce::AudioProcessorValueTreeState::ParameterLayout HyaloProcessor::createLayout()
{
    juce::AudioProcessorValueTreeState::ParameterLayout layout;
    std::map<juce::String, std::vector<std::unique_ptr<juce::AudioParameterFloat>>> groups;

    for (const auto& d : paramDefs())
    {
        const juce::String pid (d.id);
        const bool stepped = pid == "echodiv" || pid == "dronefifth" || pid == "figures" || pid == "sing" || pid == "freeze" || pid == "keeproom" || pid == "keepstops"
                          || pid == "keeptuning" || pid == "idle" || pid == "strict" || pid == "florid" || pid == "janmode" || pid == "syllable" || pid == "droneoct" || pid == "dronenote"
                          || pid == "pipereg" || pid == "choirs" || pid == "janinst" || pid == "temper" || pid == "homekey" || pid == "barrels" || pid == "seqmode" || pid == "every"
                          || pid == "gradus" || pid == "arkon" || pid == "strict" || pid == "syllable" || pid == "space"
                          || pid == "acttype" || pid == "echotype" || pid == "janmode" || pid == "idle" || pid == "florid" || pid == "freeze" || pid == "keeproom" || pid == "keepstops" || pid == "keeptuning"
                          || pid == "figures" || pid == "sing" || pid == "dronenote" || pid == "droneoct" || pid == "dronefifth"
                          || pid == "voices" || pid == "mpe" || pid == "latch" || pid == "lute" || pid == "reedstop" || pid == "oversample" || pid == "exttune"
                          || pid == "tpm" || pid == "seedlock" || pid == "dronefollow" || pid == "orrmoves" || pid == "pendsync" || pid == "orrsync" || pid == "grainsync" || pid == "arktable"
                          || (pid.endsWith ("on") && pid != "arkon" && d.max == 1.0f && d.def == 1.0f);
        juce::NormalisableRange<float> range (d.min, d.max, stepped ? 1.0f : 0.0f);
        if (d.skewCentre > 0.0f)
            range.setSkewForCentre (d.skewCentre);

        auto attrs = juce::AudioParameterFloatAttributes().withLabel (d.unit);

        if (pid == "temper")
            attrs = attrs.withStringFromValueFunction ([] (float v, int)
            {
                static const char* t[] = { "Equal", "Kirnberger III", "Werckmeister III", "Meantone 1/4 comma", "Vallotti", "Young", "Pythagorean" };
                return juce::String (t[juce::jlimit (0, 6, (int) std::round (v))]);
            });
        else if (pid == "homekey")
            attrs = attrs.withStringFromValueFunction ([] (float v, int)
            {
                static const char* k[] = { "C", "C#", "D", "Eb", "E", "F", "F#", "G", "Ab", "A", "Bb", "B" };
                return juce::String (k[juce::jlimit (0, 11, (int) std::round (v))]);
            });
        else if (pid == "morph")
            attrs = attrs.withStringFromValueFunction ([] (float v, int) { return materialName (v); });
        else
            attrs = attrs.withStringFromValueFunction ([] (float v, int) { return juce::String (v, v < 10.0f ? 2 : 1); });

        auto param = std::make_unique<juce::AudioParameterFloat> (juce::ParameterID { d.id, 1 }, d.name, range, d.def, attrs);
        groups[sectionOf (pid)].push_back (std::move (param));
    }
    for (auto& [name, list] : groups)
    {
        auto g = std::make_unique<juce::AudioProcessorParameterGroup> (name.toLowerCase().removeCharacters (" "), name, "|");
        for (auto& p : list) g->addChild (std::move (p));
        layout.add (std::move (g));
    }
    return layout;
}

//==============================================================================
HyaloProcessor::HyaloProcessor()
    : AudioProcessor (BusesProperties().withInput ("Excite", juce::AudioChannelSet::stereo(), false)
                                       .withOutput ("Output", juce::AudioChannelSet::stereo(), true)),
      apvts (*this, nullptr, "TYMPANUM", createLayout())
{
    rawPressure = apvts.getRawParameterValue ("pressure");
    rawMoisture = apvts.getRawParameterValue ("moisture");
    for (auto& n : uiNote)  n.store (-1);
    for (auto& l : uiLevel) l.store (0.0f);

    for (auto& v : voices)
    {
        v.dsp.reset (createVoiceDSP());
        v.dsp->buildUserInterface (&v.ui);
        v.freq = v.ui.get ("freq");
        v.gain = v.ui.get ("gain");
        v.gate = v.ui.get ("gate");
        v.windZone = v.ui.get ("Wind");
        jassert (v.freq != nullptr && v.gain != nullptr && v.gate != nullptr);

        for (const auto& d : paramDefs())
            if (*d.faustLabel != 0)
                if (auto* z = v.ui.get (d.faustLabel))
                {
                    static const char* modIds[numMods] = { "pressure", "moisture", "grit", "bowspeed", "morph", "chladni", "resonance", "bray", "vowel", "swell" };
                    int mod = -1;
                    for (int m = 0; m < numMods; ++m) if (juce::String (d.id) == modIds[m]) mod = m;
                    auto* sw = switchFor (d.id);
                    v.links.push_back ({ z, apvts.getRawParameterValue (d.id), mod, d.min, d.max, sw != nullptr ? apvts.getRawParameterValue (sw) : nullptr });
                    // settings with set positions sound at whole steps: harmonic, register, semitones
                    v.links.back().whole = juce::String (d.id) == "swell" || juce::String (d.id) == "pipereg" || juce::String (d.id) == "gpitch";
                }
    }

    for (auto& v : drones)
    {
        v.dsp.reset (createVoiceDSP());
        v.dsp->buildUserInterface (&v.ui);
        v.freq = v.ui.get ("freq"); v.gain = v.ui.get ("gain"); v.gate = v.ui.get ("gate");
        v.windZone = v.ui.get ("Wind");
        v.links = voices[0].links;   // same controls, own zones
        for (auto& l : v.links) l.zone = nullptr;
        size_t k = 0;
        for (const auto& d : paramDefs())
            if (*d.faustLabel != 0)
                if (auto* z = v.ui.get (d.faustLabel)) { if (k < v.links.size()) v.links[k++].zone = z; }
    }

    const auto dp = mech::defaultPins();
    for (size_t i = 0; i < pins.size(); ++i) pins[i].store (dp[i]);
    setArkText (getArkText());
    apvts.addParameterListener ("strict", this);

    rescanUserPresets();
    setCurrentProgram (0);

    fx.reset (createFxDSP());
    fx->buildUserInterface (&fxUI);
    sustainZone = fxUI.get ("Sustain Pedal");
    drumZone = fxUI.get ("Drum Hit");
    cymbalZone = fxUI.get ("Cymbal Hit");
    triangleZone = fxUI.get ("Triangle Hit");
    hitVelZone = fxUI.get ("Hit Velocity");
    cannonZone = fxUI.get ("Cannon Hit");
    echoZone = fxUI.get ("Echo Time");
    grainZone = fxUI.get ("Grain Size");
    for (const auto& d : paramDefs())
        if (*d.faustLabel != 0)
            if (auto* z = fxUI.get (d.faustLabel))
            {
                auto* sw = switchFor (d.id);
                const juce::String pid (d.id);
                fxLinks.push_back ({ z, apvts.getRawParameterValue (d.id), -1, d.min, d.max, sw != nullptr ? apvts.getRawParameterValue (sw) : nullptr,
                                     pid == "roomtone" || pid == "bglvl" || pid == "pedalnoise" });
                fxLinks.back().whole = pid == "swell" || pid == "pipereg" || pid == "gpitch";
            }
}

bool HyaloProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
    // the Excite input (a side chain in Logic) may be off, mono or stereo
    const auto in = layouts.getMainInputChannelSet();
    return layouts.getMainOutputChannelSet() == juce::AudioChannelSet::stereo()
        && (in.isDisabled() || in == juce::AudioChannelSet::mono() || in == juce::AudioChannelSet::stereo());
}

void HyaloProcessor::initVoices (double rate)
{
    for (auto& v : voices)
    {
        v.dsp->init ((int) rate);
        v.note = -1;
        v.held = v.sustained = v.active = false;
        if (v.gate != nullptr) *v.gate = 0.0f;
    }
    for (auto& v : drones) { v.dsp->init ((int) rate); v.active = false; if (v.gate != nullptr) *v.gate = 0.0f; }
}

void HyaloProcessor::prepareToPlay (double sampleRate, int samplesPerBlock)
{
    sr = sampleRate;
    maxBlockSize = juce::jmax (64, samplesPerBlock);
    os = std::make_unique<juce::dsp::Oversampling<float>> (2, 1, juce::dsp::Oversampling<float>::filterHalfBandPolyphaseIIR, true, false);
    os->initProcessing ((size_t) maxBlockSize);
    osFactor = (param ("oversample") > 0.5f && sr <= 50000.0) ? 2 : 1;
    initVoices (sr * osFactor);
    fx->init ((int) sampleRate);
    for (auto& r : sym) r.y1 = r.y2 = 0.0f;

    voiceL.assign (chunk * 2, 0.0f);
    voiceR.assign (chunk * 2, 0.0f);
    fxInL.assign (chunk, 0.0f);
    fxInR.assign (chunk, 0.0f);
}

//==============================================================================
void HyaloProcessor::setParamFromMidi (const char* id, float value01)
{
    if (auto* p = apvts.getParameter (id))
        p->setValueNotifyingHost (juce::jlimit (0.0f, 1.0f, value01));
}

void HyaloProcessor::releaseVoice (Voice& v)
{
    v.held = false;
    v.sustained = false;
    *v.gate = 0.0f;
}

static float equalLoudnessDb (double hz);

int HyaloProcessor::voiceLimit() const
{
    static const int n[5] = { 4, 6, 8, 12, 16 };
    return n[juce::jlimit (0, 4, juce::roundToInt (param ("voices")))];
}

void HyaloProcessor::noteOn (int note, float velocity, int channel)
{
    Voice* target = nullptr;
    const int limit = voiceLimit();
    const bool mpe = param ("mpe") > 0.5f && channel > 1;

    // same key from the same player (and, in MPE, the same channel): reuse. A mechanism landing on a key
    // the player holds gets its own voice, so neither restarts nor releases the other's note.
    for (int i = 0; i < limit && target == nullptr; ++i)
        if (voices[(size_t) i].active && voices[(size_t) i].note == note && voices[(size_t) i].source == noteSource
            && (! mpe || voices[(size_t) i].channel == channel)) target = &voices[(size_t) i];

    for (int i = 0; i < limit && target == nullptr; ++i)        // free voice
        if (! voices[(size_t) i].active) target = &voices[(size_t) i];

    if (target == nullptr)                       // steal: oldest released, then oldest held
    {
        uint64_t best = UINT64_MAX;
        for (int i = 0; i < limit; ++i)
        {
            auto& v = voices[(size_t) i];
            const uint64_t score = v.stamp + ((v.held || v.sustained) ? (uint64_t (1) << 62) : 0);
            if (score < best) { best = score; target = &v; }
        }
    }

    auto& v = *target;
    v.retrig = v.active && *v.gate > 0.5f;   // a repeated key must restart the pluck, strike or pin
    v.note = note;
    v.channel = channel;
    v.mpeBend = 1.0f;
    v.mpePressure = -1.0f;
    v.mpeSlide = -1.0f;
    v.source = noteSource;
    v.baseHz = (float) keyHz (note);
    v.eqDb = juce::jlimit (-8.0f, 18.0f, equalLoudnessDb (v.baseHz));
    v.held = true;
    v.sustained = false;
    v.active = true;
    v.stamp = ++counter;
    v.silentSamples = 0;
    *v.freq = v.baseHz * bendRatio;
    *v.gain = velocity;
    *v.gate = 1.0f;
}

void HyaloProcessor::noteOff (int note, int channel, int source)
{
    const bool mpe = param ("mpe") > 0.5f && channel > 1;
    for (auto& v : voices)
        if (v.held && v.note == note && v.source == source && (! mpe || v.channel == channel))
        {
            if (sustainDown) { v.held = false; v.sustained = true; }
            else             releaseVoice (v);
        }
}

void HyaloProcessor::handleMidi (const juce::MidiMessage& m)
{
    if (m.isNoteOn() || m.isNoteOff())
    {
        const int h = keyHead.load();
        keyEvents[(size_t) (h % keyRing)] = { uiClock.load(), m.getNoteNumber(), m.isNoteOn() ? m.getFloatVelocity() : 0.0f, m.isNoteOff() };
        keyHead.store ((h + 1) % keyRing);
    }
    if (m.isNoteOn()) strikePercussion (m.getNoteNumber(), m.getFloatVelocity());
    if (m.isNoteOn() && param ("echowarp") > 0.001f)
        warpRatio = std::pow (2.0f, (2.0f * throwRng.nextFloat() - 1.0f) * 1.5f * param ("echowarp"));
    const int ch = m.getChannel();
    const bool mpe = param ("mpe") > 0.5f && ch > 1;   // MPE lower zone: channel 1 is the master, 2 to 16 carry one note each
    // Latch: the barrels keep playing the last chord after the keys come up, until a new chord begins
    if (m.isNoteOn()) physicalKeys.addIfNotAlreadyThere (m.getNoteNumber());
    if (m.isNoteOff()) physicalKeys.removeFirstMatchingValue (m.getNoteNumber());
    if (m.isNoteOn() || m.isNoteOff()) uiKeysHeld.store (! physicalKeys.isEmpty());
    // the keys go to the mechanisms, not straight to the glasses, while figures or the waltz play
    const bool routed = param ("figures") > 0.5f || (param ("barrels") > 0.5f && juce::roundToInt (param ("seqmode")) == 2);
    if (m.isNoteOn() && routed)
    {
        if (param ("latch") > 0.5f && physicalKeys.size() == 1) heldKeys.clear();
        heldKeys.addIfNotAlreadyThere (m.getNoteNumber());
        heldVel = m.getFloatVelocity();
        uiLatched.store (true);
    }
    else if (m.isNoteOff() && heldKeys.contains (m.getNoteNumber()))
    {
        if (param ("latch") < 0.5f) heldKeys.removeFirstMatchingValue (m.getNoteNumber());
        uiLatched.store (! heldKeys.isEmpty());
    }
    else if (m.isNoteOn())
        noteOn (m.getNoteNumber(), m.getFloatVelocity(), ch);
    else if (m.isNoteOff())
        noteOff (m.getNoteNumber(), ch);
    else if (m.isPitchWheel())
    {
        const float x = (float) (m.getPitchWheelValue() - 8192) / 8192.0f;
        if (mpe)   // per-note bend, 48 semitones either way (the MPE default for member channels)
        {
            for (auto& v : voices)
                if (v.active && v.channel == ch) { v.mpeBend = std::pow (2.0f, 48.0f * x / 12.0f); *v.freq = v.baseHz * bendRatio * v.mpeBend; }
        }
        else
        {
            bendRatio = std::pow (2.0f, 2.0f * x / 12.0f);
            for (auto& v : voices)
                if (v.active) *v.freq = v.baseHz * bendRatio * v.mpeBend;
        }
    }
    else if (m.isChannelPressure())
    {
        const float val = (float) m.getChannelPressureValue() / 127.0f;
        if (mpe) { for (auto& v : voices) if (v.active && v.channel == ch) v.mpePressure = val; }
        else setParamFromMidi ("pressure", val);
    }
    else if (m.isAftertouch())
        setParamFromMidi ("pressure", (float) m.getAfterTouchValue() / 127.0f);
    else if (m.isController())
    {
        const int cc = m.getControllerNumber();
        const float val = (float) m.getControllerValue() / 127.0f;
        // MIDI learn: the next controller moved is tied to the control that asked for it
        if (const int want = learnParam.exchange (-1); want >= 0)
        {
            for (auto& c : ccMap) if (c.load() == want + 1) c.store (0);
            ccMap[(size_t) cc].store (want + 1);
            learnedCc.store (cc);
        }
        if (const int idx = ccMap[(size_t) cc].load(); idx > 0)
        {
            setParamFromMidi (paramDefs()[(size_t) idx - 1].id, val);
            return;
        }
        if (mpe && cc == 74) { for (auto& v : voices) if (v.active && v.channel == ch) v.mpeSlide = val; return; }
        if (cc == 1)       setParamFromMidi ("moisture", val);
        else if (cc == 2)  setParamFromMidi ("pressure", val);
        else if (cc == 64)
        {
            sustainDown = val >= 0.5f;
            if (sustainZone != nullptr) *sustainZone = sustainDown ? 1.0f : 0.0f;
            if (! sustainDown)
                for (auto& v : voices)
                    if (v.sustained) releaseVoice (v);
        }
    }
    else if (m.isAllNotesOff() || m.isAllSoundOff())
    {
        for (auto& v : voices)
            releaseVoice (v);
    }
}

//==============================================================================
void HyaloProcessor::renderVoices (juce::AudioBuffer<float>& buffer, int start, int end)
{
    // the voices write into the oversampled block when oversampling, else straight into the output
    auto* outL = renderL != nullptr ? renderL : buffer.getWritePointer (0);
    auto* outR = renderR != nullptr ? renderR : buffer.getWritePointer (1);
    const int silentLimit = (int) (sr * 0.5) * osFactor;
    const double rate = sr * osFactor;

    for (int chunkStart = start; chunkStart < end; chunkStart += chunk)
    {
        const int n1 = juce::jmin (chunk, end - chunkStart);
        const int n = n1 * osFactor, pos = chunkStart * osFactor;
        FAUSTFLOAT* outs[2] = { voiceL.data(), voiceR.data() };

        advanceMechanisms (n1);
        applyLinks();
        // Bellows: demand from the speaking keys lowers the wind; each treadle stroke refills it
        {
            const float b = param ("bellows");
            int speaking = 0;
            for (auto& v : voices) if (v.active && v.gate != nullptr && *v.gate > 0.5f) ++speaking;
            const float target = 1.0f - b * (0.12f * (float) speaking / (float) voiceLimit() + 0.025f * (0.5f + 0.5f * std::sin (6.2831853f * (float) treadlePhase)));
            windNow += (target - windNow) * juce::jmin (1.0f, (float) n1 / (0.25f * (float) sr));
            for (auto& v : voices) if (v.windZone != nullptr) *v.windZone = windNow;
            for (auto& v : drones) if (v.windZone != nullptr) *v.windZone = windNow;
        }

        // Drone (bourdon): one or two held notes under everything, on the same instrument settings
        {
            const float lvl = eff ("dronelvl");   // the drone sounds whenever it is on; At rest governs only the background and room tone
            int pc = juce::roundToInt (param ("dronenote"));
            if (param ("dronefollow") > 0.5f && ! physicalKeys.isEmpty())   // the drone takes the lowest key held
            { int lo = 127; for (int k : physicalKeys) lo = juce::jmin (lo, k); pc = lo % 12; followPc = pc; }
            else if (param ("dronefollow") > 0.5f && followPc >= 0) pc = followPc;
            const int note = juce::jlimit (12, 96, 12 * (1 + juce::roundToInt (param ("droneoct"))) + pc);
            for (int d = 0; d < 2; ++d)
            {
                auto& v = drones[(size_t) d];
                const bool want = lvl > 0.001f && (d == 0 || param ("dronefifth") > 0.5f);
                const int dn = note + (d == 1 ? 7 : 0);
                if (want && (! v.active || v.note != dn)) { v.active = true; v.note = dn; *v.freq = (float) keyHz (dn) * bendRatio; *v.gain = 0.7f; *v.gate = 1.0f; v.silentSamples = 0; }
                if (! want && v.active && *v.gate > 0.5f) *v.gate = 0.0f;
                if (! v.active) continue;
                v.dsp->compute (n, nullptr, outs);
                float peak = 0.0f; bool bad = false;
                for (int i = 0; i < n; ++i) if (! std::isfinite (voiceL[(size_t) i]) || ! std::isfinite (voiceR[(size_t) i])) bad = true;
                if (bad) { v.dsp->instanceClear(); continue; }
                // Width: the stereo spread of each drone, and the fifth set apart from the root.
                // Depth: further back, with the highs and some level lost to distance.
                const float width = param ("dronewidth"), depth = param ("dronedepth");
                const float pan = (d == 0 ? -0.35f : 0.35f) * width * (param ("dronefifth") > 0.5f ? 1.0f : 0.0f);
                const float gL = std::sqrt (0.5f * (1.0f - pan)) * 1.4142f, gR = std::sqrt (0.5f * (1.0f + pan)) * 1.4142f;
                const float fc = 16000.0f * std::pow (0.08f, depth);
                const float a = std::exp (-2.0f * juce::MathConstants<float>::pi * fc / (float) rate);
                const float dl = lvl * (1.0f - 0.45f * depth);
                for (int i = 0; i < n; ++i)
                {
                    const float l = voiceL[(size_t) i], r = voiceR[(size_t) i];
                    const float m = 0.5f * (l + r), sd = 0.5f * (l - r) * 2.0f * width;
                    droneLp[d][0] = (1.0f - a) * (m + sd) + a * droneLp[d][0];
                    droneLp[d][1] = (1.0f - a) * (m - sd) + a * droneLp[d][1];
                    outL[pos + i] += droneLp[d][0] * gL * dl; outR[pos + i] += droneLp[d][1] * gR * dl;
                    peak = juce::jmax (peak, std::abs (l));
                }
                if (*v.gate < 0.5f) { v.silentSamples = peak < 1.0e-5f ? v.silentSamples + n : 0; if (v.silentSamples > silentLimit) v.active = false; }
            }
        }

        for (auto& v : voices)
        {
            if (! v.active)
                continue;

            // Key spread: the glasses laid out by pitch, bass to the left as the player sees them
            const float pan = param ("keyspread") * juce::jlimit (-1.0f, 1.0f, (float) (v.note - 60) / 30.0f);
            // Equal loudness: each key raised or lowered by its ISO 226 contour at 60 phon
            const float eq = juce::Decibels::decibelsToGain (param ("eqloud") * v.eqDb);
            const float spL = juce::jmin (1.0f, 1.0f - pan) * eq, spR = juce::jmin (1.0f, 1.0f + pan) * eq;
            if (v.retrig && n > 1)
            {
                *v.gate = 0.0f;
                v.dsp->compute (1, nullptr, outs);
                *v.gate = 1.0f;
                FAUSTFLOAT* rest[2] = { voiceL.data() + 1, voiceR.data() + 1 };
                v.dsp->compute (n - 1, nullptr, rest);
                v.retrig = false;
            }
            else
                v.dsp->compute (n, nullptr, outs);

            float peak = 0.0f;
            bool bad = false;
            for (int i = 0; i < n; ++i)
                if (! std::isfinite (voiceL[(size_t) i]) || ! std::isfinite (voiceR[(size_t) i])) { bad = true; break; }
            if (bad)   // never let one voice poison the mix: silence it and reset its state
            {
                v.dsp->instanceClear();
                std::fill (voiceL.begin(), voiceL.begin() + n, 0.0f);
                std::fill (voiceR.begin(), voiceR.begin() + n, 0.0f);
            }
            for (int i = 0; i < n; ++i)
            {
                outL[pos + i] += voiceL[(size_t) i] * spL;
                outR[pos + i] += voiceR[(size_t) i] * spR;
                peak = juce::jmax (peak, std::abs (voiceL[(size_t) i]), std::abs (voiceR[(size_t) i]));
            }

            const size_t vi = juce::jmin ((size_t) (&v - voices.data()), (size_t) numVoices - 1);
            uiLevel[vi].store (juce::jmax (peak, uiLevel[vi].load() * 0.97f));
            uiNote[vi].store (v.note);
            uiSource[vi].store (v.source);

            if (! v.held && ! v.sustained)
            {
                v.silentSamples = peak < 1.0e-5f ? v.silentSamples + n : 0;
                if (v.silentSamples > silentLimit)
                {
                    v.active = false;
                    v.note = -1;
                    uiNote[vi].store (-1);
                    uiLevel[vi].store (0.0f);
                }
            }
        }
    }
}

void HyaloProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midi)
{
    juce::ScopedNoDenormals noDenormals;
    const int numSamples = buffer.getNumSamples();
    const auto t0 = juce::Time::getHighResolutionTicks();
    // Excite: the side-chain input, kept before the buffer is cleared for the voices
    {
        const int inCh = getTotalNumInputChannels();
        exciteIn.setSize (1, buffer.getNumSamples(), false, false, true);
        exciteIn.clear();
        for (int c = 0; c < juce::jmin (2, inCh); ++c) exciteIn.addFrom (0, 0, buffer, c, 0, buffer.getNumSamples(), inCh > 1 ? 0.5f : 1.0f);
    }
    struct CpuMeter { HyaloProcessor& p; juce::int64 t0; int n;
        ~CpuMeter() { const double used = juce::Time::highResolutionTicksToSeconds (juce::Time::getHighResolutionTicks() - t0) / juce::jmax (1.0e-6, (double) n / p.sr);
                      p.uiCpu.store ((float) (0.9 * p.uiCpu.load() + 0.1 * used)); } } cpuMeter { *this, t0, numSamples };
    buffer.clear();

    keyboardState.processNextMidiBuffer (midi, 0, numSamples, true);

    const bool wasPlaying = hostPlaying;
    hostPlaying = false;
    if (auto* ph = getPlayHead())
        if (auto pos = ph->getPosition())
        {
            if (auto b = pos->getBpm()) hostBpm = juce::jlimit (20.0, 400.0, *b);
            if (auto ts = pos->getTimeSignature()) { tsNum = juce::jmax (1, ts->numerator); tsDen = juce::jmax (1, ts->denominator); }
            if (pos->getIsPlaying())
                if (auto p = pos->getPpqPosition()) { ppq = *p; hostPlaying = true; }
        }

    // Each start of playback (and so each bounce) begins the mechanisms' choices afresh from the bar it starts on
    if (hostPlaying && ! wasPlaying)
    {
        rng.setSeed ((juce::int64) 1821 + (juce::int64) std::floor (ppq));
        lastStep = -1; varIdx[0] = varIdx[1] = 0; lastSix = -1; wurfelBars[0] = 0;
    }

    // When Idle = Silence: drones and the background sounds (room tone, mechanism, pedal) sound only
    // while keys are held, the pedal is down or the host is playing, and fade out 1.5 s after.
    {
        bool busy = hostPlaying || sustainDown;
        for (auto& v : voices) if (v.active && v.gate != nullptr && *v.gate > 0.5f) busy = true;
        const float target = (param ("idle") < 0.5f || busy) ? 1.0f : 0.0f;
        const float secs = (float) numSamples / (float) sr;
        idleGain = target > idleGain ? juce::jmin (1.0f, idleGain + secs / 0.05f) : juce::jmax (0.0f, idleGain - secs / 1.5f);
    }
    // Echo Sync: the echo set to a note value at the host's tempo (a whole note is four beats)
    if (const int ed = juce::roundToInt (param ("echodiv")); ed > 0 && echoZone != nullptr)
    {
        static const double frac[9] = { 0, 1.0 / 32, 1.0 / 16, 1.0 / 8, 3.0 / 16, 1.0 / 4, 3.0 / 8, 1.0 / 2, 1.0 };
        echoSyncMs = (float) juce::jlimit (40.0, 1500.0, 60000.0 / hostBpm * 4.0 * frac[ed]);
    }
    for (auto& l : fxLinks)
    {
        float x = (l.onFlag != nullptr && l.onFlag->load() < 0.5f) ? 0.0f : l.value->load();
        if (l.whole) x = std::round (x);
        if (l.idleFollows) x *= idleGain;
        if (l.zone == echoZone && param ("echodiv") > 0.5f) x = echoSyncMs;
        // Grain sync: each grain a note value at the host's tempo
        if (l.zone == grainZone && grainZone != nullptr)
            if (const int gs = juce::roundToInt (param ("grainsync")); gs > 0)
            { static const double gf[6] = { 0, 1.0 / 32, 1.0 / 16, 1.0 / 8, 1.0 / 4, 1.0 / 2 }; x = (float) juce::jlimit (10.0, 400.0, 60000.0 / hostBpm * 4.0 * gf[gs]); }
        if (l.zone == echoZone && param ("echowarp") > 0.001f) x = juce::jlimit (40.0f, 1500.0f, x * warpRatio);
        *l.zone = x;
    }

    if (buffer.getNumChannels() < 2)
        return;

    // Oversampling: switched by the player; never above 50 kHz (the voices' delay lines are sized for it)
    {
        const int want = (param ("oversample") > 0.5f && sr <= 50000.0 && numSamples <= maxBlockSize) ? 2 : 1;
        if (want != osFactor) { osFactor = want; initVoices (sr * osFactor); if (os) os->reset(); }
    }
    juce::dsp::AudioBlock<float> outBlock (buffer);
    renderL = renderR = nullptr;
    if (osFactor == 2 && os)
    {
        auto up = os->processSamplesUp (outBlock);   // the buffer is silent here: this only provides the 2x block
        up.clear();
        renderL = up.getChannelPointer (0);
        renderR = up.getChannelPointer (1);
    }

    int pos = 0;
    for (const auto meta : midi)
    {
        const int t = juce::jlimit (0, numSamples, meta.samplePosition);
        if (t > pos) { renderVoices (buffer, pos, t); pos = t; }
        handleMidi (meta.getMessage());
    }
    if (pos < numSamples)
        renderVoices (buffer, pos, numSamples);
    if (renderL != nullptr) { os->processSamplesDown (outBlock); renderL = renderR = nullptr; }

    // Shift: the wooden knock of the barrels changing over (Componium), two damped modes and a little noise
    if (const float sh = param ("shift"); sh > 0.001f || shiftEnv > 1.0e-4f)
    {
        auto* L = buffer.getWritePointer (0); auto* R = buffer.getWritePointer (1);
        if (shiftHit > 0.0f) { shiftEnv = 1.0f; shiftHit = 0.0f; shiftPh[0] = shiftPh[1] = 0.0; }
        const float dec = std::exp (-1.0f / (0.05f * (float) sr));
        for (int i = 0; i < numSamples; ++i)
        {
            shiftPh[0] += 2.0 * juce::MathConstants<double>::pi * 160.0 / sr;
            shiftPh[1] += 2.0 * juce::MathConstants<double>::pi * 430.0 / sr;
            const float x = shiftEnv * sh * 0.35f * (0.7f * (float) std::sin (shiftPh[0]) + 0.3f * (float) std::sin (shiftPh[1]) + 0.25f * (shiftNoise.nextFloat() * 2.0f - 1.0f) * shiftEnv);
            L[i] += x; R[i] += x;
            shiftEnv *= dec;
        }
    }
    else shiftHit = 0.0f;

    // Sympathy: the unplayed glasses answer the played ones
    if (param ("sympathy") > 0.001f || param ("excite") > 0.001f)
    {
        updateSympathy();
        renderSympathy (buffer.getWritePointer (0), buffer.getWritePointer (1), numSamples);
    }

    // shared reverb
    auto* L = buffer.getWritePointer (0);
    auto* R = buffer.getWritePointer (1);
    for (int p = 0; p < numSamples; p += chunk)
    {
        const int n = juce::jmin (chunk, numSamples - p);
        std::copy (L + p, L + p + n, fxInL.begin());
        std::copy (R + p, R + p + n, fxInR.begin());
        FAUSTFLOAT* ins[2]  = { fxInL.data(), fxInR.data() };
        FAUSTFLOAT* outs[2] = { L + p, R + p };
        fx->compute (n, ins, outs);
        for (int i = 0; i < n; ++i)
            if (! std::isfinite (L[p + i]) || ! std::isfinite (R[p + i]))
            {
                fx->instanceClear();
                std::fill (L + p, L + p + n, 0.0f);
                std::fill (R + p, R + p + n, 0.0f);
                break;
            }
    }

    // master width and depth for the whole instrument: width scales the side of the stereo image (0.5 as
    // played, 0 mono, 1 twice as wide); depth sets it further back, losing highs and level to distance
    {
        const float w = 2.0f * param ("mwidth"), d = param ("mdepth");
        const float fc = 18000.0f * std::pow (0.08f, d), a = std::exp (-2.0f * juce::MathConstants<float>::pi * fc / (float) sr), gd = 1.0f - 0.45f * d;
        for (int i = 0; i < numSamples; ++i)
        {
            const float m = 0.5f * (L[i] + R[i]), sd = 0.5f * (L[i] - R[i]) * w;
            if (d > 0.001f) { depthLp[0] = (1.0f - a) * (m + sd) + a * depthLp[0]; depthLp[1] = (1.0f - a) * (m - sd) + a * depthLp[1]; L[i] = depthLp[0] * gd; R[i] = depthLp[1] * gd; }
            else { L[i] = m + sd; R[i] = m - sd; }
        }
    }
    // loudness after everything but the master volume: K-weighted (ITU-R BS.1770), about 3 s
    {
        if (kSr != sr)
        {
            kSr = sr;
            const double pi = juce::MathConstants<double>::pi;
            double K = std::tan (pi * 1681.974450955533 / sr), Q = 0.7071752369554196, Vh = std::pow (10.0, 3.999843853973347 / 20.0), Vb = std::pow (Vh, 0.4996667741545416);
            double a0 = 1.0 + K / Q + K * K;
            kb1 = { (Vh + Vb * K / Q + K * K) / a0, 2.0 * (K * K - Vh) / a0, (Vh - Vb * K / Q + K * K) / a0, 2.0 * (K * K - 1.0) / a0, (1.0 - K / Q + K * K) / a0 };
            K = std::tan (pi * 38.13547087602444 / sr); Q = 0.5003270373238773; a0 = 1.0 + K / Q + K * K;
            kb2 = { 1.0, -2.0, 1.0, 2.0 * (K * K - 1.0) / a0, (1.0 - K / Q + K * K) / a0 };
            for (auto& st : kState) st = {};
        }
        const double a = std::exp (-1.0 / (3.0 * sr));
        for (int c = 0; c < 2; ++c)
        {
            const float* x = buffer.getReadPointer (c);
            auto& z = kState[(size_t) c];
            for (int i = 0; i < numSamples; ++i)
            {
                const double y1 = kb1[0] * x[i] + z[0]; z[0] = kb1[1] * x[i] - kb1[3] * y1 + z[1]; z[1] = kb1[2] * x[i] - kb1[4] * y1;
                const double y2 = kb2[0] * y1 + z[2]; z[2] = kb2[1] * y1 - kb2[3] * y2 + z[3]; z[3] = kb2[2] * y1 - kb2[4] * y2;
                kMs[(size_t) c] = a * kMs[(size_t) c] + (1.0 - a) * y2 * y2;
            }
        }
        uiLufs.store ((float) (-0.691 + 10.0 * std::log10 (kMs[0] + kMs[1] + 1.0e-12)));
    }
    // master volume: set by the player, never by a preset
    {
        const float mg = juce::Decibels::decibelsToGain (param ("master"), -48.0f);
        masterGain += (mg - masterGain) * 0.5f;
        buffer.applyGain (masterGain);
    }
    float pl = 0.0f, pr = 0.0f;
    for (int i = 0; i < numSamples; ++i) { pl = juce::jmax (pl, std::abs (L[i])); pr = juce::jmax (pr, std::abs (R[i])); }
    uiPeakL.store (juce::jmax (pl, uiPeakL.load() * 0.9f));
    uiClock.store (uiClock.load() + (double) numSamples / sr);
    uiPeakR.store (juce::jmax (pr, uiPeakR.load() * 0.9f));
}

//==============================================================================
// Factory presets: the sections of the tour and range recordings.
namespace
{
    struct Preset { const char* folder; const char* name; std::vector<std::pair<const char*, float>> values; };

    const std::vector<Preset>& presets()
    {
        static const std::vector<Preset> list = {
            { "Vitra", "Hyalus", { { "trim", -2.1f } } },
            { "Vitra", "Pruina", { { "pressure", 0.161f }, { "moisture", 0.238f }, { "grit", 0.178f }, { "bowspeed", 0.841f }, { "morph", 0.701f }, { "thickness", 0.685f }, { "stiffness", 0.954f }, { "drift", 0.043f }, { "driftrate", 0.037f }, { "resonance", 0.685f }, { "attack", 0.007f }, { "release", 0.012f }, { "case", 0.265f }, { "bray", 0.252f }, { "chladni", 0.685f }, { "laybell", 0.000f }, { "laymemb", 0.000f }, { "layrod", 0.551f }, { "laytongue", 0.318f }, { "chexp", 1.508f }, { "vowel", 0.698f }, { "swell", 15.499f }, { "overlvl", 2.500f }, { "dronelvl", 0.000f }, { "dronenote", 2.000f }, { "droneoct", 3.000f }, { "dronefifth", 1.000f }, { "dronewidth", 0.410f }, { "dronedepth", 0.699f }, { "glasslvl", 0.759f }, { "jacklvl", 0.000f }, { "pluckpos", 0.106f }, { "quill", 0.566f }, { "buff", 0.423f }, { "comblvl", 0.000f }, { "tinehard", 0.490f }, { "tinedecay", 6.102f }, { "pipelvl", 0.000f }, { "pipereg", 1.000f }, { "pipeflue", 0.394f }, { "chiff", 0.753f }, { "pedal", 0.000f }, { "choirs", 1.000f }, { "actlvl", 0.000f }, { "acttype", 0.000f }, { "actvar", 0.994f }, { "bglvl", 0.000f }, { "space", 0.000f }, { "echotype", 1.000f }, { "roomtone", 0.000f }, { "trim", 7.1f }, { "sand", 0.000f }, { "grainms", 12.557f }, { "density", 14.607f }, { "scatter", 0.095f }, { "gpitch", 9.354f }, { "freeze", 0.000f }, { "figures", 0.000f }, { "sing", 0.000f }, { "janissary", 0.000f }, { "janmode", 1.000f }, { "combstyle", 0.000f }, { "janinst", 0.000f }, { "echodiv", 0.000f }, { "echowarp", 0.000f }, { "trumpet", 0.000f }, { "treadle", 0.284f }, { "florid", 0.000f }, { "pendamt", 0.000f }, { "pendrate", 1.952f }, { "pendlen", 0.693f }, { "pendswing", 0.155f }, { "orramt", 0.000f }, { "orryear", 187.593f }, { "idle", 0.000f }, { "echo", 0.000f }, { "echotime", 40.209f }, { "pedalnoise", 0.000f }, { "barrels", 0.000f }, { "seqmode", 1.000f }, { "chance", 0.223f }, { "every", 6.000f }, { "gradus", 4.000f }, { "bdepth", 0.038f }, { "arkon", 0.000f }, { "strict", 1.000f }, { "syllable", 2.000f }, { "arkdepth", 0.394f }, { "temper", 1.000f }, { "homekey", 0.000f }, { "level", 0.800f }, { "third", 0.183f }, { "revmix", 0.545f }, { "revdecay", 0.781f } } },
            { "Vitra", "Prisma", { { "pressure", 0.319f }, { "moisture", 0.971f }, { "grit", 0.014f }, { "bowspeed", 0.811f }, { "morph", 1.233f }, { "thickness", 0.503f }, { "stiffness", 0.963f }, { "drift", 0.923f }, { "driftrate", 1.142f }, { "resonance", 0.560f }, { "attack", 1.365f }, { "release", 0.036f }, { "case", 0.739f }, { "bray", 0.350f }, { "chladni", 0.250f }, { "laybell", 0.000f }, { "laymemb", 0.469f }, { "layrod", 0.413f }, { "laytongue", 0.000f }, { "chexp", 1.914f }, { "vowel", 0.248f }, { "swell", 8.000f }, { "overlvl", 2.986f }, { "dronelvl", 0.000f }, { "dronenote", 0.000f }, { "droneoct", 2.000f }, { "dronefifth", 0.000f }, { "dronewidth", 0.776f }, { "dronedepth", 0.303f }, { "glasslvl", 0.809f }, { "jacklvl", 0.000f }, { "pluckpos", 0.393f }, { "quill", 0.871f }, { "buff", 0.762f }, { "comblvl", 0.000f }, { "tinehard", 0.700f }, { "tinedecay", 0.421f }, { "pipelvl", 0.000f }, { "pipereg", 1.000f }, { "pipeflue", 0.242f }, { "chiff", 0.572f }, { "pedal", 0.000f }, { "choirs", 0.000f }, { "actlvl", 0.208f }, { "acttype", 2.000f }, { "actvar", 0.422f }, { "bglvl", 0.000f }, { "space", 1.000f }, { "echotype", 2.000f }, { "roomtone", 0.000f }, { "trim", 1.4f }, { "sand", 0.000f }, { "grainms", 119.160f }, { "density", 1.041f }, { "scatter", 0.369f }, { "gpitch", 8.932f }, { "freeze", 0.000f }, { "figures", 0.000f }, { "sing", 0.000f }, { "janissary", 0.000f }, { "janmode", 1.000f }, { "combstyle", 0.000f }, { "janinst", 1.000f }, { "echodiv", 0.000f }, { "echowarp", 0.000f }, { "trumpet", 0.000f }, { "treadle", 0.531f }, { "florid", 1.000f }, { "pendamt", 0.000f }, { "pendrate", 0.136f }, { "pendlen", 0.995f }, { "pendswing", 0.768f }, { "orramt", 0.000f }, { "orryear", 2.654f }, { "idle", 0.000f }, { "echo", 0.000f }, { "echotime", 47.333f }, { "pedalnoise", 0.000f }, { "barrels", 0.000f }, { "seqmode", 0.000f }, { "chance", 0.903f }, { "every", 6.000f }, { "gradus", 3.000f }, { "bdepth", 0.265f }, { "arkon", 0.000f }, { "strict", 1.000f }, { "syllable", 1.000f }, { "arkdepth", 0.198f }, { "temper", 1.000f }, { "homekey", 0.000f }, { "level", 0.800f }, { "third", 0.350f }, { "revmix", 0.731f }, { "revdecay", 4.664f } } },
            { "Vitra", "Patera", { { "pressure", 0.475f }, { "moisture", 0.290f }, { "grit", 0.500f }, { "bowspeed", 0.742f }, { "morph", 0.000f }, { "thickness", 0.896f }, { "stiffness", 0.248f }, { "drift", 0.409f }, { "driftrate", 1.421f }, { "resonance", 0.704f }, { "attack", 0.227f }, { "release", 1.169f }, { "case", 0.188f }, { "bray", 0.017f }, { "chladni", 0.452f }, { "laybell", 0.000f }, { "laymemb", 0.000f }, { "layrod", 0.000f }, { "laytongue", 0.000f }, { "chexp", 2.149f }, { "vowel", 0.899f }, { "swell", 4.000f }, { "overlvl", 3.912f }, { "dronelvl", 0.000f }, { "dronenote", 6.000f }, { "droneoct", 1.000f }, { "dronefifth", 0.000f }, { "dronewidth", 0.644f }, { "dronedepth", 0.219f }, { "glasslvl", 0.957f }, { "jacklvl", 0.000f }, { "pluckpos", 0.345f }, { "quill", 0.011f }, { "buff", 0.587f }, { "comblvl", 0.000f }, { "tinehard", 0.646f }, { "tinedecay", 4.639f }, { "pipelvl", 0.000f }, { "pipereg", 1.000f }, { "pipeflue", 0.098f }, { "chiff", 0.125f }, { "pedal", 0.000f }, { "choirs", 1.000f }, { "actlvl", 0.000f }, { "acttype", 2.000f }, { "actvar", 0.001f }, { "bglvl", 0.000f }, { "space", 2.000f }, { "echotype", 1.000f }, { "roomtone", 0.000f }, { "trim", 0.2f }, { "sand", 0.000f }, { "grainms", 87.187f }, { "density", 19.374f }, { "scatter", 0.515f }, { "gpitch", 11.650f }, { "freeze", 0.000f }, { "figures", 0.000f }, { "sing", 0.000f }, { "janissary", 0.000f }, { "janmode", 1.000f }, { "combstyle", 0.000f }, { "janinst", 3.000f }, { "echodiv", 0.000f }, { "echowarp", 0.000f }, { "trumpet", 0.000f }, { "treadle", 0.258f }, { "florid", 1.000f }, { "pendamt", 0.000f }, { "pendrate", 3.279f }, { "pendlen", 0.732f }, { "pendswing", 0.912f }, { "orramt", 0.000f }, { "orryear", 9.184f }, { "idle", 0.000f }, { "echo", 0.000f }, { "echotime", 676.357f }, { "pedalnoise", 0.000f }, { "barrels", 0.000f }, { "seqmode", 1.000f }, { "chance", 0.851f }, { "every", 7.000f }, { "gradus", 8.000f }, { "bdepth", 0.570f }, { "arkon", 0.000f }, { "strict", 1.000f }, { "syllable", 0.000f }, { "arkdepth", 0.859f }, { "temper", 2.000f }, { "homekey", 6.000f }, { "level", 0.800f }, { "third", 0.080f }, { "revmix", 0.186f }, { "revdecay", 5.506f } } },
            { "Vitra", "Bulla", { { "pressure", 0.216f }, { "moisture", 0.700f }, { "grit", 0.022f }, { "bowspeed", 0.511f }, { "morph", 1.004f }, { "thickness", 0.496f }, { "stiffness", 0.444f }, { "drift", 0.212f }, { "driftrate", 0.382f }, { "resonance", 0.850f }, { "attack", 0.101f }, { "release", 4.377f }, { "case", 0.254f }, { "bray", 0.288f }, { "chladni", 0.250f }, { "laybell", 0.000f }, { "laymemb", 0.000f }, { "layrod", 0.000f }, { "laytongue", 0.000f }, { "chexp", 1.639f }, { "vowel", -0.867f }, { "swell", 4.000f }, { "overlvl", 0.509f }, { "dronelvl", 0.000f }, { "dronenote", 1.000f }, { "droneoct", 2.000f }, { "dronefifth", 1.000f }, { "dronewidth", 0.050f }, { "dronedepth", 0.682f }, { "glasslvl", 0.938f }, { "jacklvl", 0.000f }, { "pluckpos", 0.265f }, { "quill", 0.962f }, { "buff", 0.984f }, { "comblvl", 0.000f }, { "tinehard", 0.508f }, { "tinedecay", 0.593f }, { "pipelvl", 0.000f }, { "pipereg", 0.000f }, { "pipeflue", 0.895f }, { "chiff", 0.347f }, { "pedal", 0.000f }, { "choirs", 0.000f }, { "actlvl", 0.000f }, { "acttype", 2.000f }, { "actvar", 0.065f }, { "bglvl", 0.000f }, { "space", 4.000f }, { "echotype", 2.000f }, { "roomtone", 0.000f }, { "trim", 5.8f }, { "sand", 0.000f }, { "grainms", 21.111f }, { "density", 15.056f }, { "scatter", 0.702f }, { "gpitch", 2.936f }, { "freeze", 0.000f }, { "figures", 0.000f }, { "sing", 0.000f }, { "janissary", 0.000f }, { "janmode", 1.000f }, { "combstyle", 0.000f }, { "janinst", 3.000f }, { "echodiv", 0.000f }, { "echowarp", 0.000f }, { "trumpet", 0.000f }, { "treadle", 0.811f }, { "florid", 0.000f }, { "pendamt", 0.000f }, { "pendrate", 0.489f }, { "pendlen", 1.900f }, { "pendswing", 0.586f }, { "orramt", 0.000f }, { "orryear", 11.287f }, { "idle", 0.000f }, { "echo", 0.000f }, { "echotime", 300.574f }, { "pedalnoise", 0.000f }, { "barrels", 0.000f }, { "seqmode", 1.000f }, { "chance", 0.564f }, { "every", 2.000f }, { "gradus", 9.000f }, { "bdepth", 0.410f }, { "arkon", 0.000f }, { "strict", 1.000f }, { "syllable", 2.000f }, { "arkdepth", 0.988f }, { "temper", 0.000f }, { "homekey", 1.000f }, { "level", 0.800f }, { "third", 0.027f }, { "revmix", 0.467f }, { "revdecay", 10.450f } } },
            { "Vitra", "Lenticula", { { "pressure", 0.044f }, { "moisture", 0.856f }, { "grit", 0.500f }, { "bowspeed", 0.661f }, { "morph", 1.083f }, { "thickness", 0.291f }, { "stiffness", 0.303f }, { "drift", 0.917f }, { "driftrate", 1.633f }, { "resonance", 0.845f }, { "attack", 0.532f }, { "release", 3.942f }, { "case", 0.163f }, { "bray", 0.049f }, { "chladni", 0.250f }, { "laybell", 0.000f }, { "laymemb", 0.000f }, { "layrod", 0.000f }, { "laytongue", 0.000f }, { "chexp", 2.034f }, { "vowel", -0.148f }, { "swell", 6.000f }, { "overlvl", 1.034f }, { "dronelvl", 0.000f }, { "dronenote", 7.000f }, { "droneoct", 3.000f }, { "dronefifth", 0.000f }, { "dronewidth", 0.371f }, { "dronedepth", 0.779f }, { "glasslvl", 0.847f }, { "jacklvl", 0.000f }, { "pluckpos", 0.105f }, { "quill", 0.603f }, { "buff", 0.111f }, { "comblvl", 0.000f }, { "tinehard", 0.152f }, { "tinedecay", 6.391f }, { "pipelvl", 0.000f }, { "pipereg", 1.000f }, { "pipeflue", 0.471f }, { "chiff", 0.833f }, { "pedal", 0.000f }, { "choirs", 1.000f }, { "actlvl", 0.000f }, { "acttype", 4.000f }, { "actvar", 0.023f }, { "bglvl", 0.000f }, { "space", 4.000f }, { "echotype", 0.000f }, { "roomtone", 0.000f }, { "trim", 8.150f }, { "sand", 0.000f }, { "grainms", 63.989f }, { "density", 1.115f }, { "scatter", 0.050f }, { "gpitch", 9.989f }, { "freeze", 0.000f }, { "figures", 0.000f }, { "sing", 0.000f }, { "janissary", 0.000f }, { "janmode", 1.000f }, { "combstyle", 0.000f }, { "janinst", 3.000f }, { "echodiv", 0.000f }, { "echowarp", 0.000f }, { "trumpet", 0.000f }, { "treadle", 0.379f }, { "florid", 1.000f }, { "pendamt", 0.000f }, { "pendrate", 3.493f }, { "pendlen", 0.975f }, { "pendswing", 0.996f }, { "orramt", 0.000f }, { "orryear", 97.785f }, { "idle", 0.000f }, { "echo", 0.000f }, { "echotime", 40.048f }, { "pedalnoise", 0.000f }, { "barrels", 0.000f }, { "seqmode", 1.000f }, { "chance", 0.915f }, { "every", 6.000f }, { "gradus", 7.000f }, { "bdepth", 0.385f }, { "arkon", 0.000f }, { "strict", 1.000f }, { "syllable", 1.000f }, { "arkdepth", 0.990f }, { "temper", 0.000f }, { "homekey", 7.000f }, { "level", 0.800f }, { "third", 0.350f }, { "revmix", 0.782f }, { "revdecay", 3.169f } } },
            { "Vitra", "Crystallus", { { "resonance", 0.7f }, { "drift", 0.3f }, { "grit", 0.35f }, { "pressure", 0.6f }, { "chladni", 0.75f }, { "trim", -0.2f } } },
            { "Vitra", "Pocillum", { { "pressure", 0.325f }, { "moisture", 0.819f }, { "grit", 0.305f }, { "bowspeed", 0.139f }, { "morph", 0.000f }, { "thickness", 0.243f }, { "stiffness", 0.259f }, { "drift", 0.859f }, { "driftrate", 1.060f }, { "resonance", 0.063f }, { "attack", 0.115f }, { "release", 1.730f }, { "case", 0.061f }, { "bray", 0.455f }, { "chladni", 0.674f }, { "laybell", 0.000f }, { "laymemb", 0.000f }, { "layrod", 0.000f }, { "laytongue", 0.000f }, { "chexp", 1.860f }, { "vowel", 0.043f }, { "swell", 14.198f }, { "overlvl", 3.972f }, { "dronelvl", 0.000f }, { "dronenote", 1.000f }, { "droneoct", 2.000f }, { "dronefifth", 0.000f }, { "dronewidth", 0.658f }, { "dronedepth", 0.673f }, { "glasslvl", 0.993f }, { "jacklvl", 0.000f }, { "pluckpos", 0.482f }, { "quill", 0.658f }, { "buff", 0.418f }, { "comblvl", 0.000f }, { "tinehard", 0.477f }, { "tinedecay", 1.291f }, { "pipelvl", 0.000f }, { "pipereg", 2.000f }, { "pipeflue", 0.567f }, { "chiff", 0.987f }, { "pedal", 0.000f }, { "choirs", 2.000f }, { "actlvl", 0.000f }, { "acttype", 2.000f }, { "actvar", 0.377f }, { "bglvl", 0.000f }, { "space", 1.000f }, { "echotype", 0.000f }, { "roomtone", 0.000f }, { "trim", -0.5f }, { "sand", 0.000f }, { "grainms", 57.188f }, { "density", 67.169f }, { "scatter", 0.681f }, { "gpitch", 1.510f }, { "freeze", 0.000f }, { "figures", 0.000f }, { "sing", 0.000f }, { "janissary", 0.000f }, { "janmode", 1.000f }, { "combstyle", 0.000f }, { "janinst", 2.000f }, { "echodiv", 0.000f }, { "echowarp", 0.000f }, { "trumpet", 0.000f }, { "treadle", 0.942f }, { "florid", 0.000f }, { "pendamt", 0.000f }, { "pendrate", 3.087f }, { "pendlen", 1.490f }, { "pendswing", 0.586f }, { "orramt", 0.000f }, { "orryear", 22.410f }, { "idle", 0.000f }, { "echo", 0.000f }, { "echotime", 202.944f }, { "pedalnoise", 0.000f }, { "barrels", 0.000f }, { "seqmode", 1.000f }, { "chance", 0.762f }, { "every", 7.000f }, { "gradus", 8.000f }, { "bdepth", 0.273f }, { "arkon", 0.000f }, { "strict", 1.000f }, { "syllable", 2.000f }, { "arkdepth", 0.692f }, { "temper", 2.000f }, { "homekey", 6.000f }, { "level", 0.800f }, { "third", 0.048f }, { "revmix", 0.025f }, { "revdecay", 4.508f } } },
            { "Vitra", "Vitrum", { { "pressure", 0.22f }, { "moisture", 1.0f }, { "grit", 0.05f }, { "resonance", 0.8f }, { "drift", 0.2f }, { "attack", 1.5f }, { "release", 3.0f }, { "trim", 4.2f } } },
            { "Vitra", "Glacies", { { "pressure", 0.402f }, { "moisture", 0.634f }, { "grit", 0.479f }, { "bowspeed", 0.794f }, { "morph", 0.923f }, { "thickness", 0.382f }, { "stiffness", 0.733f }, { "drift", 0.454f }, { "driftrate", 0.077f }, { "resonance", 0.176f }, { "attack", 0.748f }, { "release", 1.124f }, { "case", 0.981f }, { "bray", 0.210f }, { "chladni", 0.112f }, { "laybell", 0.000f }, { "laymemb", 0.000f }, { "layrod", 0.000f }, { "laytongue", 0.000f }, { "chexp", 2.089f }, { "vowel", -0.223f }, { "swell", 6.000f }, { "overlvl", 2.228f }, { "dronelvl", 0.000f }, { "dronenote", 3.000f }, { "droneoct", 4.000f }, { "dronefifth", 1.000f }, { "dronewidth", 0.162f }, { "dronedepth", 0.889f }, { "glasslvl", 0.902f }, { "jacklvl", 0.000f }, { "pluckpos", 0.317f }, { "quill", 0.166f }, { "buff", 0.265f }, { "comblvl", 0.000f }, { "tinehard", 0.700f }, { "tinedecay", 7.987f }, { "pipelvl", 0.000f }, { "pipereg", 2.000f }, { "pipeflue", 0.087f }, { "chiff", 0.258f }, { "pedal", 0.000f }, { "choirs", 2.000f }, { "actlvl", 0.000f }, { "acttype", 2.000f }, { "actvar", 0.518f }, { "bglvl", 0.000f }, { "space", 2.000f }, { "echotype", 1.000f }, { "roomtone", 0.000f }, { "trim", -10.7f }, { "sand", 0.000f }, { "grainms", 141.454f }, { "density", 50.553f }, { "scatter", 0.139f }, { "gpitch", 3.389f }, { "freeze", 0.000f }, { "figures", 0.000f }, { "sing", 0.000f }, { "janissary", 0.000f }, { "janmode", 1.000f }, { "combstyle", 0.000f }, { "janinst", 4.000f }, { "echodiv", 0.000f }, { "echowarp", 0.000f }, { "trumpet", 0.000f }, { "treadle", 0.392f }, { "florid", 1.000f }, { "pendamt", 0.000f }, { "pendrate", 2.994f }, { "pendlen", 1.227f }, { "pendswing", 0.268f }, { "orramt", 0.000f }, { "orryear", 2.388f }, { "idle", 0.000f }, { "echo", 0.000f }, { "echotime", 195.085f }, { "pedalnoise", 0.000f }, { "barrels", 0.000f }, { "seqmode", 1.000f }, { "chance", 0.334f }, { "every", 7.000f }, { "gradus", 11.000f }, { "bdepth", 0.723f }, { "arkon", 0.000f }, { "strict", 1.000f }, { "syllable", 0.000f }, { "arkdepth", 0.319f }, { "temper", 1.000f }, { "homekey", 3.000f }, { "level", 0.800f }, { "third", 0.350f }, { "revmix", 0.194f }, { "revdecay", 11.041f } } },
            { "Vitra", "Scyphus", { { "pressure", 0.376f }, { "moisture", 0.673f }, { "grit", 0.017f }, { "bowspeed", 0.326f }, { "morph", 0.092f }, { "thickness", 0.158f }, { "stiffness", 0.749f }, { "drift", 0.664f }, { "driftrate", 0.174f }, { "resonance", 0.444f }, { "attack", 0.264f }, { "release", 4.317f }, { "case", 0.545f }, { "bray", 0.350f }, { "chladni", 0.144f }, { "laybell", 0.000f }, { "laymemb", 0.000f }, { "layrod", 0.000f }, { "laytongue", 0.000f }, { "chexp", 1.601f }, { "vowel", -0.591f }, { "swell", 8.000f }, { "overlvl", 1.687f }, { "dronelvl", 0.000f }, { "dronenote", 8.000f }, { "droneoct", 3.000f }, { "dronefifth", 1.000f }, { "dronewidth", 0.940f }, { "dronedepth", 0.133f }, { "glasslvl", 0.940f }, { "jacklvl", 0.000f }, { "pluckpos", 0.345f }, { "quill", 0.418f }, { "buff", 0.356f }, { "comblvl", 0.000f }, { "tinehard", 0.543f }, { "tinedecay", 2.342f }, { "pipelvl", 0.000f }, { "pipereg", 0.000f }, { "pipeflue", 0.312f }, { "chiff", 0.501f }, { "pedal", 0.000f }, { "choirs", 0.000f }, { "actlvl", 0.275f }, { "acttype", 0.000f }, { "actvar", 0.877f }, { "bglvl", 0.000f }, { "space", 3.000f }, { "echotype", 2.000f }, { "roomtone", 0.000f }, { "trim", -3.4f }, { "sand", 0.000f }, { "grainms", 380.913f }, { "density", 53.802f }, { "scatter", 0.166f }, { "gpitch", 4.469f }, { "freeze", 0.000f }, { "figures", 0.000f }, { "sing", 0.000f }, { "janissary", 0.000f }, { "janmode", 1.000f }, { "combstyle", 0.000f }, { "janinst", 4.000f }, { "echodiv", 0.000f }, { "echowarp", 0.000f }, { "trumpet", 0.000f }, { "treadle", 0.110f }, { "florid", 0.000f }, { "pendamt", 0.000f }, { "pendrate", 2.664f }, { "pendlen", 0.604f }, { "pendswing", 0.708f }, { "orramt", 0.000f }, { "orryear", 2.032f }, { "idle", 0.000f }, { "echo", 0.000f }, { "echotime", 42.623f }, { "pedalnoise", 0.000f }, { "barrels", 0.000f }, { "seqmode", 1.000f }, { "chance", 0.357f }, { "every", 6.000f }, { "gradus", 5.000f }, { "bdepth", 0.158f }, { "arkon", 0.000f }, { "strict", 1.000f }, { "syllable", 0.000f }, { "arkdepth", 0.839f }, { "temper", 2.000f }, { "homekey", 8.000f }, { "level", 0.800f }, { "third", 0.065f }, { "revmix", 0.075f }, { "revdecay", 4.203f } } },
            { "Vitra", "Stilla", { { "pressure", 0.331f }, { "moisture", 0.428f }, { "grit", 0.500f }, { "bowspeed", 0.077f }, { "morph", 0.684f }, { "thickness", 0.917f }, { "stiffness", 0.724f }, { "drift", 0.932f }, { "driftrate", 0.120f }, { "resonance", 0.249f }, { "attack", 0.001f }, { "release", 2.905f }, { "case", 0.245f }, { "bray", 0.350f }, { "chladni", 0.165f }, { "laybell", 0.392f }, { "laymemb", 0.000f }, { "layrod", 0.604f }, { "laytongue", 0.000f }, { "chexp", 2.026f }, { "vowel", -0.212f }, { "swell", 3.000f }, { "overlvl", 3.109f }, { "dronelvl", 0.000f }, { "dronenote", 0.000f }, { "droneoct", 3.000f }, { "dronefifth", 0.000f }, { "dronewidth", 0.058f }, { "dronedepth", 0.088f }, { "glasslvl", 0.865f }, { "jacklvl", 0.000f }, { "pluckpos", 0.294f }, { "quill", 0.344f }, { "buff", 0.849f }, { "comblvl", 0.000f }, { "tinehard", 0.062f }, { "tinedecay", 4.687f }, { "pipelvl", 0.000f }, { "pipereg", 0.000f }, { "pipeflue", 0.029f }, { "chiff", 0.007f }, { "pedal", 0.000f }, { "choirs", 1.000f }, { "actlvl", 0.000f }, { "acttype", 2.000f }, { "actvar", 0.370f }, { "bglvl", 0.000f }, { "space", 5.000f }, { "echotype", 1.000f }, { "roomtone", 0.000f }, { "trim", 9.9f }, { "sand", 0.000f }, { "grainms", 19.261f }, { "density", 5.658f }, { "scatter", 0.507f }, { "gpitch", 11.629f }, { "freeze", 0.000f }, { "figures", 0.000f }, { "sing", 0.000f }, { "janissary", 0.000f }, { "janmode", 1.000f }, { "combstyle", 0.000f }, { "janinst", 2.000f }, { "echodiv", 0.000f }, { "echowarp", 0.000f }, { "trumpet", 0.000f }, { "treadle", 0.852f }, { "florid", 0.000f }, { "pendamt", 0.000f }, { "pendrate", 0.669f }, { "pendlen", 1.822f }, { "pendswing", 0.441f }, { "orramt", 0.000f }, { "orryear", 222.332f }, { "idle", 0.000f }, { "echo", 0.000f }, { "echotime", 309.241f }, { "pedalnoise", 0.000f }, { "barrels", 0.000f }, { "seqmode", 1.000f }, { "chance", 0.900f }, { "every", 5.000f }, { "gradus", 7.000f }, { "bdepth", 0.869f }, { "arkon", 0.000f }, { "strict", 1.000f }, { "syllable", 0.000f }, { "arkdepth", 0.043f }, { "temper", 1.000f }, { "homekey", 0.000f }, { "level", 0.800f }, { "third", 0.078f }, { "revmix", 0.856f }, { "revdecay", 0.563f } } },
            { "Vitra", "Specularis", { { "chladni", 0.6f }, { "morph", 0.5f }, { "attack", 0.001f }, { "release", 0.25f }, { "bowspeed", 1.0f }, { "pressure", 0.9f }, { "grit", 0.8f }, { "resonance", 0.85f }, { "trim", -3.1f } } },
            { "Vitra", "Lagena", { { "pressure", 0.417f }, { "moisture", 0.709f }, { "grit", 0.292f }, { "bowspeed", 0.994f }, { "morph", 0.075f }, { "thickness", 0.523f }, { "stiffness", 0.711f }, { "drift", 0.887f }, { "driftrate", 2.810f }, { "resonance", 0.908f }, { "attack", 0.767f }, { "release", 2.796f }, { "case", 0.870f }, { "bray", 0.571f }, { "chladni", 0.023f }, { "laybell", 0.000f }, { "laymemb", 0.000f }, { "layrod", 0.000f }, { "laytongue", 0.000f }, { "chexp", 2.051f }, { "vowel", 0.315f }, { "swell", 3.000f }, { "overlvl", 1.597f }, { "dronelvl", 0.000f }, { "dronenote", 1.000f }, { "droneoct", 2.000f }, { "dronefifth", 0.000f }, { "dronewidth", 0.863f }, { "dronedepth", 0.914f }, { "glasslvl", 0.952f }, { "jacklvl", 0.000f }, { "pluckpos", 0.347f }, { "quill", 0.113f }, { "buff", 0.812f }, { "comblvl", 0.000f }, { "tinehard", 0.364f }, { "tinedecay", 5.912f }, { "pipelvl", 0.000f }, { "pipereg", 1.000f }, { "pipeflue", 0.717f }, { "chiff", 0.609f }, { "pedal", 0.000f }, { "choirs", 1.000f }, { "actlvl", 0.000f }, { "acttype", 1.000f }, { "actvar", 0.725f }, { "bglvl", 0.000f }, { "space", 1.000f }, { "echotype", 2.000f }, { "roomtone", 0.000f }, { "trim", -2.0f }, { "sand", 0.000f }, { "grainms", 233.465f }, { "density", 24.099f }, { "scatter", 0.810f }, { "gpitch", 2.009f }, { "freeze", 0.000f }, { "figures", 0.000f }, { "sing", 0.000f }, { "janissary", 0.000f }, { "janmode", 1.000f }, { "combstyle", 0.000f }, { "janinst", 1.000f }, { "echodiv", 0.000f }, { "echowarp", 0.000f }, { "trumpet", 0.000f }, { "treadle", 0.859f }, { "florid", 0.000f }, { "pendamt", 0.000f }, { "pendrate", 0.336f }, { "pendlen", 1.179f }, { "pendswing", 0.853f }, { "orramt", 0.000f }, { "orryear", 20.485f }, { "idle", 0.000f }, { "echo", 0.000f }, { "echotime", 1370.226f }, { "pedalnoise", 0.000f }, { "barrels", 0.000f }, { "seqmode", 1.000f }, { "chance", 0.587f }, { "every", 6.000f }, { "gradus", 9.000f }, { "bdepth", 0.953f }, { "arkon", 0.000f }, { "strict", 1.000f }, { "syllable", 1.000f }, { "arkdepth", 0.288f }, { "temper", 1.000f }, { "homekey", 3.000f }, { "level", 0.800f }, { "third", 0.644f }, { "revmix", 0.684f }, { "revdecay", 0.591f } } },
            { "Vitra", "Calix", { { "pressure", 0.872f }, { "moisture", 0.972f }, { "grit", 0.040f }, { "bowspeed", 0.230f }, { "morph", 0.091f }, { "thickness", 0.951f }, { "stiffness", 0.979f }, { "drift", 0.011f }, { "driftrate", 0.233f }, { "resonance", 0.238f }, { "attack", 1.315f }, { "release", 1.165f }, { "case", 0.357f }, { "bray", 0.350f }, { "chladni", 0.065f }, { "laybell", 0.000f }, { "laymemb", 0.000f }, { "layrod", 0.000f }, { "laytongue", 0.000f }, { "chexp", 2.226f }, { "vowel", -0.116f }, { "swell", 4.000f }, { "overlvl", 0.547f }, { "dronelvl", 0.000f }, { "dronenote", 11.000f }, { "droneoct", 2.000f }, { "dronefifth", 0.000f }, { "dronewidth", 0.138f }, { "dronedepth", 0.306f }, { "glasslvl", 0.958f }, { "jacklvl", 0.000f }, { "pluckpos", 0.461f }, { "quill", 0.115f }, { "buff", 0.390f }, { "comblvl", 0.000f }, { "tinehard", 0.091f }, { "tinedecay", 6.104f }, { "pipelvl", 0.000f }, { "pipereg", 1.000f }, { "pipeflue", 0.358f }, { "chiff", 0.112f }, { "pedal", 0.000f }, { "choirs", 1.000f }, { "actlvl", 0.177f }, { "acttype", 3.000f }, { "actvar", 0.361f }, { "bglvl", 0.000f }, { "space", 3.000f }, { "echotype", 2.000f }, { "roomtone", 0.000f }, { "trim", 4.2f }, { "sand", 0.000f }, { "grainms", 20.487f }, { "density", 31.129f }, { "scatter", 0.333f }, { "gpitch", 3.057f }, { "freeze", 0.000f }, { "figures", 0.000f }, { "sing", 0.000f }, { "janissary", 0.000f }, { "janmode", 1.000f }, { "combstyle", 0.000f }, { "janinst", 3.000f }, { "echodiv", 0.000f }, { "echowarp", 0.000f }, { "trumpet", 0.000f }, { "treadle", 0.676f }, { "florid", 1.000f }, { "pendamt", 0.000f }, { "pendrate", 0.805f }, { "pendlen", 1.543f }, { "pendswing", 0.243f }, { "orramt", 0.000f }, { "orryear", 13.822f }, { "idle", 0.000f }, { "echo", 0.000f }, { "echotime", 114.330f }, { "pedalnoise", 0.000f }, { "barrels", 0.000f }, { "seqmode", 1.000f }, { "chance", 0.492f }, { "every", 4.000f }, { "gradus", 3.000f }, { "bdepth", 0.455f }, { "arkon", 0.000f }, { "strict", 1.000f }, { "syllable", 1.000f }, { "arkdepth", 0.253f }, { "temper", 1.000f }, { "homekey", 11.000f }, { "level", 0.800f }, { "third", 0.350f }, { "revmix", 0.941f }, { "revdecay", 9.226f } } },
            { "Vitra", "Selenites", { { "jacklvl", 0.7f }, { "quill", 0.7f }, { "glasslvl", 0.8f }, { "trim", -4.3f } } },
            { "Vitra", "Cyathus", { { "pressure", 0.513f }, { "moisture", 0.012f }, { "grit", 0.724f }, { "bowspeed", 0.810f }, { "morph", 2.491f }, { "thickness", 0.885f }, { "stiffness", 0.394f }, { "drift", 0.060f }, { "driftrate", 0.066f }, { "resonance", 0.527f }, { "attack", 0.015f }, { "release", 0.019f }, { "case", 0.721f }, { "bray", 0.002f }, { "chladni", 0.995f }, { "laybell", 0.000f }, { "laymemb", 0.000f }, { "layrod", 0.762f }, { "laytongue", 0.943f }, { "chexp", 1.436f }, { "vowel", -0.038f }, { "swell", 10.065f }, { "overlvl", 1.782f }, { "dronelvl", 0.000f }, { "dronenote", 9.000f }, { "droneoct", 4.000f }, { "dronefifth", 1.000f }, { "dronewidth", 0.468f }, { "dronedepth", 0.334f }, { "glasslvl", 0.823f }, { "jacklvl", 0.000f }, { "pluckpos", 0.185f }, { "quill", 0.839f }, { "buff", 0.478f }, { "comblvl", 0.000f }, { "tinehard", 0.867f }, { "tinedecay", 2.252f }, { "pipelvl", 0.000f }, { "pipereg", 1.000f }, { "pipeflue", 0.237f }, { "chiff", 0.072f }, { "pedal", 0.000f }, { "choirs", 1.000f }, { "actlvl", 0.000f }, { "acttype", 1.000f }, { "actvar", 0.321f }, { "bglvl", 0.000f }, { "space", 2.000f }, { "echotype", 1.000f }, { "roomtone", 0.000f }, { "trim", -8.573f }, { "sand", 0.000f }, { "grainms", 101.820f }, { "density", 31.747f }, { "scatter", 0.967f }, { "gpitch", 4.060f }, { "freeze", 0.000f }, { "figures", 0.000f }, { "sing", 0.000f }, { "janissary", 0.000f }, { "janmode", 1.000f }, { "combstyle", 0.000f }, { "janinst", 0.000f }, { "echodiv", 0.000f }, { "echowarp", 0.000f }, { "trumpet", 0.000f }, { "treadle", 0.592f }, { "florid", 1.000f }, { "pendamt", 0.000f }, { "pendrate", 1.567f }, { "pendlen", 1.041f }, { "pendswing", 0.669f }, { "orramt", 0.000f }, { "orryear", 90.830f }, { "idle", 0.000f }, { "echo", 0.000f }, { "echotime", 262.750f }, { "pedalnoise", 0.000f }, { "barrels", 0.000f }, { "seqmode", 0.000f }, { "chance", 0.955f }, { "every", 1.000f }, { "gradus", 6.000f }, { "bdepth", 0.448f }, { "arkon", 0.000f }, { "strict", 1.000f }, { "syllable", 1.000f }, { "arkdepth", 0.134f }, { "temper", 1.000f }, { "homekey", 0.000f }, { "level", 0.800f }, { "third", 0.362f }, { "revmix", 0.126f }, { "revdecay", 9.852f } } },
            { "Vitra", "Phiala", { { "pressure", 0.544f }, { "moisture", 0.539f }, { "grit", 0.229f }, { "bowspeed", 0.610f }, { "morph", 0.006f }, { "thickness", 0.409f }, { "stiffness", 0.562f }, { "drift", 0.478f }, { "driftrate", 1.171f }, { "resonance", 0.089f }, { "attack", 0.319f }, { "release", 1.616f }, { "case", 0.995f }, { "bray", 0.132f }, { "chladni", 0.098f }, { "laybell", 0.000f }, { "laymemb", 0.000f }, { "layrod", 0.000f }, { "laytongue", 0.000f }, { "chexp", 1.984f }, { "vowel", -0.387f }, { "swell", 2.000f }, { "overlvl", 0.710f }, { "dronelvl", 0.000f }, { "dronenote", 9.000f }, { "droneoct", 2.000f }, { "dronefifth", 1.000f }, { "dronewidth", 0.886f }, { "dronedepth", 0.492f }, { "glasslvl", 0.812f }, { "jacklvl", 0.000f }, { "pluckpos", 0.467f }, { "quill", 0.237f }, { "buff", 0.159f }, { "comblvl", 0.000f }, { "tinehard", 0.703f }, { "tinedecay", 7.681f }, { "pipelvl", 0.000f }, { "pipereg", 2.000f }, { "pipeflue", 0.564f }, { "chiff", 0.783f }, { "pedal", 0.000f }, { "choirs", 2.000f }, { "actlvl", 0.227f }, { "acttype", 3.000f }, { "actvar", 0.912f }, { "bglvl", 0.000f }, { "space", 4.000f }, { "echotype", 2.000f }, { "roomtone", 0.000f }, { "trim", -10.4f }, { "sand", 0.000f }, { "grainms", 38.271f }, { "density", 2.338f }, { "scatter", 0.354f }, { "gpitch", 5.745f }, { "freeze", 0.000f }, { "figures", 0.000f }, { "sing", 0.000f }, { "janissary", 0.000f }, { "janmode", 1.000f }, { "combstyle", 0.000f }, { "janinst", 2.000f }, { "echodiv", 0.000f }, { "echowarp", 0.000f }, { "trumpet", 0.000f }, { "treadle", 0.259f }, { "florid", 1.000f }, { "pendamt", 0.000f }, { "pendrate", 0.907f }, { "pendlen", 1.129f }, { "pendswing", 0.878f }, { "orramt", 0.000f }, { "orryear", 229.087f }, { "idle", 0.000f }, { "echo", 0.000f }, { "echotime", 85.197f }, { "pedalnoise", 0.000f }, { "barrels", 0.000f }, { "seqmode", 1.000f }, { "chance", 0.134f }, { "every", 1.000f }, { "gradus", 10.000f }, { "bdepth", 0.385f }, { "arkon", 0.000f }, { "strict", 1.000f }, { "syllable", 1.000f }, { "arkdepth", 0.419f }, { "temper", 0.000f }, { "homekey", 7.000f }, { "level", 0.800f }, { "third", 0.823f }, { "revmix", 0.310f }, { "revdecay", 2.059f } } },
            { "Vitra", "Gutta", { { "pressure", 0.350f }, { "moisture", 0.412f }, { "grit", 0.500f }, { "bowspeed", 0.533f }, { "morph", 0.963f }, { "thickness", 0.079f }, { "stiffness", 0.163f }, { "drift", 0.463f }, { "driftrate", 2.685f }, { "resonance", 0.254f }, { "attack", 0.963f }, { "release", 3.506f }, { "case", 0.974f }, { "bray", 0.350f }, { "chladni", 0.250f }, { "laybell", 0.000f }, { "laymemb", 0.000f }, { "layrod", 0.000f }, { "laytongue", 0.000f }, { "chexp", 1.462f }, { "vowel", 0.147f }, { "swell", 3.000f }, { "overlvl", 2.939f }, { "dronelvl", 0.000f }, { "dronenote", 10.000f }, { "droneoct", 2.000f }, { "dronefifth", 1.000f }, { "dronewidth", 0.141f }, { "dronedepth", 0.974f }, { "glasslvl", 0.956f }, { "jacklvl", 0.000f }, { "pluckpos", 0.088f }, { "quill", 0.614f }, { "buff", 0.206f }, { "comblvl", 0.000f }, { "tinehard", 0.700f }, { "tinedecay", 2.889f }, { "pipelvl", 0.000f }, { "pipereg", 2.000f }, { "pipeflue", 0.968f }, { "chiff", 0.952f }, { "pedal", 0.000f }, { "choirs", 0.000f }, { "actlvl", 0.000f }, { "acttype", 0.000f }, { "actvar", 0.161f }, { "bglvl", 0.000f }, { "space", 1.000f }, { "echotype", 1.000f }, { "roomtone", 0.000f }, { "trim", -5.5f }, { "sand", 0.000f }, { "grainms", 208.074f }, { "density", 29.556f }, { "scatter", 0.021f }, { "gpitch", 8.761f }, { "freeze", 0.000f }, { "figures", 0.000f }, { "sing", 0.000f }, { "janissary", 0.000f }, { "janmode", 1.000f }, { "combstyle", 0.000f }, { "janinst", 3.000f }, { "echodiv", 0.000f }, { "echowarp", 0.000f }, { "trumpet", 0.000f }, { "treadle", 0.544f }, { "florid", 0.000f }, { "pendamt", 0.000f }, { "pendrate", 2.580f }, { "pendlen", 0.966f }, { "pendswing", 0.185f }, { "orramt", 0.000f }, { "orryear", 3.716f }, { "idle", 0.000f }, { "echo", 0.000f }, { "echotime", 285.757f }, { "pedalnoise", 0.000f }, { "barrels", 0.000f }, { "seqmode", 1.000f }, { "chance", 0.133f }, { "every", 8.000f }, { "gradus", 6.000f }, { "bdepth", 0.018f }, { "arkon", 0.000f }, { "strict", 1.000f }, { "syllable", 1.000f }, { "arkdepth", 0.332f }, { "temper", 2.000f }, { "homekey", 10.000f }, { "level", 0.800f }, { "third", 0.350f }, { "revmix", 0.919f }, { "revdecay", 4.462f } } },
            { "Vitra", "Ampulla", { { "pressure", 0.859f }, { "moisture", 0.119f }, { "grit", 0.157f }, { "bowspeed", 0.519f }, { "morph", 0.136f }, { "thickness", 0.870f }, { "stiffness", 0.674f }, { "drift", 0.764f }, { "driftrate", 0.075f }, { "resonance", 0.481f }, { "attack", 0.453f }, { "release", 2.881f }, { "case", 0.875f }, { "bray", 0.593f }, { "chladni", 0.050f }, { "laybell", 0.000f }, { "laymemb", 0.000f }, { "layrod", 0.000f }, { "laytongue", 0.000f }, { "chexp", 2.110f }, { "vowel", 0.372f }, { "swell", 8.000f }, { "overlvl", 1.852f }, { "dronelvl", 0.000f }, { "dronenote", 10.000f }, { "droneoct", 4.000f }, { "dronefifth", 1.000f }, { "dronewidth", 0.325f }, { "dronedepth", 0.202f }, { "glasslvl", 0.894f }, { "jacklvl", 0.000f }, { "pluckpos", 0.441f }, { "quill", 0.071f }, { "buff", 0.486f }, { "comblvl", 0.000f }, { "tinehard", 0.188f }, { "tinedecay", 9.858f }, { "pipelvl", 0.000f }, { "pipereg", 2.000f }, { "pipeflue", 0.288f }, { "chiff", 0.030f }, { "pedal", 0.000f }, { "choirs", 1.000f }, { "actlvl", 0.000f }, { "acttype", 4.000f }, { "actvar", 0.741f }, { "bglvl", 0.000f }, { "space", 2.000f }, { "echotype", 2.000f }, { "roomtone", 0.000f }, { "trim", -4.2f }, { "sand", 0.000f }, { "grainms", 357.394f }, { "density", 1.472f }, { "scatter", 0.938f }, { "gpitch", 10.928f }, { "freeze", 0.000f }, { "figures", 0.000f }, { "sing", 0.000f }, { "janissary", 0.000f }, { "janmode", 1.000f }, { "combstyle", 0.000f }, { "janinst", 1.000f }, { "echodiv", 0.000f }, { "echowarp", 0.000f }, { "trumpet", 0.000f }, { "treadle", 0.772f }, { "florid", 0.000f }, { "pendamt", 0.000f }, { "pendrate", 1.059f }, { "pendlen", 1.341f }, { "pendswing", 0.137f }, { "orramt", 0.000f }, { "orryear", 19.942f }, { "idle", 0.000f }, { "echo", 0.000f }, { "echotime", 72.922f }, { "pedalnoise", 0.000f }, { "barrels", 0.000f }, { "seqmode", 1.000f }, { "chance", 0.849f }, { "every", 5.000f }, { "gradus", 5.000f }, { "bdepth", 0.701f }, { "arkon", 0.000f }, { "strict", 1.000f }, { "syllable", 1.000f }, { "arkdepth", 0.924f }, { "temper", 0.000f }, { "homekey", 2.000f }, { "level", 0.800f }, { "third", 0.510f }, { "revmix", 0.813f }, { "revdecay", 0.771f } } },
            { "Vitra", "Urceus", { { "pressure", 0.736f }, { "moisture", 0.093f }, { "grit", 0.350f }, { "bowspeed", 0.434f }, { "morph", 2.507f }, { "thickness", 0.870f }, { "stiffness", 0.667f }, { "drift", 0.575f }, { "driftrate", 1.566f }, { "resonance", 0.639f }, { "attack", 0.013f }, { "release", 1.104f }, { "case", 0.551f }, { "bray", 0.160f }, { "chladni", 0.250f }, { "laybell", 0.688f }, { "laymemb", 0.000f }, { "layrod", 0.890f }, { "laytongue", 0.000f }, { "chexp", 2.280f }, { "vowel", 0.018f }, { "swell", 4.000f }, { "overlvl", 2.494f }, { "dronelvl", 0.000f }, { "dronenote", 0.000f }, { "droneoct", 2.000f }, { "dronefifth", 0.000f }, { "dronewidth", 0.490f }, { "dronedepth", 0.158f }, { "glasslvl", 0.717f }, { "jacklvl", 0.000f }, { "pluckpos", 0.355f }, { "quill", 0.905f }, { "buff", 0.009f }, { "comblvl", 0.000f }, { "tinehard", 0.185f }, { "tinedecay", 3.567f }, { "pipelvl", 0.000f }, { "pipereg", 1.000f }, { "pipeflue", 0.231f }, { "chiff", 0.273f }, { "pedal", 0.000f }, { "choirs", 1.000f }, { "actlvl", 0.000f }, { "acttype", 4.000f }, { "actvar", 0.165f }, { "bglvl", 0.000f }, { "space", 4.000f }, { "echotype", 2.000f }, { "roomtone", 0.000f }, { "trim", 0.8f }, { "sand", 0.000f }, { "grainms", 174.686f }, { "density", 1.014f }, { "scatter", 0.809f }, { "gpitch", 6.101f }, { "freeze", 0.000f }, { "figures", 0.000f }, { "sing", 0.000f }, { "janissary", 0.000f }, { "janmode", 1.000f }, { "combstyle", 0.000f }, { "janinst", 0.000f }, { "echodiv", 0.000f }, { "echowarp", 0.000f }, { "trumpet", 0.000f }, { "treadle", 0.121f }, { "florid", 1.000f }, { "pendamt", 0.000f }, { "pendrate", 0.336f }, { "pendlen", 0.691f }, { "pendswing", 0.953f }, { "orramt", 0.000f }, { "orryear", 103.157f }, { "idle", 0.000f }, { "echo", 0.000f }, { "echotime", 1166.650f }, { "pedalnoise", 0.000f }, { "barrels", 0.000f }, { "seqmode", 1.000f }, { "chance", 0.149f }, { "every", 1.000f }, { "gradus", 4.000f }, { "bdepth", 0.145f }, { "arkon", 0.000f }, { "strict", 1.000f }, { "syllable", 2.000f }, { "arkdepth", 0.586f }, { "temper", 1.000f }, { "homekey", 0.000f }, { "level", 0.800f }, { "third", 0.350f }, { "revmix", 0.645f }, { "revdecay", 4.788f } } },
            { "Vitra", "Obsidianus", { { "morph", 0.2f }, { "grit", 1.0f }, { "moisture", 0.0f }, { "pressure", 0.95f }, { "bowspeed", 0.3f }, { "resonance", 0.4f }, { "drift", 0.1f }, { "trim", -3.2f } } },
            { "Metalla", "Lingula", { { "pressure", 0.010f }, { "moisture", 0.230f }, { "grit", 0.500f }, { "bowspeed", 0.278f }, { "morph", 2.649f }, { "thickness", 0.626f }, { "stiffness", 0.543f }, { "drift", 0.445f }, { "driftrate", 2.603f }, { "resonance", 0.825f }, { "attack", 0.009f }, { "release", 1.094f }, { "case", 0.273f }, { "bray", 0.350f }, { "chladni", 0.229f }, { "laybell", 0.000f }, { "laymemb", 0.000f }, { "layrod", 0.000f }, { "laytongue", 0.000f }, { "chexp", 2.122f }, { "vowel", -0.589f }, { "swell", 8.000f }, { "overlvl", 0.161f }, { "dronelvl", 0.000f }, { "dronenote", 0.000f }, { "droneoct", 3.000f }, { "dronefifth", 0.000f }, { "dronewidth", 0.426f }, { "dronedepth", 0.631f }, { "glasslvl", 0.012f }, { "jacklvl", 0.000f }, { "pluckpos", 0.449f }, { "quill", 0.680f }, { "buff", 0.518f }, { "comblvl", 0.755f }, { "tinehard", 0.637f }, { "tinedecay", 6.900f }, { "pipelvl", 0.000f }, { "pipereg", 1.000f }, { "pipeflue", 0.739f }, { "chiff", 0.736f }, { "pedal", 0.000f }, { "choirs", 1.000f }, { "actlvl", 0.123f }, { "acttype", 2.000f }, { "actvar", 0.151f }, { "bglvl", 0.000f }, { "space", 3.000f }, { "echotype", 1.000f }, { "roomtone", 0.000f }, { "trim", 5.9f }, { "sand", 0.000f }, { "grainms", 193.893f }, { "density", 54.584f }, { "scatter", 0.504f }, { "gpitch", 10.549f }, { "freeze", 0.000f }, { "figures", 0.000f }, { "sing", 0.000f }, { "janissary", 0.000f }, { "janmode", 1.000f }, { "combstyle", 0.000f }, { "janinst", 3.000f }, { "echodiv", 0.000f }, { "echowarp", 0.000f }, { "trumpet", 0.000f }, { "treadle", 0.497f }, { "florid", 0.000f }, { "pendamt", 0.000f }, { "pendrate", 2.279f }, { "pendlen", 1.040f }, { "pendswing", 0.226f }, { "orramt", 0.000f }, { "orryear", 72.147f }, { "idle", 0.000f }, { "echo", 0.000f }, { "echotime", 1291.054f }, { "pedalnoise", 0.000f }, { "barrels", 0.000f }, { "seqmode", 1.000f }, { "chance", 0.212f }, { "every", 4.000f }, { "gradus", 12.000f }, { "bdepth", 0.172f }, { "arkon", 0.000f }, { "strict", 1.000f }, { "syllable", 1.000f }, { "arkdepth", 0.887f }, { "temper", 1.000f }, { "homekey", 0.000f }, { "level", 0.800f }, { "third", 0.350f }, { "revmix", 0.727f }, { "revdecay", 4.736f } } },
            { "Metalla", "Tuba", { { "pressure", 0.708f }, { "moisture", 0.421f }, { "grit", 0.138f }, { "bowspeed", 0.504f }, { "morph", 2.840f }, { "thickness", 0.276f }, { "stiffness", 0.409f }, { "drift", 0.090f }, { "driftrate", 3.979f }, { "resonance", 0.312f }, { "attack", 0.008f }, { "release", 0.852f }, { "case", 0.944f }, { "bray", 0.350f }, { "chladni", 0.093f }, { "laybell", 0.000f }, { "laymemb", 0.000f }, { "layrod", 0.000f }, { "laytongue", 0.000f }, { "chexp", 1.776f }, { "vowel", -0.358f }, { "swell", 3.000f }, { "overlvl", 0.744f }, { "dronelvl", 0.000f }, { "dronenote", 0.000f }, { "droneoct", 4.000f }, { "dronefifth", 1.000f }, { "dronewidth", 0.261f }, { "dronedepth", 0.296f }, { "glasslvl", 0.032f }, { "jacklvl", 0.000f }, { "pluckpos", 0.337f }, { "quill", 0.427f }, { "buff", 0.857f }, { "comblvl", 0.616f }, { "tinehard", 0.091f }, { "tinedecay", 6.463f }, { "pipelvl", 0.000f }, { "pipereg", 1.000f }, { "pipeflue", 0.246f }, { "chiff", 0.714f }, { "pedal", 0.000f }, { "choirs", 0.000f }, { "actlvl", 0.253f }, { "acttype", 2.000f }, { "actvar", 0.577f }, { "bglvl", 0.000f }, { "space", 0.000f }, { "echotype", 2.000f }, { "roomtone", 0.000f }, { "trim", 7.9f }, { "sand", 0.000f }, { "grainms", 356.360f }, { "density", 9.110f }, { "scatter", 0.853f }, { "gpitch", 0.418f }, { "freeze", 0.000f }, { "figures", 0.000f }, { "sing", 0.000f }, { "janissary", 0.000f }, { "janmode", 1.000f }, { "combstyle", 0.000f }, { "janinst", 3.000f }, { "echodiv", 0.000f }, { "echowarp", 0.000f }, { "trumpet", 0.000f }, { "treadle", 0.154f }, { "florid", 0.000f }, { "pendamt", 0.000f }, { "pendrate", 0.323f }, { "pendlen", 1.107f }, { "pendswing", 0.336f }, { "orramt", 0.000f }, { "orryear", 10.023f }, { "idle", 0.000f }, { "echo", 0.000f }, { "echotime", 78.323f }, { "pedalnoise", 0.000f }, { "barrels", 0.000f }, { "seqmode", 0.000f }, { "chance", 0.991f }, { "every", 7.000f }, { "gradus", 5.000f }, { "bdepth", 0.062f }, { "arkon", 0.000f }, { "strict", 1.000f }, { "syllable", 1.000f }, { "arkdepth", 0.259f }, { "temper", 1.000f }, { "homekey", 0.000f }, { "level", 0.800f }, { "third", 0.350f }, { "revmix", 0.731f }, { "revdecay", 2.007f } } },
            { "Metalla", "Stannum", { { "glasslvl", 0.0f }, { "pipelvl", 1.0f }, { "pipeflue", 0.0f }, { "chiff", 0.8f }, { "space", 1.0f }, { "revmix", 0.3f }, { "trim", 7.6f } } },
            { "Metalla", "Bucina", { { "pressure", 0.031f }, { "moisture", 0.661f }, { "grit", 0.210f }, { "bowspeed", 0.891f }, { "morph", 0.155f }, { "thickness", 0.014f }, { "stiffness", 0.316f }, { "drift", 0.547f }, { "driftrate", 0.040f }, { "resonance", 0.079f }, { "attack", 0.005f }, { "release", 2.745f }, { "case", 0.257f }, { "bray", 0.350f }, { "chladni", 0.250f }, { "laybell", 0.000f }, { "laymemb", 0.000f }, { "layrod", 0.000f }, { "laytongue", 0.000f }, { "chexp", 1.680f }, { "vowel", 0.443f }, { "swell", 4.000f }, { "overlvl", 0.330f }, { "dronelvl", 0.000f }, { "dronenote", 0.000f }, { "droneoct", 2.000f }, { "dronefifth", 1.000f }, { "dronewidth", 0.593f }, { "dronedepth", 0.008f }, { "glasslvl", 0.233f }, { "jacklvl", 0.000f }, { "pluckpos", 0.351f }, { "quill", 0.605f }, { "buff", 0.017f }, { "comblvl", 0.198f }, { "tinehard", 0.247f }, { "tinedecay", 5.669f }, { "pipelvl", 0.000f }, { "pipereg", 2.000f }, { "pipeflue", 0.299f }, { "chiff", 0.471f }, { "pedal", 0.000f }, { "choirs", 1.000f }, { "actlvl", 0.000f }, { "acttype", 2.000f }, { "actvar", 0.623f }, { "bglvl", 0.000f }, { "space", 3.000f }, { "echotype", 3.000f }, { "roomtone", 0.000f }, { "trim", 2.4f }, { "sand", 0.000f }, { "grainms", 14.262f }, { "density", 2.685f }, { "scatter", 0.004f }, { "gpitch", 0.020f }, { "freeze", 0.000f }, { "figures", 0.000f }, { "sing", 0.000f }, { "janissary", 0.000f }, { "janmode", 1.000f }, { "combstyle", 0.975f }, { "janinst", 0.000f }, { "echodiv", 0.000f }, { "echowarp", 0.000f }, { "trumpet", 0.000f }, { "treadle", 0.999f }, { "florid", 1.000f }, { "pendamt", 0.000f }, { "pendrate", 0.153f }, { "pendlen", 1.987f }, { "pendswing", 0.634f }, { "orramt", 0.000f }, { "orryear", 235.213f }, { "idle", 0.000f }, { "echo", 0.000f }, { "echotime", 1367.611f }, { "pedalnoise", 0.000f }, { "barrels", 0.000f }, { "seqmode", 1.000f }, { "chance", 0.520f }, { "every", 5.000f }, { "gradus", 3.000f }, { "bdepth", 0.051f }, { "arkon", 0.000f }, { "strict", 1.000f }, { "syllable", 1.000f }, { "arkdepth", 0.856f }, { "temper", 1.000f }, { "homekey", 0.000f }, { "level", 0.800f }, { "third", 0.350f }, { "revmix", 0.265f }, { "revdecay", 2.368f } } },
            { "Metalla", "Lamina", { { "pressure", 0.589f }, { "moisture", 0.139f }, { "grit", 0.470f }, { "bowspeed", 0.543f }, { "morph", 2.913f }, { "thickness", 0.005f }, { "stiffness", 0.894f }, { "drift", 0.130f }, { "driftrate", 0.051f }, { "resonance", 0.774f }, { "attack", 0.377f }, { "release", 1.126f }, { "case", 0.117f }, { "bray", 0.254f }, { "chladni", 0.077f }, { "laybell", 0.000f }, { "laymemb", 0.000f }, { "layrod", 0.000f }, { "laytongue", 0.000f }, { "chexp", 2.084f }, { "vowel", -0.903f }, { "swell", 2.355f }, { "overlvl", 3.419f }, { "dronelvl", 0.000f }, { "dronenote", 6.000f }, { "droneoct", 1.000f }, { "dronefifth", 1.000f }, { "dronewidth", 0.616f }, { "dronedepth", 0.082f }, { "glasslvl", 0.863f }, { "jacklvl", 0.000f }, { "pluckpos", 0.492f }, { "quill", 0.686f }, { "buff", 0.924f }, { "comblvl", 0.000f }, { "tinehard", 0.438f }, { "tinedecay", 7.026f }, { "pipelvl", 0.000f }, { "pipereg", 2.000f }, { "pipeflue", 0.429f }, { "chiff", 0.244f }, { "pedal", 0.000f }, { "choirs", 1.000f }, { "actlvl", 0.082f }, { "acttype", 3.000f }, { "actvar", 0.048f }, { "bglvl", 0.000f }, { "space", 2.000f }, { "echotype", 1.000f }, { "roomtone", 0.000f }, { "trim", -8.7f }, { "sand", 0.000f }, { "grainms", 52.854f }, { "density", 21.398f }, { "scatter", 0.718f }, { "gpitch", 11.883f }, { "freeze", 0.000f }, { "figures", 0.000f }, { "sing", 0.000f }, { "janissary", 0.000f }, { "janmode", 1.000f }, { "combstyle", 0.000f }, { "janinst", 2.000f }, { "echodiv", 0.000f }, { "echowarp", 0.000f }, { "trumpet", 0.000f }, { "treadle", 0.045f }, { "florid", 0.000f }, { "pendamt", 0.000f }, { "pendrate", 2.478f }, { "pendlen", 0.363f }, { "pendswing", 0.388f }, { "orramt", 0.000f }, { "orryear", 23.789f }, { "idle", 0.000f }, { "echo", 0.000f }, { "echotime", 214.757f }, { "pedalnoise", 0.000f }, { "barrels", 0.000f }, { "seqmode", 1.000f }, { "chance", 0.509f }, { "every", 5.000f }, { "gradus", 2.000f }, { "bdepth", 0.964f }, { "arkon", 0.000f }, { "strict", 1.000f }, { "syllable", 0.000f }, { "arkdepth", 0.921f }, { "temper", 1.000f }, { "homekey", 0.000f }, { "level", 0.800f }, { "third", 0.965f }, { "revmix", 0.369f }, { "revdecay", 4.874f } } },
            { "Metalla", "Cuprum", { { "temper", 3.0f }, { "morph", 3.0f }, { "drift", 0.4f }, { "driftrate", 0.6f }, { "pressure", 0.7f }, { "trim", -9.4f } } },
            { "Metalla", "Malleus", { { "pressure", 0.930f }, { "moisture", 0.896f }, { "grit", 0.500f }, { "bowspeed", 0.922f }, { "morph", 2.300f }, { "thickness", 0.060f }, { "stiffness", 0.054f }, { "drift", 0.561f }, { "driftrate", 0.020f }, { "resonance", 0.457f }, { "attack", 0.008f }, { "release", 1.232f }, { "case", 0.084f }, { "bray", 0.350f }, { "chladni", 0.250f }, { "laybell", 0.000f }, { "laymemb", 0.000f }, { "layrod", 0.000f }, { "laytongue", 0.000f }, { "chexp", 2.399f }, { "vowel", 0.604f }, { "swell", 6.000f }, { "overlvl", 1.105f }, { "dronelvl", 0.000f }, { "dronenote", 0.000f }, { "droneoct", 4.000f }, { "dronefifth", 0.000f }, { "dronewidth", 0.544f }, { "dronedepth", 0.626f }, { "glasslvl", 0.197f }, { "jacklvl", 0.000f }, { "pluckpos", 0.412f }, { "quill", 0.301f }, { "buff", 0.042f }, { "comblvl", 0.200f }, { "tinehard", 0.561f }, { "tinedecay", 7.118f }, { "pipelvl", 0.000f }, { "pipereg", 1.000f }, { "pipeflue", 0.043f }, { "chiff", 0.016f }, { "pedal", 0.000f }, { "choirs", 2.000f }, { "actlvl", 0.000f }, { "acttype", 2.000f }, { "actvar", 0.834f }, { "bglvl", 0.000f }, { "space", 1.000f }, { "echotype", 2.000f }, { "roomtone", 0.000f }, { "trim", 6.0f }, { "sand", 0.000f }, { "grainms", 29.627f }, { "density", 2.908f }, { "scatter", 0.200f }, { "gpitch", 4.890f }, { "freeze", 0.000f }, { "figures", 0.000f }, { "sing", 0.000f }, { "janissary", 0.000f }, { "janmode", 1.000f }, { "combstyle", 0.671f }, { "janinst", 4.000f }, { "echodiv", 0.000f }, { "echowarp", 0.000f }, { "trumpet", 0.000f }, { "treadle", 0.016f }, { "florid", 1.000f }, { "pendamt", 0.000f }, { "pendrate", 1.683f }, { "pendlen", 0.831f }, { "pendswing", 0.549f }, { "orramt", 0.000f }, { "orryear", 202.520f }, { "idle", 0.000f }, { "echo", 0.000f }, { "echotime", 106.743f }, { "pedalnoise", 0.000f }, { "barrels", 0.000f }, { "seqmode", 0.000f }, { "chance", 0.826f }, { "every", 1.000f }, { "gradus", 5.000f }, { "bdepth", 0.443f }, { "arkon", 0.000f }, { "strict", 1.000f }, { "syllable", 2.000f }, { "arkdepth", 0.300f }, { "temper", 1.000f }, { "homekey", 0.000f }, { "level", 0.800f }, { "third", 0.350f }, { "revmix", 0.919f }, { "revdecay", 4.533f } } },
            { "Metalla", "Plumbum", { { "glasslvl", 0.0f }, { "pipelvl", 1.0f }, { "pipeflue", 0.9f }, { "chiff", 0.6f }, { "space", 3.0f }, { "revmix", 0.5f }, { "trim", 11.7f } } },
            { "Metalla", "Spira", { { "pressure", 0.192f }, { "moisture", 0.255f }, { "grit", 0.839f }, { "bowspeed", 0.892f }, { "morph", 0.333f }, { "thickness", 0.934f }, { "stiffness", 0.724f }, { "drift", 0.928f }, { "driftrate", 0.111f }, { "resonance", 0.780f }, { "attack", 0.004f }, { "release", 2.113f }, { "case", 0.343f }, { "bray", 0.943f }, { "chladni", 0.823f }, { "laybell", 0.000f }, { "laymemb", 0.000f }, { "layrod", 0.000f }, { "laytongue", 0.000f }, { "chexp", 1.750f }, { "vowel", 0.855f }, { "swell", 5.508f }, { "overlvl", 2.114f }, { "dronelvl", 0.000f }, { "dronenote", 11.000f }, { "droneoct", 2.000f }, { "dronefifth", 0.000f }, { "dronewidth", 0.740f }, { "dronedepth", 0.808f }, { "glasslvl", 0.029f }, { "jacklvl", 0.000f }, { "pluckpos", 0.265f }, { "quill", 0.861f }, { "buff", 0.621f }, { "comblvl", 0.859f }, { "tinehard", 0.155f }, { "tinedecay", 2.795f }, { "pipelvl", 0.000f }, { "pipereg", 1.000f }, { "pipeflue", 0.900f }, { "chiff", 0.443f }, { "pedal", 0.000f }, { "choirs", 1.000f }, { "actlvl", 0.191f }, { "acttype", 2.000f }, { "actvar", 0.859f }, { "bglvl", 0.000f }, { "space", 2.000f }, { "echotype", 1.000f }, { "roomtone", 0.000f }, { "trim", 6.0f }, { "sand", 0.000f }, { "grainms", 10.482f }, { "density", 4.980f }, { "scatter", 0.947f }, { "gpitch", 9.826f }, { "freeze", 0.000f }, { "figures", 0.000f }, { "sing", 0.000f }, { "janissary", 0.000f }, { "janmode", 1.000f }, { "combstyle", 0.000f }, { "janinst", 3.000f }, { "echodiv", 0.000f }, { "echowarp", 0.000f }, { "trumpet", 0.000f }, { "treadle", 0.704f }, { "florid", 1.000f }, { "pendamt", 0.000f }, { "pendrate", 0.392f }, { "pendlen", 1.885f }, { "pendswing", 0.773f }, { "orramt", 0.000f }, { "orryear", 8.000f }, { "idle", 0.000f }, { "echo", 0.000f }, { "echotime", 962.675f }, { "pedalnoise", 0.000f }, { "barrels", 0.000f }, { "seqmode", 0.000f }, { "chance", 0.444f }, { "every", 7.000f }, { "gradus", 10.000f }, { "bdepth", 0.285f }, { "arkon", 0.000f }, { "strict", 1.000f }, { "syllable", 1.000f }, { "arkdepth", 0.617f }, { "temper", 1.000f }, { "homekey", 0.000f }, { "level", 0.800f }, { "third", 0.011f }, { "revmix", 0.567f }, { "revdecay", 4.902f } } },
            { "Metalla", "Anulus", { { "pressure", 0.000f }, { "moisture", 0.408f }, { "grit", 0.259f }, { "bowspeed", 0.545f }, { "morph", 0.324f }, { "thickness", 0.327f }, { "stiffness", 0.376f }, { "drift", 0.995f }, { "driftrate", 1.394f }, { "resonance", 0.136f }, { "attack", 0.044f }, { "release", 1.333f }, { "case", 0.180f }, { "bray", 0.111f }, { "chladni", 0.250f }, { "laybell", 0.000f }, { "laymemb", 0.000f }, { "layrod", 0.000f }, { "laytongue", 0.000f }, { "chexp", 1.665f }, { "vowel", 0.258f }, { "swell", 6.000f }, { "overlvl", 2.134f }, { "dronelvl", 0.000f }, { "dronenote", 2.000f }, { "droneoct", 1.000f }, { "dronefifth", 0.000f }, { "dronewidth", 0.411f }, { "dronedepth", 0.037f }, { "glasslvl", 0.202f }, { "jacklvl", 0.000f }, { "pluckpos", 0.098f }, { "quill", 0.858f }, { "buff", 0.130f }, { "comblvl", 0.000f }, { "tinehard", 0.053f }, { "tinedecay", 0.300f }, { "pipelvl", 0.012f }, { "pipereg", 1.000f }, { "pipeflue", 0.256f }, { "chiff", 0.108f }, { "pedal", 0.000f }, { "choirs", 2.000f }, { "actlvl", 0.139f }, { "acttype", 3.000f }, { "actvar", 0.209f }, { "bglvl", 0.000f }, { "space", 4.000f }, { "echotype", 1.000f }, { "roomtone", 0.000f }, { "trim", 12.1f }, { "sand", 0.000f }, { "grainms", 36.577f }, { "density", 4.492f }, { "scatter", 0.804f }, { "gpitch", 9.685f }, { "freeze", 0.000f }, { "figures", 0.000f }, { "sing", 0.000f }, { "janissary", 0.000f }, { "janmode", 1.000f }, { "combstyle", 0.000f }, { "janinst", 4.000f }, { "echodiv", 0.000f }, { "echowarp", 0.000f }, { "trumpet", 0.677f }, { "treadle", 0.664f }, { "florid", 1.000f }, { "pendamt", 0.000f }, { "pendrate", 2.399f }, { "pendlen", 0.982f }, { "pendswing", 0.163f }, { "orramt", 0.000f }, { "orryear", 14.223f }, { "idle", 0.000f }, { "echo", 0.000f }, { "echotime", 68.929f }, { "pedalnoise", 0.000f }, { "barrels", 0.000f }, { "seqmode", 1.000f }, { "chance", 0.194f }, { "every", 4.000f }, { "gradus", 6.000f }, { "bdepth", 0.390f }, { "arkon", 0.000f }, { "strict", 1.000f }, { "syllable", 1.000f }, { "arkdepth", 0.047f }, { "temper", 1.000f }, { "homekey", 2.000f }, { "level", 0.800f }, { "third", 0.350f }, { "revmix", 0.400f }, { "revdecay", 9.837f } } },
            { "Metalla", "Orichalcum", { { "morph", 3.0f }, { "drift", 0.7f }, { "driftrate", 1.2f }, { "trim", -6.0f } } },
            { "Metalla", "Filum", { { "pressure", 0.718f }, { "moisture", 0.726f }, { "grit", 0.464f }, { "bowspeed", 0.708f }, { "morph", 2.935f }, { "thickness", 0.486f }, { "stiffness", 0.922f }, { "drift", 0.155f }, { "driftrate", 2.414f }, { "resonance", 0.318f }, { "attack", 0.464f }, { "release", 2.118f }, { "case", 0.893f }, { "bray", 0.400f }, { "chladni", 0.525f }, { "laybell", 0.000f }, { "laymemb", 0.000f }, { "layrod", 0.000f }, { "laytongue", 0.000f }, { "chexp", 2.361f }, { "vowel", -0.175f }, { "swell", 15.111f }, { "overlvl", 0.093f }, { "dronelvl", 0.000f }, { "dronenote", 3.000f }, { "droneoct", 2.000f }, { "dronefifth", 1.000f }, { "dronewidth", 0.308f }, { "dronedepth", 0.763f }, { "glasslvl", 0.881f }, { "jacklvl", 0.000f }, { "pluckpos", 0.177f }, { "quill", 0.053f }, { "buff", 0.270f }, { "comblvl", 0.000f }, { "tinehard", 0.521f }, { "tinedecay", 0.374f }, { "pipelvl", 0.000f }, { "pipereg", 1.000f }, { "pipeflue", 0.065f }, { "chiff", 0.553f }, { "pedal", 0.000f }, { "choirs", 0.000f }, { "actlvl", 0.081f }, { "acttype", 2.000f }, { "actvar", 0.684f }, { "bglvl", 0.000f }, { "space", 1.000f }, { "echotype", 3.000f }, { "roomtone", 0.000f }, { "trim", -11.4f }, { "sand", 0.000f }, { "grainms", 254.409f }, { "density", 5.194f }, { "scatter", 0.993f }, { "gpitch", 4.968f }, { "freeze", 0.000f }, { "figures", 0.000f }, { "sing", 0.000f }, { "janissary", 0.000f }, { "janmode", 1.000f }, { "combstyle", 0.000f }, { "janinst", 4.000f }, { "echodiv", 0.000f }, { "echowarp", 0.000f }, { "trumpet", 0.000f }, { "treadle", 0.983f }, { "florid", 0.000f }, { "pendamt", 0.000f }, { "pendrate", 0.561f }, { "pendlen", 1.416f }, { "pendswing", 0.088f }, { "orramt", 0.000f }, { "orryear", 33.447f }, { "idle", 0.000f }, { "echo", 0.000f }, { "echotime", 41.228f }, { "pedalnoise", 0.000f }, { "barrels", 0.000f }, { "seqmode", 1.000f }, { "chance", 0.711f }, { "every", 1.000f }, { "gradus", 10.000f }, { "bdepth", 0.963f }, { "arkon", 0.000f }, { "strict", 1.000f }, { "syllable", 1.000f }, { "arkdepth", 0.398f }, { "temper", 1.000f }, { "homekey", 0.000f }, { "level", 0.800f }, { "third", 0.155f }, { "revmix", 0.362f }, { "revdecay", 0.539f } } },
            { "Metalla", "Niccolum", { { "glasslvl", 0.0f }, { "comblvl", 1.0f }, { "tinedecay", 10.0f }, { "tinehard", 1.0f }, { "echo", 0.4f }, { "echotime", 560.0f }, { "trim", -3.6f } } },
            { "Metalla", "Lituus", { { "pressure", 0.213f }, { "moisture", 0.075f }, { "grit", 0.500f }, { "bowspeed", 0.430f }, { "morph", 2.831f }, { "thickness", 0.111f }, { "stiffness", 0.262f }, { "drift", 0.183f }, { "driftrate", 0.686f }, { "resonance", 0.709f }, { "attack", 0.009f }, { "release", 2.821f }, { "case", 0.882f }, { "bray", 0.192f }, { "chladni", 0.250f }, { "laybell", 0.000f }, { "laymemb", 0.000f }, { "layrod", 0.000f }, { "laytongue", 0.000f }, { "chexp", 1.809f }, { "vowel", -0.408f }, { "swell", 2.000f }, { "overlvl", 2.622f }, { "dronelvl", 0.000f }, { "dronenote", 0.000f }, { "droneoct", 4.000f }, { "dronefifth", 0.000f }, { "dronewidth", 0.947f }, { "dronedepth", 0.676f }, { "glasslvl", 0.245f }, { "jacklvl", 0.000f }, { "pluckpos", 0.293f }, { "quill", 0.005f }, { "buff", 0.630f }, { "comblvl", 0.777f }, { "tinehard", 0.219f }, { "tinedecay", 1.891f }, { "pipelvl", 0.000f }, { "pipereg", 0.000f }, { "pipeflue", 0.875f }, { "chiff", 0.851f }, { "pedal", 0.000f }, { "choirs", 1.000f }, { "actlvl", 0.140f }, { "acttype", 2.000f }, { "actvar", 0.873f }, { "bglvl", 0.000f }, { "space", 1.000f }, { "echotype", 1.000f }, { "roomtone", 0.000f }, { "trim", 2.383f }, { "sand", 0.000f }, { "grainms", 14.839f }, { "density", 41.638f }, { "scatter", 0.327f }, { "gpitch", 2.878f }, { "freeze", 0.000f }, { "figures", 0.000f }, { "sing", 0.000f }, { "janissary", 0.000f }, { "janmode", 1.000f }, { "combstyle", 0.000f }, { "janinst", 0.000f }, { "echodiv", 0.000f }, { "echowarp", 0.000f }, { "trumpet", 0.000f }, { "treadle", 0.722f }, { "florid", 0.000f }, { "pendamt", 0.000f }, { "pendrate", 1.992f }, { "pendlen", 0.763f }, { "pendswing", 0.491f }, { "orramt", 0.000f }, { "orryear", 30.727f }, { "idle", 0.000f }, { "echo", 0.000f }, { "echotime", 533.295f }, { "pedalnoise", 0.000f }, { "barrels", 0.000f }, { "seqmode", 0.000f }, { "chance", 0.015f }, { "every", 5.000f }, { "gradus", 9.000f }, { "bdepth", 0.149f }, { "arkon", 0.000f }, { "strict", 1.000f }, { "syllable", 1.000f }, { "arkdepth", 0.770f }, { "temper", 1.000f }, { "homekey", 0.000f }, { "level", 0.800f }, { "third", 0.350f }, { "revmix", 0.070f }, { "revdecay", 2.691f } } },
            { "Metalla", "Cobaltum", { { "pressure", 0.135f }, { "moisture", 0.344f }, { "grit", 0.408f }, { "bowspeed", 0.405f }, { "morph", 1.904f }, { "thickness", 0.822f }, { "stiffness", 0.838f }, { "drift", 0.084f }, { "driftrate", 0.800f }, { "resonance", 0.478f }, { "attack", 0.373f }, { "release", 1.609f }, { "case", 0.761f }, { "bray", 0.754f }, { "chladni", 0.171f }, { "laybell", 0.000f }, { "laymemb", 0.000f }, { "layrod", 0.000f }, { "laytongue", 0.000f }, { "chexp", 2.019f }, { "vowel", 0.069f }, { "swell", 6.934f }, { "overlvl", 0.800f }, { "dronelvl", 0.000f }, { "dronenote", 7.000f }, { "droneoct", 2.000f }, { "dronefifth", 1.000f }, { "dronewidth", 0.167f }, { "dronedepth", 0.108f }, { "glasslvl", 0.887f }, { "jacklvl", 0.000f }, { "pluckpos", 0.078f }, { "quill", 0.124f }, { "buff", 0.102f }, { "comblvl", 0.000f }, { "tinehard", 0.467f }, { "tinedecay", 0.523f }, { "pipelvl", 0.000f }, { "pipereg", 1.000f }, { "pipeflue", 0.557f }, { "chiff", 0.377f }, { "pedal", 0.000f }, { "choirs", 2.000f }, { "actlvl", 0.000f }, { "acttype", 0.000f }, { "actvar", 0.979f }, { "bglvl", 0.000f }, { "space", 3.000f }, { "echotype", 2.000f }, { "roomtone", 0.000f }, { "trim", 5.447f }, { "sand", 0.000f }, { "grainms", 207.679f }, { "density", 29.316f }, { "scatter", 0.573f }, { "gpitch", 1.452f }, { "freeze", 0.000f }, { "figures", 0.000f }, { "sing", 0.000f }, { "janissary", 0.000f }, { "janmode", 1.000f }, { "combstyle", 0.000f }, { "janinst", 1.000f }, { "echodiv", 0.000f }, { "echowarp", 0.000f }, { "trumpet", 0.000f }, { "treadle", 0.512f }, { "florid", 0.000f }, { "pendamt", 0.000f }, { "pendrate", 2.079f }, { "pendlen", 0.860f }, { "pendswing", 0.906f }, { "orramt", 0.000f }, { "orryear", 85.613f }, { "idle", 0.000f }, { "echo", 0.000f }, { "echotime", 110.942f }, { "pedalnoise", 0.000f }, { "barrels", 0.000f }, { "seqmode", 0.000f }, { "chance", 0.330f }, { "every", 6.000f }, { "gradus", 8.000f }, { "bdepth", 0.421f }, { "arkon", 0.000f }, { "strict", 1.000f }, { "syllable", 1.000f }, { "arkdepth", 0.386f }, { "temper", 2.000f }, { "homekey", 0.000f }, { "level", 0.800f }, { "third", 0.542f }, { "revmix", 0.746f }, { "revdecay", 3.219f } } },
            { "Metalla", "Clavis", { { "pressure", 0.489f }, { "moisture", 0.481f }, { "grit", 0.500f }, { "bowspeed", 0.930f }, { "morph", 2.622f }, { "thickness", 0.873f }, { "stiffness", 0.424f }, { "drift", 0.986f }, { "driftrate", 1.854f }, { "resonance", 0.850f }, { "attack", 0.003f }, { "release", 1.019f }, { "case", 0.747f }, { "bray", 0.350f }, { "chladni", 0.250f }, { "laybell", 0.000f }, { "laymemb", 0.000f }, { "layrod", 0.000f }, { "laytongue", 0.000f }, { "chexp", 1.528f }, { "vowel", -0.537f }, { "swell", 8.000f }, { "overlvl", 2.475f }, { "dronelvl", 0.000f }, { "dronenote", 0.000f }, { "droneoct", 3.000f }, { "dronefifth", 1.000f }, { "dronewidth", 0.705f }, { "dronedepth", 0.795f }, { "glasslvl", 0.087f }, { "jacklvl", 0.000f }, { "pluckpos", 0.270f }, { "quill", 0.014f }, { "buff", 0.848f }, { "comblvl", 0.071f }, { "tinehard", 0.431f }, { "tinedecay", 3.911f }, { "pipelvl", 0.000f }, { "pipereg", 0.000f }, { "pipeflue", 0.965f }, { "chiff", 0.006f }, { "pedal", 0.000f }, { "choirs", 0.000f }, { "actlvl", 0.000f }, { "acttype", 4.000f }, { "actvar", 0.356f }, { "bglvl", 0.000f }, { "space", 4.000f }, { "echotype", 2.000f }, { "roomtone", 0.000f }, { "trim", 4.7f }, { "sand", 0.000f }, { "grainms", 10.014f }, { "density", 34.900f }, { "scatter", 0.759f }, { "gpitch", 5.017f }, { "freeze", 0.000f }, { "figures", 0.000f }, { "sing", 0.000f }, { "janissary", 0.000f }, { "janmode", 1.000f }, { "combstyle", 0.572f }, { "janinst", 1.000f }, { "echodiv", 0.000f }, { "echowarp", 0.000f }, { "trumpet", 0.000f }, { "treadle", 0.159f }, { "florid", 1.000f }, { "pendamt", 0.000f }, { "pendrate", 1.259f }, { "pendlen", 1.455f }, { "pendswing", 0.564f }, { "orramt", 0.000f }, { "orryear", 10.123f }, { "idle", 0.000f }, { "echo", 0.000f }, { "echotime", 70.064f }, { "pedalnoise", 0.000f }, { "barrels", 0.000f }, { "seqmode", 1.000f }, { "chance", 0.365f }, { "every", 4.000f }, { "gradus", 8.000f }, { "bdepth", 0.983f }, { "arkon", 0.000f }, { "strict", 1.000f }, { "syllable", 0.000f }, { "arkdepth", 0.331f }, { "temper", 1.000f }, { "homekey", 0.000f }, { "level", 0.800f }, { "third", 0.350f }, { "revmix", 0.068f }, { "revdecay", 1.636f } } },
            { "Metalla", "Catena", { { "pressure", 0.614f }, { "moisture", 0.391f }, { "grit", 0.426f }, { "bowspeed", 0.675f }, { "morph", 2.159f }, { "thickness", 0.413f }, { "stiffness", 0.398f }, { "drift", 0.425f }, { "driftrate", 0.977f }, { "resonance", 0.666f }, { "attack", 0.023f }, { "release", 0.539f }, { "case", 0.074f }, { "bray", 0.350f }, { "chladni", 0.138f }, { "laybell", 0.000f }, { "laymemb", 0.000f }, { "layrod", 0.000f }, { "laytongue", 0.000f }, { "chexp", 1.435f }, { "vowel", 0.343f }, { "swell", 4.000f }, { "overlvl", 2.065f }, { "dronelvl", 0.000f }, { "dronenote", 8.000f }, { "droneoct", 1.000f }, { "dronefifth", 0.000f }, { "dronewidth", 0.339f }, { "dronedepth", 0.407f }, { "glasslvl", 0.194f }, { "jacklvl", 0.000f }, { "pluckpos", 0.071f }, { "quill", 0.416f }, { "buff", 0.846f }, { "comblvl", 0.000f }, { "tinehard", 0.338f }, { "tinedecay", 9.252f }, { "pipelvl", 0.198f }, { "pipereg", 1.000f }, { "pipeflue", 0.931f }, { "chiff", 0.447f }, { "pedal", 0.000f }, { "choirs", 2.000f }, { "actlvl", 0.000f }, { "acttype", 1.000f }, { "actvar", 0.197f }, { "bglvl", 0.000f }, { "space", 4.000f }, { "echotype", 2.000f }, { "roomtone", 0.000f }, { "trim", 3.5f }, { "sand", 0.000f }, { "grainms", 12.236f }, { "density", 1.726f }, { "scatter", 0.080f }, { "gpitch", 4.285f }, { "freeze", 0.000f }, { "figures", 0.000f }, { "sing", 0.000f }, { "janissary", 0.000f }, { "janmode", 1.000f }, { "combstyle", 0.000f }, { "janinst", 2.000f }, { "echodiv", 0.000f }, { "echowarp", 0.000f }, { "trumpet", 0.980f }, { "treadle", 0.179f }, { "florid", 1.000f }, { "pendamt", 0.000f }, { "pendrate", 1.342f }, { "pendlen", 1.911f }, { "pendswing", 0.993f }, { "orramt", 0.000f }, { "orryear", 2.139f }, { "idle", 0.000f }, { "echo", 0.000f }, { "echotime", 1115.918f }, { "pedalnoise", 0.000f }, { "barrels", 0.000f }, { "seqmode", 0.000f }, { "chance", 0.015f }, { "every", 8.000f }, { "gradus", 3.000f }, { "bdepth", 0.127f }, { "arkon", 0.000f }, { "strict", 1.000f }, { "syllable", 2.000f }, { "arkdepth", 0.243f }, { "temper", 2.000f }, { "homekey", 8.000f }, { "level", 0.800f }, { "third", 0.350f }, { "revmix", 0.044f }, { "revdecay", 4.481f } } },
            { "Metalla", "Aurichalcum", { { "pressure", 0.679f }, { "moisture", 0.114f }, { "grit", 0.799f }, { "bowspeed", 0.603f }, { "morph", 2.824f }, { "thickness", 0.565f }, { "stiffness", 0.283f }, { "drift", 0.659f }, { "driftrate", 0.858f }, { "resonance", 0.937f }, { "release", 0.219f }, { "case", 0.975f }, { "bray", 0.464f }, { "chladni", 0.532f }, { "chexp", 1.753f }, { "vowel", 0.789f }, { "swell", 8.254f }, { "glasslvl", 0.623f }, { "jacklvl", 0.384f }, { "pluckpos", 0.313f }, { "quill", 0.518f }, { "buff", 0.837f }, { "tinehard", 0.282f }, { "tinedecay", 0.962f }, { "pipereg", 0.150f }, { "pipeflue", 0.932f }, { "chiff", 0.550f }, { "pedal", 0.144f }, { "choirs", 1.556f }, { "acttype", 3.000f }, { "actvar", 0.311f }, { "space", 4.000f }, { "echotype", 1.000f }, { "trim", -8.1f }, { "density", 47.778f }, { "scatter", 0.055f }, { "gpitch", 8.126f }, { "janissary", 0.197f }, { "pendrate", 2.922f }, { "pendlen", 0.630f }, { "pendswing", 0.862f }, { "pedalnoise", 0.495f }, { "chance", 0.756f }, { "gradus", 3.000f }, { "bdepth", 0.171f }, { "syllable", 2.000f }, { "arkdepth", 0.333f }, { "third", 0.166f }, { "revmix", 0.668f }, { "revdecay", 2.882f } } },
            { "Metalla", "Tintinnabulum", { { "pressure", 0.311f }, { "moisture", 0.988f }, { "grit", 0.847f }, { "bowspeed", 0.219f }, { "morph", 2.928f }, { "thickness", 0.626f }, { "stiffness", 0.863f }, { "drift", 0.197f }, { "driftrate", 0.080f }, { "resonance", 0.119f }, { "attack", 0.435f }, { "release", 0.269f }, { "case", 0.292f }, { "bray", 0.419f }, { "chladni", 0.164f }, { "laybell", 0.000f }, { "laymemb", 0.000f }, { "layrod", 0.000f }, { "laytongue", 0.000f }, { "chexp", 2.169f }, { "vowel", -0.145f }, { "swell", 9.966f }, { "overlvl", 2.849f }, { "dronelvl", 0.000f }, { "dronenote", 2.000f }, { "droneoct", 3.000f }, { "dronefifth", 0.000f }, { "dronewidth", 0.261f }, { "dronedepth", 0.493f }, { "glasslvl", 0.992f }, { "jacklvl", 0.000f }, { "pluckpos", 0.370f }, { "quill", 0.005f }, { "buff", 0.168f }, { "comblvl", 0.000f }, { "tinehard", 0.578f }, { "tinedecay", 0.312f }, { "pipelvl", 0.000f }, { "pipereg", 1.000f }, { "pipeflue", 0.073f }, { "chiff", 0.494f }, { "pedal", 0.000f }, { "choirs", 1.000f }, { "actlvl", 0.000f }, { "acttype", 0.000f }, { "actvar", 0.640f }, { "bglvl", 0.000f }, { "space", 1.000f }, { "echotype", 2.000f }, { "roomtone", 0.000f }, { "trim", 4.1f }, { "sand", 0.000f }, { "grainms", 183.472f }, { "density", 3.391f }, { "scatter", 0.296f }, { "gpitch", 5.910f }, { "freeze", 0.000f }, { "figures", 0.000f }, { "sing", 0.000f }, { "janissary", 0.000f }, { "janmode", 1.000f }, { "combstyle", 0.000f }, { "janinst", 0.000f }, { "echodiv", 0.000f }, { "echowarp", 0.000f }, { "trumpet", 0.000f }, { "treadle", 0.770f }, { "florid", 1.000f }, { "pendamt", 0.000f }, { "pendrate", 0.354f }, { "pendlen", 1.680f }, { "pendswing", 0.885f }, { "orramt", 0.000f }, { "orryear", 107.456f }, { "idle", 0.000f }, { "echo", 0.000f }, { "echotime", 893.839f }, { "pedalnoise", 0.000f }, { "barrels", 0.000f }, { "seqmode", 0.000f }, { "chance", 0.569f }, { "every", 7.000f }, { "gradus", 8.000f }, { "bdepth", 0.742f }, { "arkon", 0.000f }, { "strict", 1.000f }, { "syllable", 2.000f }, { "arkdepth", 0.067f }, { "temper", 1.000f }, { "homekey", 0.000f }, { "level", 0.800f }, { "third", 0.597f }, { "revmix", 0.505f }, { "revdecay", 0.684f } } },
            { "Metalla", "Aurum", { { "pressure", 0.227f }, { "moisture", 0.772f }, { "grit", 0.500f }, { "bowspeed", 0.521f }, { "morph", 1.931f }, { "thickness", 0.018f }, { "stiffness", 0.221f }, { "drift", 0.448f }, { "driftrate", 1.393f }, { "resonance", 0.485f }, { "attack", 0.028f }, { "release", 5.258f }, { "case", 0.055f }, { "bray", 0.184f }, { "chladni", 0.082f }, { "laybell", 0.000f }, { "laymemb", 0.000f }, { "layrod", 0.000f }, { "laytongue", 0.000f }, { "chexp", 2.033f }, { "vowel", 0.737f }, { "swell", 8.000f }, { "overlvl", 3.951f }, { "dronelvl", 0.000f }, { "dronenote", 5.000f }, { "droneoct", 1.000f }, { "dronefifth", 1.000f }, { "dronewidth", 0.699f }, { "dronedepth", 0.286f }, { "glasslvl", 0.883f }, { "jacklvl", 0.000f }, { "pluckpos", 0.120f }, { "quill", 0.100f }, { "buff", 0.845f }, { "comblvl", 0.000f }, { "tinehard", 0.631f }, { "tinedecay", 5.585f }, { "pipelvl", 0.000f }, { "pipereg", 1.000f }, { "pipeflue", 0.802f }, { "chiff", 0.466f }, { "pedal", 0.000f }, { "choirs", 1.000f }, { "actlvl", 0.254f }, { "acttype", 1.000f }, { "actvar", 0.363f }, { "bglvl", 0.000f }, { "space", 5.000f }, { "echotype", 1.000f }, { "roomtone", 0.000f }, { "trim", 4.7f }, { "sand", 0.000f }, { "grainms", 160.942f }, { "density", 43.947f }, { "scatter", 0.239f }, { "gpitch", 6.286f }, { "freeze", 0.000f }, { "figures", 0.000f }, { "sing", 0.000f }, { "janissary", 0.000f }, { "janmode", 1.000f }, { "combstyle", 0.000f }, { "janinst", 2.000f }, { "echodiv", 0.000f }, { "echowarp", 0.000f }, { "trumpet", 0.000f }, { "treadle", 0.504f }, { "florid", 1.000f }, { "pendamt", 0.000f }, { "pendrate", 0.767f }, { "pendlen", 0.314f }, { "pendswing", 0.713f }, { "orramt", 0.000f }, { "orryear", 86.767f }, { "idle", 0.000f }, { "echo", 0.000f }, { "echotime", 188.401f }, { "pedalnoise", 0.000f }, { "barrels", 0.000f }, { "seqmode", 0.000f }, { "chance", 0.677f }, { "every", 2.000f }, { "gradus", 12.000f }, { "bdepth", 0.652f }, { "arkon", 0.000f }, { "strict", 1.000f }, { "syllable", 2.000f }, { "arkdepth", 0.289f }, { "temper", 1.000f }, { "homekey", 5.000f }, { "level", 0.800f }, { "third", 0.183f }, { "revmix", 0.696f }, { "revdecay", 2.790f } } },
            { "Metalla", "Hydrargyrum", { { "morph", 1.0f }, { "grit", 0.85f }, { "trim", -1.9f } } },
            { "Metalla", "Chalybs", { { "morph", 1.5f }, { "resonance", 0.95f }, { "drift", 1.0f }, { "driftrate", 0.8f }, { "grit", 0.6f }, { "pressure", 0.7f }, { "trim", -2.2f } } },
            { "Metalla", "Argentum", { { "space", 2.0f }, { "revmix", 0.35f }, { "actlvl", 0.6f }, { "bglvl", 0.4f }, { "acttype", 4.0f }, { "comblvl", 0.3f }, { "morph", 1.2f }, { "trim", -2.1f } } },
            { "Metalla", "Electrum", { { "pressure", 0.892f }, { "moisture", 0.760f }, { "grit", 0.519f }, { "bowspeed", 0.919f }, { "morph", 0.542f }, { "thickness", 0.195f }, { "stiffness", 0.278f }, { "drift", 0.565f }, { "driftrate", 1.363f }, { "resonance", 0.881f }, { "release", 0.025f }, { "case", 0.803f }, { "bray", 0.462f }, { "chladni", 0.279f }, { "chexp", 1.567f }, { "vowel", 0.615f }, { "swell", 5.799f }, { "glasslvl", 0.587f }, { "pluckpos", 0.221f }, { "quill", 0.452f }, { "buff", 0.599f }, { "comblvl", 0.810f }, { "tinehard", 0.853f }, { "tinedecay", 0.450f }, { "pipelvl", 0.087f }, { "pipereg", 0.968f }, { "pipeflue", 0.422f }, { "chiff", 0.998f }, { "pedal", 0.229f }, { "choirs", 1.868f }, { "actlvl", 0.192f }, { "acttype", 3.000f }, { "actvar", 0.172f }, { "bglvl", 0.079f }, { "space", 4.000f }, { "echotype", 3.000f }, { "trim", -1.3f }, { "sand", 0.173f }, { "density", 7.202f }, { "scatter", 0.816f }, { "gpitch", 9.855f }, { "janissary", 0.492f }, { "pendrate", 3.869f }, { "pendlen", 0.946f }, { "pendswing", 0.278f }, { "echo", 0.664f }, { "pedalnoise", 0.455f }, { "seqmode", 1.000f }, { "chance", 0.891f }, { "every", 1.000f }, { "gradus", 5.000f }, { "bdepth", 0.366f }, { "arkdepth", 0.352f }, { "homekey", 7.000f }, { "third", 0.168f }, { "revmix", 0.730f }, { "revdecay", 0.627f } } },
            { "Metalla", "Cinnabaris", { { "pressure", 0.799f }, { "moisture", 0.603f }, { "grit", 0.941f }, { "bowspeed", 0.565f }, { "morph", 0.848f }, { "thickness", 0.659f }, { "stiffness", 0.600f }, { "drift", 0.956f }, { "driftrate", 3.429f }, { "resonance", 0.292f }, { "release", 0.799f }, { "case", 0.532f }, { "bray", 0.353f }, { "chladni", 0.894f }, { "chexp", 2.293f }, { "vowel", 0.245f }, { "swell", 4.689f }, { "glasslvl", 0.949f }, { "pluckpos", 0.425f }, { "quill", 0.416f }, { "buff", 0.340f }, { "tinehard", 0.780f }, { "tinedecay", 0.975f }, { "pipelvl", 0.075f }, { "pipereg", 1.100f }, { "pipeflue", 0.144f }, { "chiff", 0.778f }, { "pedal", 0.116f }, { "choirs", 0.709f }, { "acttype", 4.000f }, { "actvar", 0.020f }, { "space", 1.000f }, { "trim", -1.9f }, { "sand", 0.354f }, { "density", 27.066f }, { "scatter", 0.303f }, { "gpitch", 6.465f }, { "janissary", 0.510f }, { "pendrate", 2.899f }, { "pendlen", 1.131f }, { "pendswing", 0.480f }, { "pedalnoise", 0.395f }, { "chance", 0.121f }, { "gradus", 10.000f }, { "bdepth", 0.721f }, { "syllable", 0.000f }, { "arkdepth", 0.668f }, { "homekey", 3.000f }, { "third", 0.954f }, { "revmix", 0.817f }, { "revdecay", 0.534f } } },
            { "Metalla", "Incus", { { "pressure", 0.613f }, { "moisture", 0.541f }, { "grit", 0.657f }, { "bowspeed", 0.192f }, { "morph", 1.657f }, { "thickness", 0.018f }, { "stiffness", 0.816f }, { "drift", 0.480f }, { "driftrate", 0.248f }, { "resonance", 0.750f }, { "attack", 0.147f }, { "release", 0.514f }, { "case", 0.522f }, { "bray", 0.678f }, { "chladni", 0.769f }, { "laybell", 0.000f }, { "laymemb", 0.000f }, { "layrod", 0.000f }, { "laytongue", 0.000f }, { "chexp", 1.768f }, { "vowel", -0.673f }, { "swell", 9.497f }, { "overlvl", 3.409f }, { "dronelvl", 0.000f }, { "dronenote", 9.000f }, { "droneoct", 2.000f }, { "dronefifth", 1.000f }, { "dronewidth", 0.858f }, { "dronedepth", 0.067f }, { "glasslvl", 0.115f }, { "jacklvl", 0.000f }, { "pluckpos", 0.193f }, { "quill", 0.820f }, { "buff", 0.125f }, { "comblvl", 0.000f }, { "tinehard", 0.055f }, { "tinedecay", 1.631f }, { "pipelvl", 0.303f }, { "pipereg", 0.000f }, { "pipeflue", 0.973f }, { "chiff", 0.244f }, { "pedal", 0.000f }, { "choirs", 1.000f }, { "actlvl", 0.090f }, { "acttype", 2.000f }, { "actvar", 0.539f }, { "bglvl", 0.000f }, { "space", 3.000f }, { "echotype", 0.000f }, { "roomtone", 0.000f }, { "trim", 2.8f }, { "sand", 0.000f }, { "grainms", 15.302f }, { "density", 41.973f }, { "scatter", 0.701f }, { "gpitch", 9.196f }, { "freeze", 0.000f }, { "figures", 0.000f }, { "sing", 0.000f }, { "janissary", 0.000f }, { "janmode", 1.000f }, { "combstyle", 0.000f }, { "janinst", 3.000f }, { "echodiv", 0.000f }, { "echowarp", 0.000f }, { "trumpet", 0.962f }, { "treadle", 0.822f }, { "florid", 0.000f }, { "pendamt", 0.000f }, { "pendrate", 1.600f }, { "pendlen", 0.692f }, { "pendswing", 0.720f }, { "orramt", 0.000f }, { "orryear", 3.772f }, { "idle", 0.000f }, { "echo", 0.000f }, { "echotime", 259.626f }, { "pedalnoise", 0.000f }, { "barrels", 0.000f }, { "seqmode", 0.000f }, { "chance", 0.825f }, { "every", 3.000f }, { "gradus", 6.000f }, { "bdepth", 0.313f }, { "arkon", 0.000f }, { "strict", 1.000f }, { "syllable", 1.000f }, { "arkdepth", 0.790f }, { "temper", 1.000f }, { "homekey", 9.000f }, { "level", 0.800f }, { "third", 0.781f }, { "revmix", 0.058f }, { "revdecay", 1.177f } } },
            { "Metalla", "Aes", { { "pressure", 0.574f }, { "moisture", 0.546f }, { "grit", 0.584f }, { "bowspeed", 0.399f }, { "morph", 1.905f }, { "thickness", 0.670f }, { "stiffness", 0.945f }, { "drift", 0.530f }, { "driftrate", 2.502f }, { "resonance", 0.828f }, { "attack", 0.302f }, { "release", 5.510f }, { "case", 0.416f }, { "bray", 0.287f }, { "chladni", 0.458f }, { "laybell", 0.000f }, { "laymemb", 0.000f }, { "layrod", 0.000f }, { "laytongue", 0.000f }, { "chexp", 1.406f }, { "vowel", -0.278f }, { "swell", 14.264f }, { "overlvl", 2.581f }, { "dronelvl", 0.000f }, { "dronenote", 8.000f }, { "droneoct", 2.000f }, { "dronefifth", 1.000f }, { "dronewidth", 0.876f }, { "dronedepth", 0.249f }, { "glasslvl", 0.857f }, { "jacklvl", 0.000f }, { "pluckpos", 0.311f }, { "quill", 0.855f }, { "buff", 0.805f }, { "comblvl", 0.000f }, { "tinehard", 0.484f }, { "tinedecay", 2.924f }, { "pipelvl", 0.000f }, { "pipereg", 0.000f }, { "pipeflue", 0.402f }, { "chiff", 0.372f }, { "pedal", 0.000f }, { "choirs", 1.000f }, { "actlvl", 0.000f }, { "acttype", 3.000f }, { "actvar", 0.861f }, { "bglvl", 0.000f }, { "space", 0.000f }, { "echotype", 2.000f }, { "roomtone", 0.000f }, { "trim", 3.0f }, { "sand", 0.000f }, { "grainms", 289.092f }, { "density", 1.002f }, { "scatter", 0.448f }, { "gpitch", 11.109f }, { "freeze", 0.000f }, { "figures", 0.000f }, { "sing", 0.000f }, { "janissary", 0.000f }, { "janmode", 1.000f }, { "combstyle", 0.000f }, { "janinst", 4.000f }, { "echodiv", 0.000f }, { "echowarp", 0.000f }, { "trumpet", 0.000f }, { "treadle", 0.830f }, { "florid", 1.000f }, { "pendamt", 0.000f }, { "pendrate", 1.673f }, { "pendlen", 0.442f }, { "pendswing", 0.327f }, { "orramt", 0.000f }, { "orryear", 13.254f }, { "idle", 0.000f }, { "echo", 0.000f }, { "echotime", 592.807f }, { "pedalnoise", 0.000f }, { "barrels", 0.000f }, { "seqmode", 0.000f }, { "chance", 0.781f }, { "every", 4.000f }, { "gradus", 7.000f }, { "bdepth", 0.684f }, { "arkon", 0.000f }, { "strict", 1.000f }, { "syllable", 2.000f }, { "arkdepth", 0.571f }, { "temper", 1.000f }, { "homekey", 5.000f }, { "level", 0.800f }, { "third", 0.256f }, { "revmix", 0.931f }, { "revdecay", 3.853f } } },
            { "Metalla", "Zincum", { { "pressure", 0.821f }, { "moisture", 0.745f }, { "grit", 0.500f }, { "bowspeed", 0.218f }, { "morph", 1.983f }, { "thickness", 0.430f }, { "stiffness", 0.817f }, { "drift", 0.893f }, { "driftrate", 0.315f }, { "resonance", 0.778f }, { "attack", 0.721f }, { "release", 1.149f }, { "case", 0.597f }, { "bray", 0.350f }, { "chladni", 0.250f }, { "laybell", 0.000f }, { "laymemb", 0.000f }, { "layrod", 0.000f }, { "laytongue", 0.000f }, { "chexp", 1.919f }, { "vowel", -0.589f }, { "swell", 3.000f }, { "overlvl", 2.405f }, { "dronelvl", 0.000f }, { "dronenote", 8.000f }, { "droneoct", 1.000f }, { "dronefifth", 0.000f }, { "dronewidth", 0.862f }, { "dronedepth", 0.713f }, { "glasslvl", 0.859f }, { "jacklvl", 0.000f }, { "pluckpos", 0.372f }, { "quill", 0.209f }, { "buff", 0.265f }, { "comblvl", 0.000f }, { "tinehard", 0.700f }, { "tinedecay", 4.866f }, { "pipelvl", 0.000f }, { "pipereg", 1.000f }, { "pipeflue", 0.306f }, { "chiff", 0.899f }, { "pedal", 0.000f }, { "choirs", 1.000f }, { "actlvl", 0.000f }, { "acttype", 3.000f }, { "actvar", 0.936f }, { "bglvl", 0.000f }, { "space", 1.000f }, { "echotype", 1.000f }, { "roomtone", 0.000f }, { "trim", -0.1f }, { "sand", 0.000f }, { "grainms", 26.581f }, { "density", 8.165f }, { "scatter", 0.109f }, { "gpitch", 11.298f }, { "freeze", 0.000f }, { "figures", 0.000f }, { "sing", 0.000f }, { "janissary", 0.000f }, { "janmode", 1.000f }, { "combstyle", 0.000f }, { "janinst", 1.000f }, { "echodiv", 0.000f }, { "echowarp", 0.000f }, { "trumpet", 0.000f }, { "treadle", 0.844f }, { "florid", 0.000f }, { "pendamt", 0.000f }, { "pendrate", 2.075f }, { "pendlen", 1.093f }, { "pendswing", 0.798f }, { "orramt", 0.000f }, { "orryear", 2.204f }, { "idle", 0.000f }, { "echo", 0.000f }, { "echotime", 346.074f }, { "pedalnoise", 0.000f }, { "barrels", 0.000f }, { "seqmode", 1.000f }, { "chance", 0.597f }, { "every", 2.000f }, { "gradus", 2.000f }, { "bdepth", 0.297f }, { "arkon", 0.000f }, { "strict", 1.000f }, { "syllable", 2.000f }, { "arkdepth", 0.411f }, { "temper", 0.000f }, { "homekey", 8.000f }, { "level", 0.800f }, { "third", 0.350f }, { "revmix", 0.979f }, { "revdecay", 1.572f } } },
            { "Metalla", "Campana", { { "pressure", 0.256f }, { "moisture", 0.631f }, { "grit", 0.788f }, { "bowspeed", 0.379f }, { "morph", 2.959f }, { "thickness", 0.490f }, { "stiffness", 0.980f }, { "drift", 0.804f }, { "driftrate", 0.792f }, { "resonance", 0.167f }, { "attack", 0.532f }, { "release", 1.615f }, { "case", 0.013f }, { "bray", 0.484f }, { "chladni", 0.010f }, { "laybell", 0.000f }, { "laymemb", 0.000f }, { "layrod", 0.000f }, { "laytongue", 0.000f }, { "chexp", 2.050f }, { "vowel", 0.417f }, { "swell", 14.210f }, { "overlvl", 3.775f }, { "dronelvl", 0.000f }, { "dronenote", 3.000f }, { "droneoct", 2.000f }, { "dronefifth", 0.000f }, { "dronewidth", 0.582f }, { "dronedepth", 0.077f }, { "glasslvl", 0.973f }, { "jacklvl", 0.000f }, { "pluckpos", 0.164f }, { "quill", 0.511f }, { "buff", 0.048f }, { "comblvl", 0.000f }, { "tinehard", 0.956f }, { "tinedecay", 3.523f }, { "pipelvl", 0.000f }, { "pipereg", 0.000f }, { "pipeflue", 0.781f }, { "chiff", 0.474f }, { "pedal", 0.000f }, { "choirs", 0.000f }, { "actlvl", 0.000f }, { "acttype", 1.000f }, { "actvar", 0.629f }, { "bglvl", 0.000f }, { "space", 5.000f }, { "echotype", 3.000f }, { "roomtone", 0.000f }, { "trim", 13.1f }, { "sand", 0.000f }, { "grainms", 234.427f }, { "density", 77.371f }, { "scatter", 0.602f }, { "gpitch", 0.717f }, { "freeze", 0.000f }, { "figures", 0.000f }, { "sing", 0.000f }, { "janissary", 0.000f }, { "janmode", 1.000f }, { "combstyle", 0.000f }, { "janinst", 3.000f }, { "echodiv", 0.000f }, { "echowarp", 0.000f }, { "trumpet", 0.000f }, { "treadle", 0.583f }, { "florid", 1.000f }, { "pendamt", 0.000f }, { "pendrate", 0.104f }, { "pendlen", 1.749f }, { "pendswing", 0.493f }, { "orramt", 0.000f }, { "orryear", 31.432f }, { "idle", 0.000f }, { "echo", 0.000f }, { "echotime", 1458.940f }, { "pedalnoise", 0.000f }, { "barrels", 0.000f }, { "seqmode", 1.000f }, { "chance", 0.506f }, { "every", 5.000f }, { "gradus", 6.000f }, { "bdepth", 0.407f }, { "arkon", 0.000f }, { "strict", 1.000f }, { "syllable", 1.000f }, { "arkdepth", 0.702f }, { "temper", 1.000f }, { "homekey", 0.000f }, { "level", 0.800f }, { "third", 0.682f }, { "revmix", 0.602f }, { "revdecay", 0.996f } } },
            { "Metalla", "Bismuthum", { { "glasslvl", 0.0f }, { "pipelvl", 0.9f }, { "bglvl", 0.6f }, { "acttype", 1.0f }, { "chiff", 0.7f }, { "pipeflue", 0.6f }, { "space", 3.0f }, { "actlvl", 0.3f }, { "trim", 9.0f } } },
            { "Metalla", "Magnes", { { "morph", 2.0f }, { "resonance", 0.98f }, { "drift", 1.0f }, { "driftrate", 2.5f }, { "grit", 0.7f }, { "pressure", 0.75f }, { "bray", 0.8f }, { "trim", -6.6f } } },
            { "Metalla", "Ferrum", { { "glasslvl", 0.0f }, { "comblvl", 1.0f }, { "tinehard", 0.7f }, { "tinedecay", 4.0f }, { "space", 2.0f }, { "bglvl", 0.3f }, { "acttype", 4.0f }, { "trim", -1.9f } } },
            { "Ligna", "Fistula", { { "pressure", 0.116f }, { "moisture", 0.216f }, { "grit", 0.364f }, { "bowspeed", 0.168f }, { "morph", 2.433f }, { "thickness", 0.833f }, { "stiffness", 0.212f }, { "drift", 0.041f }, { "driftrate", 0.135f }, { "resonance", 0.850f }, { "attack", 0.041f }, { "release", 0.574f }, { "case", 0.292f }, { "bray", 0.259f }, { "chladni", 0.250f }, { "laybell", 0.000f }, { "laymemb", 0.000f }, { "layrod", 0.000f }, { "laytongue", 0.000f }, { "chexp", 2.347f }, { "vowel", 0.254f }, { "swell", 5.000f }, { "overlvl", 1.525f }, { "dronelvl", 0.000f }, { "dronenote", 0.000f }, { "droneoct", 3.000f }, { "dronefifth", 0.000f }, { "dronewidth", 0.582f }, { "dronedepth", 0.985f }, { "glasslvl", 0.240f }, { "jacklvl", 0.000f }, { "pluckpos", 0.391f }, { "quill", 0.041f }, { "buff", 0.466f }, { "comblvl", 0.000f }, { "tinehard", 0.498f }, { "tinedecay", 4.046f }, { "pipelvl", 0.982f }, { "pipereg", 0.000f }, { "pipeflue", 0.438f }, { "chiff", 0.389f }, { "pedal", 0.000f }, { "choirs", 1.000f }, { "actlvl", 0.189f }, { "acttype", 1.000f }, { "actvar", 0.363f }, { "bglvl", 0.000f }, { "space", 1.000f }, { "echotype", 0.000f }, { "roomtone", 0.000f }, { "trim", 13.2f }, { "sand", 0.000f }, { "grainms", 156.108f }, { "density", 9.830f }, { "scatter", 0.815f }, { "gpitch", 2.381f }, { "freeze", 0.000f }, { "figures", 0.000f }, { "sing", 0.000f }, { "janissary", 0.000f }, { "janmode", 1.000f }, { "combstyle", 0.000f }, { "janinst", 1.000f }, { "echodiv", 0.000f }, { "echowarp", 0.000f }, { "trumpet", 0.000f }, { "treadle", 0.430f }, { "florid", 0.000f }, { "pendamt", 0.000f }, { "pendrate", 3.830f }, { "pendlen", 0.873f }, { "pendswing", 0.815f }, { "orramt", 0.000f }, { "orryear", 15.320f }, { "idle", 0.000f }, { "echo", 0.000f }, { "echotime", 376.951f }, { "pedalnoise", 0.000f }, { "barrels", 0.000f }, { "seqmode", 0.000f }, { "chance", 0.076f }, { "every", 4.000f }, { "gradus", 3.000f }, { "bdepth", 0.689f }, { "arkon", 0.000f }, { "strict", 1.000f }, { "syllable", 2.000f }, { "arkdepth", 0.268f }, { "temper", 1.000f }, { "homekey", 0.000f }, { "level", 0.800f }, { "third", 0.269f }, { "revmix", 0.647f }, { "revdecay", 0.897f } } },
            { "Ligna", "Taxus", { { "pressure", 0.507f }, { "moisture", 0.959f }, { "grit", 0.019f }, { "bowspeed", 0.718f }, { "morph", 2.918f }, { "thickness", 0.845f }, { "stiffness", 0.589f }, { "drift", 0.339f }, { "driftrate", 1.506f }, { "resonance", 0.336f }, { "attack", 0.002f }, { "release", 0.250f }, { "case", 0.718f }, { "bray", 0.678f }, { "chladni", 0.930f }, { "laybell", 0.000f }, { "laymemb", 0.000f }, { "layrod", 0.000f }, { "laytongue", 0.000f }, { "chexp", 2.105f }, { "vowel", 0.079f }, { "swell", 11.979f }, { "overlvl", 1.046f }, { "dronelvl", 0.000f }, { "dronenote", 5.000f }, { "droneoct", 2.000f }, { "dronefifth", 0.000f }, { "dronewidth", 0.929f }, { "dronedepth", 0.510f }, { "glasslvl", 0.205f }, { "jacklvl", 0.801f }, { "pluckpos", 0.124f }, { "quill", 0.763f }, { "buff", 0.000f }, { "comblvl", 0.000f }, { "tinehard", 0.662f }, { "tinedecay", 2.769f }, { "pipelvl", 0.000f }, { "pipereg", 1.000f }, { "pipeflue", 0.426f }, { "chiff", 0.098f }, { "pedal", 0.000f }, { "choirs", 0.000f }, { "actlvl", 0.356f }, { "acttype", 0.000f }, { "actvar", 0.569f }, { "bglvl", 0.000f }, { "space", 3.000f }, { "echotype", 2.000f }, { "roomtone", 0.000f }, { "trim", -0.1f }, { "sand", 0.000f }, { "grainms", 13.285f }, { "density", 1.009f }, { "scatter", 0.391f }, { "gpitch", 6.353f }, { "freeze", 0.000f }, { "figures", 0.000f }, { "sing", 0.000f }, { "janissary", 0.000f }, { "janmode", 1.000f }, { "combstyle", 0.000f }, { "janinst", 3.000f }, { "echodiv", 0.000f }, { "echowarp", 0.000f }, { "trumpet", 0.000f }, { "treadle", 0.719f }, { "florid", 0.000f }, { "pendamt", 0.000f }, { "pendrate", 3.268f }, { "pendlen", 0.726f }, { "pendswing", 0.350f }, { "orramt", 0.000f }, { "orryear", 62.729f }, { "idle", 0.000f }, { "echo", 0.000f }, { "echotime", 1471.973f }, { "pedalnoise", 0.000f }, { "barrels", 0.000f }, { "seqmode", 0.000f }, { "chance", 0.349f }, { "every", 4.000f }, { "gradus", 12.000f }, { "bdepth", 0.750f }, { "arkon", 0.000f }, { "strict", 1.000f }, { "syllable", 0.000f }, { "arkdepth", 0.468f }, { "temper", 1.000f }, { "homekey", 0.000f }, { "level", 0.800f }, { "third", 0.493f }, { "revmix", 0.969f }, { "revdecay", 0.511f } } },
            { "Ligna", "Fraxinus", { { "pressure", 0.105f }, { "moisture", 0.501f }, { "grit", 0.500f }, { "bowspeed", 0.814f }, { "morph", 0.105f }, { "thickness", 0.312f }, { "stiffness", 0.438f }, { "drift", 0.197f }, { "driftrate", 1.649f }, { "resonance", 0.533f }, { "attack", 0.003f }, { "release", 0.307f }, { "case", 0.731f }, { "bray", 0.350f }, { "chladni", 0.250f }, { "laybell", 0.000f }, { "laymemb", 0.000f }, { "layrod", 0.000f }, { "laytongue", 0.000f }, { "chexp", 1.573f }, { "vowel", -0.867f }, { "swell", 2.000f }, { "overlvl", 1.804f }, { "dronelvl", 0.000f }, { "dronenote", 0.000f }, { "droneoct", 4.000f }, { "dronefifth", 0.000f }, { "dronewidth", 0.938f }, { "dronedepth", 0.787f }, { "glasslvl", 0.079f }, { "jacklvl", 0.859f }, { "pluckpos", 0.229f }, { "quill", 0.562f }, { "buff", 0.744f }, { "comblvl", 0.000f }, { "tinehard", 0.700f }, { "tinedecay", 1.269f }, { "pipelvl", 0.000f }, { "pipereg", 2.000f }, { "pipeflue", 0.609f }, { "chiff", 0.821f }, { "pedal", 0.000f }, { "choirs", 2.000f }, { "actlvl", 0.278f }, { "acttype", 0.000f }, { "actvar", 0.045f }, { "bglvl", 0.000f }, { "space", 1.000f }, { "echotype", 1.000f }, { "roomtone", 0.000f }, { "trim", -2.9f }, { "sand", 0.000f }, { "grainms", 13.598f }, { "density", 1.068f }, { "scatter", 0.989f }, { "gpitch", 3.396f }, { "freeze", 0.000f }, { "figures", 0.000f }, { "sing", 0.000f }, { "janissary", 0.000f }, { "janmode", 1.000f }, { "combstyle", 0.000f }, { "janinst", 2.000f }, { "echodiv", 0.000f }, { "echowarp", 0.000f }, { "trumpet", 0.000f }, { "treadle", 0.874f }, { "florid", 0.000f }, { "pendamt", 0.000f }, { "pendrate", 0.108f }, { "pendlen", 0.866f }, { "pendswing", 0.398f }, { "orramt", 0.000f }, { "orryear", 5.037f }, { "idle", 0.000f }, { "echo", 0.000f }, { "echotime", 555.930f }, { "pedalnoise", 0.000f }, { "barrels", 0.000f }, { "seqmode", 0.000f }, { "chance", 0.928f }, { "every", 7.000f }, { "gradus", 4.000f }, { "bdepth", 0.554f }, { "arkon", 0.000f }, { "strict", 1.000f }, { "syllable", 0.000f }, { "arkdepth", 0.382f }, { "temper", 1.000f }, { "homekey", 0.000f }, { "level", 0.800f }, { "third", 0.350f }, { "revmix", 0.970f }, { "revdecay", 0.501f } } },
            { "Ligna", "Picea", { { "glasslvl", 0.0f }, { "jacklvl", 1.0f }, { "buff", 0.85f }, { "quill", 0.4f }, { "pluckpos", 0.2f }, { "space", 2.0f }, { "revmix", 0.25f }, { "trim", -6.7f } } },
            { "Ligna", "Ebenus", { { "pressure", 0.649f }, { "moisture", 0.876f }, { "grit", 0.007f }, { "bowspeed", 0.981f }, { "morph", 1.843f }, { "thickness", 0.170f }, { "stiffness", 0.803f }, { "drift", 0.650f }, { "driftrate", 0.059f }, { "resonance", 0.166f }, { "attack", 0.020f }, { "release", 0.990f }, { "case", 0.486f }, { "bray", 0.007f }, { "chladni", 0.668f }, { "laybell", 0.000f }, { "laymemb", 0.000f }, { "layrod", 0.000f }, { "laytongue", 0.000f }, { "chexp", 1.741f }, { "vowel", -0.834f }, { "swell", 3.234f }, { "overlvl", 1.244f }, { "dronelvl", 0.000f }, { "dronenote", 3.000f }, { "droneoct", 2.000f }, { "dronefifth", 1.000f }, { "dronewidth", 0.972f }, { "dronedepth", 0.629f }, { "glasslvl", 0.076f }, { "jacklvl", 0.742f }, { "pluckpos", 0.390f }, { "quill", 0.396f }, { "buff", 0.000f }, { "comblvl", 0.000f }, { "tinehard", 0.015f }, { "tinedecay", 0.301f }, { "pipelvl", 0.000f }, { "pipereg", 1.000f }, { "pipeflue", 0.889f }, { "chiff", 0.800f }, { "pedal", 0.000f }, { "choirs", 2.000f }, { "actlvl", 0.321f }, { "acttype", 0.000f }, { "actvar", 0.041f }, { "bglvl", 0.000f }, { "space", 1.000f }, { "echotype", 1.000f }, { "roomtone", 0.000f }, { "trim", -7.3f }, { "sand", 0.000f }, { "grainms", 38.842f }, { "density", 46.053f }, { "scatter", 0.462f }, { "gpitch", 5.845f }, { "freeze", 0.000f }, { "figures", 0.000f }, { "sing", 0.000f }, { "janissary", 0.000f }, { "janmode", 1.000f }, { "combstyle", 0.000f }, { "janinst", 1.000f }, { "echodiv", 0.000f }, { "echowarp", 0.000f }, { "trumpet", 0.000f }, { "treadle", 0.147f }, { "florid", 1.000f }, { "pendamt", 0.000f }, { "pendrate", 0.110f }, { "pendlen", 1.284f }, { "pendswing", 0.495f }, { "orramt", 0.000f }, { "orryear", 109.278f }, { "idle", 0.000f }, { "echo", 0.000f }, { "echotime", 278.069f }, { "pedalnoise", 0.000f }, { "barrels", 0.000f }, { "seqmode", 1.000f }, { "chance", 0.007f }, { "every", 5.000f }, { "gradus", 4.000f }, { "bdepth", 0.714f }, { "arkon", 0.000f }, { "strict", 1.000f }, { "syllable", 1.000f }, { "arkdepth", 0.017f }, { "temper", 1.000f }, { "homekey", 0.000f }, { "level", 0.800f }, { "third", 0.340f }, { "revmix", 0.007f }, { "revdecay", 0.506f } } },
            { "Ligna", "Abies", { { "glasslvl", 0.0f }, { "jacklvl", 1.0f }, { "quill", 0.8f }, { "pluckpos", 0.12f }, { "space", 1.0f }, { "revmix", 0.2f }, { "actlvl", 0.4f }, { "trim", -7.3f } } },
            { "Ligna", "Pinna", { { "pressure", 0.036f }, { "moisture", 0.862f }, { "grit", 0.223f }, { "bowspeed", 0.863f }, { "morph", 2.784f }, { "thickness", 0.416f }, { "stiffness", 0.476f }, { "drift", 0.441f }, { "driftrate", 1.741f }, { "resonance", 0.850f }, { "attack", 3.853f }, { "release", 0.029f }, { "case", 0.352f }, { "bray", 0.271f }, { "chladni", 0.172f }, { "laybell", 0.000f }, { "laymemb", 0.000f }, { "layrod", 0.000f }, { "laytongue", 0.000f }, { "chexp", 2.160f }, { "vowel", 0.667f }, { "swell", 2.000f }, { "overlvl", 3.407f }, { "dronelvl", 0.000f }, { "dronenote", 0.000f }, { "droneoct", 3.000f }, { "dronefifth", 1.000f }, { "dronewidth", 0.530f }, { "dronedepth", 0.173f }, { "glasslvl", 0.534f }, { "jacklvl", 0.563f }, { "pluckpos", 0.236f }, { "quill", 0.972f }, { "buff", 0.146f }, { "comblvl", 0.205f }, { "tinehard", 0.212f }, { "tinedecay", 1.780f }, { "pipelvl", 0.293f }, { "pipereg", 2.000f }, { "pipeflue", 0.340f }, { "chiff", 0.396f }, { "pedal", 0.000f }, { "choirs", 1.000f }, { "actlvl", 0.000f }, { "acttype", 2.000f }, { "actvar", 0.633f }, { "bglvl", 0.000f }, { "space", 2.000f }, { "echotype", 2.000f }, { "roomtone", 0.000f }, { "trim", -5.6f }, { "sand", 0.000f }, { "grainms", 31.385f }, { "density", 18.949f }, { "scatter", 0.503f }, { "gpitch", 7.525f }, { "freeze", 0.000f }, { "figures", 0.000f }, { "sing", 0.000f }, { "janissary", 0.000f }, { "janmode", 1.000f }, { "combstyle", 0.000f }, { "janinst", 2.000f }, { "echodiv", 0.000f }, { "echowarp", 0.000f }, { "trumpet", 0.000f }, { "treadle", 0.235f }, { "florid", 0.000f }, { "pendamt", 0.000f }, { "pendrate", 0.275f }, { "pendlen", 1.494f }, { "pendswing", 0.647f }, { "orramt", 0.000f }, { "orryear", 77.491f }, { "idle", 0.000f }, { "echo", 0.000f }, { "echotime", 463.225f }, { "pedalnoise", 0.000f }, { "barrels", 0.000f }, { "seqmode", 1.000f }, { "chance", 0.250f }, { "every", 1.000f }, { "gradus", 10.000f }, { "bdepth", 0.862f }, { "arkon", 0.000f }, { "strict", 1.000f }, { "syllable", 1.000f }, { "arkdepth", 0.217f }, { "temper", 1.000f }, { "homekey", 0.000f }, { "level", 0.800f }, { "third", 0.350f }, { "revmix", 0.074f }, { "revdecay", 3.681f } } },
            { "Ligna", "Tibia", { { "pressure", 0.446f }, { "moisture", 0.086f }, { "grit", 0.497f }, { "bowspeed", 0.946f }, { "morph", 0.338f }, { "thickness", 0.736f }, { "stiffness", 0.415f }, { "drift", 0.802f }, { "driftrate", 0.806f }, { "resonance", 0.821f }, { "attack", 0.001f }, { "release", 0.343f }, { "case", 0.211f }, { "bray", 0.079f }, { "chladni", 0.208f }, { "laybell", 0.000f }, { "laymemb", 0.000f }, { "layrod", 0.000f }, { "laytongue", 0.000f }, { "chexp", 1.947f }, { "vowel", 0.615f }, { "swell", 4.000f }, { "overlvl", 2.379f }, { "dronelvl", 0.000f }, { "dronenote", 10.000f }, { "droneoct", 2.000f }, { "dronefifth", 0.000f }, { "dronewidth", 0.415f }, { "dronedepth", 0.459f }, { "glasslvl", 0.858f }, { "jacklvl", 0.357f }, { "pluckpos", 0.306f }, { "quill", 0.134f }, { "buff", 0.952f }, { "comblvl", 0.384f }, { "tinehard", 0.700f }, { "tinedecay", 0.317f }, { "pipelvl", 0.364f }, { "pipereg", 1.000f }, { "pipeflue", 0.228f }, { "chiff", 0.547f }, { "pedal", 0.000f }, { "choirs", 1.000f }, { "actlvl", 0.215f }, { "acttype", 1.000f }, { "actvar", 0.099f }, { "bglvl", 0.000f }, { "space", 1.000f }, { "echotype", 1.000f }, { "roomtone", 0.000f }, { "trim", 2.801f }, { "sand", 0.000f }, { "grainms", 10.317f }, { "density", 5.117f }, { "scatter", 0.412f }, { "gpitch", 3.945f }, { "freeze", 0.000f }, { "figures", 0.000f }, { "sing", 0.000f }, { "janissary", 0.000f }, { "janmode", 1.000f }, { "combstyle", 0.000f }, { "janinst", 3.000f }, { "echodiv", 0.000f }, { "echowarp", 0.000f }, { "trumpet", 0.000f }, { "treadle", 0.107f }, { "florid", 0.000f }, { "pendamt", 0.000f }, { "pendrate", 2.869f }, { "pendlen", 0.605f }, { "pendswing", 0.282f }, { "orramt", 0.000f }, { "orryear", 2.819f }, { "idle", 0.000f }, { "echo", 0.000f }, { "echotime", 42.188f }, { "pedalnoise", 0.000f }, { "barrels", 0.000f }, { "seqmode", 0.000f }, { "chance", 0.811f }, { "every", 4.000f }, { "gradus", 6.000f }, { "bdepth", 0.566f }, { "arkon", 0.000f }, { "strict", 1.000f }, { "syllable", 2.000f }, { "arkdepth", 0.919f }, { "temper", 2.000f }, { "homekey", 10.000f }, { "level", 0.800f }, { "third", 0.350f }, { "revmix", 0.685f }, { "revdecay", 3.308f } } },
            { "Ligna", "Quercus", { { "pressure", 0.576f }, { "moisture", 0.024f }, { "grit", 0.500f }, { "bowspeed", 0.407f }, { "morph", 0.291f }, { "thickness", 0.912f }, { "stiffness", 0.647f }, { "drift", 0.813f }, { "driftrate", 2.388f }, { "resonance", 0.342f }, { "attack", 0.005f }, { "release", 0.970f }, { "case", 0.209f }, { "bray", 0.100f }, { "chladni", 0.250f }, { "laybell", 0.000f }, { "laymemb", 0.000f }, { "layrod", 0.000f }, { "laytongue", 0.000f }, { "chexp", 1.791f }, { "vowel", -0.894f }, { "swell", 3.000f }, { "overlvl", 0.577f }, { "dronelvl", 0.000f }, { "dronenote", 0.000f }, { "droneoct", 2.000f }, { "dronefifth", 0.000f }, { "dronewidth", 0.804f }, { "dronedepth", 0.046f }, { "glasslvl", 0.163f }, { "jacklvl", 0.921f }, { "pluckpos", 0.273f }, { "quill", 0.696f }, { "buff", 0.000f }, { "comblvl", 0.000f }, { "tinehard", 0.518f }, { "tinedecay", 0.302f }, { "pipelvl", 0.000f }, { "pipereg", 0.000f }, { "pipeflue", 0.196f }, { "chiff", 0.041f }, { "pedal", 0.000f }, { "choirs", 2.000f }, { "actlvl", 0.426f }, { "acttype", 0.000f }, { "actvar", 0.351f }, { "bglvl", 0.000f }, { "space", 2.000f }, { "echotype", 0.000f }, { "roomtone", 0.000f }, { "trim", -5.4f }, { "sand", 0.000f }, { "grainms", 389.771f }, { "density", 3.817f }, { "scatter", 0.754f }, { "gpitch", 1.371f }, { "freeze", 0.000f }, { "figures", 0.000f }, { "sing", 0.000f }, { "janissary", 0.000f }, { "janmode", 1.000f }, { "combstyle", 0.000f }, { "janinst", 2.000f }, { "echodiv", 0.000f }, { "echowarp", 0.000f }, { "trumpet", 0.000f }, { "treadle", 0.054f }, { "florid", 1.000f }, { "pendamt", 0.000f }, { "pendrate", 0.168f }, { "pendlen", 0.818f }, { "pendswing", 0.875f }, { "orramt", 0.000f }, { "orryear", 12.636f }, { "idle", 0.000f }, { "echo", 0.000f }, { "echotime", 159.101f }, { "pedalnoise", 0.000f }, { "barrels", 0.000f }, { "seqmode", 1.000f }, { "chance", 0.555f }, { "every", 5.000f }, { "gradus", 5.000f }, { "bdepth", 0.578f }, { "arkon", 0.000f }, { "strict", 1.000f }, { "syllable", 0.000f }, { "arkdepth", 0.706f }, { "temper", 1.000f }, { "homekey", 0.000f }, { "level", 0.800f }, { "third", 0.350f }, { "revmix", 0.532f }, { "revdecay", 0.998f } } },
            { "Ligna", "Tilia", { { "pressure", 0.148f }, { "moisture", 0.417f }, { "grit", 0.292f }, { "bowspeed", 0.601f }, { "morph", 0.056f }, { "thickness", 0.487f }, { "stiffness", 0.952f }, { "drift", 0.571f }, { "driftrate", 0.456f }, { "resonance", 0.853f }, { "attack", 0.240f }, { "release", 1.114f }, { "case", 0.850f }, { "bray", 0.523f }, { "chladni", 0.135f }, { "laybell", 0.000f }, { "laymemb", 0.000f }, { "layrod", 0.000f }, { "laytongue", 0.000f }, { "chexp", 1.779f }, { "vowel", -0.906f }, { "swell", 13.053f }, { "overlvl", 3.949f }, { "dronelvl", 0.000f }, { "dronenote", 0.000f }, { "droneoct", 4.000f }, { "dronefifth", 0.000f }, { "dronewidth", 0.358f }, { "dronedepth", 0.579f }, { "glasslvl", 0.092f }, { "jacklvl", 0.000f }, { "pluckpos", 0.049f }, { "quill", 0.216f }, { "buff", 0.285f }, { "comblvl", 0.000f }, { "tinehard", 0.533f }, { "tinedecay", 1.763f }, { "pipelvl", 0.897f }, { "pipereg", 2.000f }, { "pipeflue", 0.124f }, { "chiff", 0.740f }, { "pedal", 0.525f }, { "choirs", 1.000f }, { "actlvl", 0.207f }, { "acttype", 1.000f }, { "actvar", 0.314f }, { "bglvl", 0.000f }, { "space", 1.000f }, { "echotype", 2.000f }, { "roomtone", 0.000f }, { "trim", 10.4f }, { "sand", 0.000f }, { "grainms", 52.681f }, { "density", 13.255f }, { "scatter", 0.996f }, { "gpitch", 1.778f }, { "freeze", 0.000f }, { "figures", 0.000f }, { "sing", 0.000f }, { "janissary", 0.000f }, { "janmode", 1.000f }, { "combstyle", 0.000f }, { "janinst", 2.000f }, { "echodiv", 0.000f }, { "echowarp", 0.000f }, { "trumpet", 0.000f }, { "treadle", 0.542f }, { "florid", 0.000f }, { "pendamt", 0.000f }, { "pendrate", 0.868f }, { "pendlen", 0.905f }, { "pendswing", 0.067f }, { "orramt", 0.000f }, { "orryear", 51.625f }, { "idle", 0.000f }, { "echo", 0.000f }, { "echotime", 1089.147f }, { "pedalnoise", 0.000f }, { "barrels", 0.000f }, { "seqmode", 0.000f }, { "chance", 0.513f }, { "every", 1.000f }, { "gradus", 6.000f }, { "bdepth", 0.139f }, { "arkon", 0.000f }, { "strict", 1.000f }, { "syllable", 1.000f }, { "arkdepth", 0.038f }, { "temper", 1.000f }, { "homekey", 0.000f }, { "level", 0.800f }, { "third", 0.935f }, { "revmix", 0.521f }, { "revdecay", 4.203f } } },
            { "Ligna", "Regale", { { "pressure", 0.660f }, { "moisture", 0.635f }, { "grit", 0.500f }, { "bowspeed", 0.640f }, { "morph", 0.207f }, { "thickness", 0.356f }, { "stiffness", 0.888f }, { "drift", 0.535f }, { "driftrate", 0.274f }, { "resonance", 0.595f }, { "attack", 2.644f }, { "release", 0.715f }, { "case", 0.109f }, { "bray", 0.350f }, { "chladni", 0.144f }, { "laybell", 0.000f }, { "laymemb", 0.000f }, { "layrod", 0.000f }, { "laytongue", 0.000f }, { "chexp", 1.937f }, { "vowel", -0.807f }, { "swell", 2.000f }, { "overlvl", 0.272f }, { "dronelvl", 0.000f }, { "dronenote", 6.000f }, { "droneoct", 2.000f }, { "dronefifth", 0.000f }, { "dronewidth", 0.799f }, { "dronedepth", 0.510f }, { "glasslvl", 0.429f }, { "jacklvl", 0.510f }, { "pluckpos", 0.477f }, { "quill", 0.214f }, { "buff", 0.544f }, { "comblvl", 0.230f }, { "tinehard", 0.342f }, { "tinedecay", 4.466f }, { "pipelvl", 0.475f }, { "pipereg", 1.000f }, { "pipeflue", 0.924f }, { "chiff", 0.902f }, { "pedal", 0.000f }, { "choirs", 2.000f }, { "actlvl", 0.000f }, { "acttype", 3.000f }, { "actvar", 0.785f }, { "bglvl", 0.000f }, { "space", 3.000f }, { "echotype", 1.000f }, { "roomtone", 0.000f }, { "trim", 5.6f }, { "sand", 0.000f }, { "grainms", 192.310f }, { "density", 1.344f }, { "scatter", 0.153f }, { "gpitch", 5.186f }, { "freeze", 0.000f }, { "figures", 0.000f }, { "sing", 0.000f }, { "janissary", 0.000f }, { "janmode", 1.000f }, { "combstyle", 0.000f }, { "janinst", 4.000f }, { "echodiv", 0.000f }, { "echowarp", 0.000f }, { "trumpet", 0.000f }, { "treadle", 0.376f }, { "florid", 1.000f }, { "pendamt", 0.000f }, { "pendrate", 2.636f }, { "pendlen", 1.185f }, { "pendswing", 0.123f }, { "orramt", 0.000f }, { "orryear", 4.681f }, { "idle", 0.000f }, { "echo", 0.000f }, { "echotime", 41.203f }, { "pedalnoise", 0.000f }, { "barrels", 0.000f }, { "seqmode", 1.000f }, { "chance", 0.029f }, { "every", 3.000f }, { "gradus", 12.000f }, { "bdepth", 0.742f }, { "arkon", 0.000f }, { "strict", 1.000f }, { "syllable", 2.000f }, { "arkdepth", 0.451f }, { "temper", 2.000f }, { "homekey", 6.000f }, { "level", 0.800f }, { "third", 0.350f }, { "revmix", 0.699f }, { "revdecay", 1.849f } } },
            { "Ligna", "Cupressus", { { "pressure", 0.850f }, { "moisture", 0.901f }, { "grit", 0.500f }, { "bowspeed", 0.989f }, { "morph", 2.350f }, { "thickness", 0.453f }, { "stiffness", 0.589f }, { "drift", 0.252f }, { "driftrate", 0.218f }, { "resonance", 0.141f }, { "attack", 0.190f }, { "release", 1.764f }, { "case", 0.772f }, { "bray", 0.062f }, { "chladni", 0.250f }, { "laybell", 0.000f }, { "laymemb", 0.000f }, { "layrod", 0.000f }, { "laytongue", 0.000f }, { "chexp", 1.516f }, { "vowel", 0.549f }, { "swell", 2.000f }, { "overlvl", 3.954f }, { "dronelvl", 0.000f }, { "dronenote", 0.000f }, { "droneoct", 3.000f }, { "dronefifth", 1.000f }, { "dronewidth", 0.351f }, { "dronedepth", 0.415f }, { "glasslvl", 0.034f }, { "jacklvl", 0.000f }, { "pluckpos", 0.442f }, { "quill", 0.159f }, { "buff", 0.650f }, { "comblvl", 0.000f }, { "tinehard", 0.700f }, { "tinedecay", 0.336f }, { "pipelvl", 0.809f }, { "pipereg", 1.000f }, { "pipeflue", 0.132f }, { "chiff", 0.564f }, { "pedal", 0.451f }, { "choirs", 1.000f }, { "actlvl", 0.234f }, { "acttype", 1.000f }, { "actvar", 0.506f }, { "bglvl", 0.000f }, { "space", 4.000f }, { "echotype", 2.000f }, { "roomtone", 0.000f }, { "trim", 11.1f }, { "sand", 0.000f }, { "grainms", 30.472f }, { "density", 45.941f }, { "scatter", 0.921f }, { "gpitch", 7.255f }, { "freeze", 0.000f }, { "figures", 0.000f }, { "sing", 0.000f }, { "janissary", 0.000f }, { "janmode", 1.000f }, { "combstyle", 0.000f }, { "janinst", 3.000f }, { "echodiv", 0.000f }, { "echowarp", 0.000f }, { "trumpet", 0.000f }, { "treadle", 0.592f }, { "florid", 1.000f }, { "pendamt", 0.000f }, { "pendrate", 0.342f }, { "pendlen", 0.302f }, { "pendswing", 0.237f }, { "orramt", 0.000f }, { "orryear", 17.494f }, { "idle", 0.000f }, { "echo", 0.000f }, { "echotime", 144.939f }, { "pedalnoise", 0.000f }, { "barrels", 0.000f }, { "seqmode", 0.000f }, { "chance", 0.882f }, { "every", 3.000f }, { "gradus", 7.000f }, { "bdepth", 0.805f }, { "arkon", 0.000f }, { "strict", 1.000f }, { "syllable", 0.000f }, { "arkdepth", 0.436f }, { "temper", 1.000f }, { "homekey", 0.000f }, { "level", 0.800f }, { "third", 0.175f }, { "revmix", 0.653f }, { "revdecay", 9.463f } } },
            { "Ligna", "Cedrus", { { "pressure", 0.238f }, { "moisture", 0.080f }, { "grit", 0.327f }, { "bowspeed", 0.330f }, { "morph", 2.655f }, { "thickness", 0.554f }, { "stiffness", 0.253f }, { "drift", 0.798f }, { "driftrate", 0.104f }, { "resonance", 0.140f }, { "attack", 0.010f }, { "release", 0.526f }, { "case", 0.079f }, { "bray", 0.827f }, { "chladni", 0.484f }, { "laybell", 0.000f }, { "laymemb", 0.000f }, { "layrod", 0.000f }, { "laytongue", 0.000f }, { "chexp", 2.112f }, { "vowel", 0.079f }, { "swell", 6.336f }, { "overlvl", 3.962f }, { "dronelvl", 0.000f }, { "dronenote", 8.000f }, { "droneoct", 3.000f }, { "dronefifth", 0.000f }, { "dronewidth", 0.689f }, { "dronedepth", 0.184f }, { "glasslvl", 0.247f }, { "jacklvl", 0.982f }, { "pluckpos", 0.316f }, { "quill", 0.830f }, { "buff", 0.960f }, { "comblvl", 0.000f }, { "tinehard", 0.165f }, { "tinedecay", 7.138f }, { "pipelvl", 0.000f }, { "pipereg", 0.000f }, { "pipeflue", 0.198f }, { "chiff", 0.512f }, { "pedal", 0.000f }, { "choirs", 2.000f }, { "actlvl", 0.498f }, { "acttype", 0.000f }, { "actvar", 0.829f }, { "bglvl", 0.000f }, { "space", 2.000f }, { "echotype", 0.000f }, { "roomtone", 0.000f }, { "trim", 3.392f }, { "sand", 0.000f }, { "grainms", 297.834f }, { "density", 16.607f }, { "scatter", 0.386f }, { "gpitch", 10.046f }, { "freeze", 0.000f }, { "figures", 0.000f }, { "sing", 0.000f }, { "janissary", 0.000f }, { "janmode", 1.000f }, { "combstyle", 0.000f }, { "janinst", 3.000f }, { "echodiv", 0.000f }, { "echowarp", 0.000f }, { "trumpet", 0.000f }, { "treadle", 0.007f }, { "florid", 0.000f }, { "pendamt", 0.000f }, { "pendrate", 0.243f }, { "pendlen", 1.368f }, { "pendswing", 0.524f }, { "orramt", 0.000f }, { "orryear", 58.573f }, { "idle", 0.000f }, { "echo", 0.000f }, { "echotime", 44.201f }, { "pedalnoise", 0.000f }, { "barrels", 0.000f }, { "seqmode", 1.000f }, { "chance", 0.076f }, { "every", 2.000f }, { "gradus", 2.000f }, { "bdepth", 0.272f }, { "arkon", 0.000f }, { "strict", 1.000f }, { "syllable", 0.000f }, { "arkdepth", 0.624f }, { "temper", 1.000f }, { "homekey", 0.000f }, { "level", 0.800f }, { "third", 0.493f }, { "revmix", 0.755f }, { "revdecay", 3.622f } } },
            { "Ligna", "Calamus", { { "pressure", 0.332f }, { "moisture", 0.935f }, { "grit", 0.157f }, { "bowspeed", 0.797f }, { "morph", 2.849f }, { "thickness", 0.294f }, { "stiffness", 0.096f }, { "drift", 0.924f }, { "driftrate", 3.255f }, { "resonance", 0.683f }, { "attack", 0.264f }, { "release", 0.925f }, { "case", 0.270f }, { "bray", 0.350f }, { "chladni", 0.250f }, { "laybell", 0.000f }, { "laymemb", 0.000f }, { "layrod", 0.000f }, { "laytongue", 0.000f }, { "chexp", 1.597f }, { "vowel", -0.822f }, { "swell", 8.000f }, { "overlvl", 1.698f }, { "dronelvl", 0.000f }, { "dronenote", 0.000f }, { "droneoct", 3.000f }, { "dronefifth", 1.000f }, { "dronewidth", 0.787f }, { "dronedepth", 0.879f }, { "glasslvl", 0.180f }, { "jacklvl", 0.000f }, { "pluckpos", 0.061f }, { "quill", 0.328f }, { "buff", 0.613f }, { "comblvl", 0.000f }, { "tinehard", 0.263f }, { "tinedecay", 7.708f }, { "pipelvl", 0.774f }, { "pipereg", 1.000f }, { "pipeflue", 0.307f }, { "chiff", 0.559f }, { "pedal", 0.000f }, { "choirs", 2.000f }, { "actlvl", 0.158f }, { "acttype", 1.000f }, { "actvar", 0.394f }, { "bglvl", 0.000f }, { "space", 5.000f }, { "echotype", 1.000f }, { "roomtone", 0.000f }, { "trim", 11.9f }, { "sand", 0.000f }, { "grainms", 104.401f }, { "density", 1.567f }, { "scatter", 0.988f }, { "gpitch", 9.986f }, { "freeze", 0.000f }, { "figures", 0.000f }, { "sing", 0.000f }, { "janissary", 0.000f }, { "janmode", 1.000f }, { "combstyle", 0.000f }, { "janinst", 0.000f }, { "echodiv", 0.000f }, { "echowarp", 0.000f }, { "trumpet", 0.000f }, { "treadle", 0.838f }, { "florid", 1.000f }, { "pendamt", 0.000f }, { "pendrate", 0.125f }, { "pendlen", 0.647f }, { "pendswing", 0.425f }, { "orramt", 0.000f }, { "orryear", 2.002f }, { "idle", 0.000f }, { "echo", 0.000f }, { "echotime", 48.067f }, { "pedalnoise", 0.000f }, { "barrels", 0.000f }, { "seqmode", 0.000f }, { "chance", 0.359f }, { "every", 4.000f }, { "gradus", 11.000f }, { "bdepth", 0.038f }, { "arkon", 0.000f }, { "strict", 1.000f }, { "syllable", 1.000f }, { "arkdepth", 0.210f }, { "temper", 1.000f }, { "homekey", 0.000f }, { "level", 0.800f }, { "third", 0.350f }, { "revmix", 0.580f }, { "revdecay", 3.140f } } },
            { "Ligna", "Pirus", { { "pressure", 0.611f }, { "moisture", 0.809f }, { "grit", 0.500f }, { "bowspeed", 0.294f }, { "morph", 2.686f }, { "thickness", 0.708f }, { "stiffness", 0.281f }, { "drift", 0.633f }, { "driftrate", 0.033f }, { "resonance", 0.825f }, { "attack", 0.086f }, { "release", 1.026f }, { "case", 0.479f }, { "bray", 0.350f }, { "chladni", 0.250f }, { "laybell", 0.000f }, { "laymemb", 0.000f }, { "layrod", 0.000f }, { "laytongue", 0.000f }, { "chexp", 2.005f }, { "vowel", -0.098f }, { "swell", 4.000f }, { "overlvl", 0.511f }, { "dronelvl", 0.000f }, { "dronenote", 0.000f }, { "droneoct", 3.000f }, { "dronefifth", 1.000f }, { "dronewidth", 0.991f }, { "dronedepth", 0.454f }, { "glasslvl", 0.280f }, { "jacklvl", 0.000f }, { "pluckpos", 0.468f }, { "quill", 0.756f }, { "buff", 0.913f }, { "comblvl", 0.000f }, { "tinehard", 0.094f }, { "tinedecay", 5.261f }, { "pipelvl", 0.837f }, { "pipereg", 1.000f }, { "pipeflue", 0.851f }, { "chiff", 0.587f }, { "pedal", 0.000f }, { "choirs", 0.000f }, { "actlvl", 0.193f }, { "acttype", 1.000f }, { "actvar", 0.812f }, { "bglvl", 0.000f }, { "space", 1.000f }, { "echotype", 0.000f }, { "roomtone", 0.000f }, { "trim", 4.2f }, { "sand", 0.000f }, { "grainms", 20.092f }, { "density", 71.016f }, { "scatter", 0.368f }, { "gpitch", 1.259f }, { "freeze", 0.000f }, { "figures", 0.000f }, { "sing", 0.000f }, { "janissary", 0.000f }, { "janmode", 1.000f }, { "combstyle", 0.000f }, { "janinst", 3.000f }, { "echodiv", 0.000f }, { "echowarp", 0.000f }, { "trumpet", 0.000f }, { "treadle", 0.299f }, { "florid", 0.000f }, { "pendamt", 0.000f }, { "pendrate", 1.266f }, { "pendlen", 0.902f }, { "pendswing", 0.088f }, { "orramt", 0.000f }, { "orryear", 50.342f }, { "idle", 0.000f }, { "echo", 0.000f }, { "echotime", 322.136f }, { "pedalnoise", 0.000f }, { "barrels", 0.000f }, { "seqmode", 1.000f }, { "chance", 0.409f }, { "every", 7.000f }, { "gradus", 2.000f }, { "bdepth", 0.840f }, { "arkon", 0.000f }, { "strict", 1.000f }, { "syllable", 2.000f }, { "arkdepth", 0.979f }, { "temper", 1.000f }, { "homekey", 0.000f }, { "level", 0.800f }, { "third", 0.188f }, { "revmix", 0.548f }, { "revdecay", 0.597f } } },
            { "Ligna", "Acer", { { "pressure", 0.816f }, { "moisture", 0.072f }, { "grit", 0.473f }, { "bowspeed", 0.858f }, { "morph", 2.211f }, { "thickness", 0.797f }, { "stiffness", 0.057f }, { "drift", 0.402f }, { "driftrate", 0.136f }, { "resonance", 0.807f }, { "attack", 0.018f }, { "release", 0.212f }, { "case", 0.429f }, { "bray", 0.350f }, { "chladni", 0.250f }, { "laybell", 0.000f }, { "laymemb", 0.000f }, { "layrod", 0.000f }, { "laytongue", 0.000f }, { "chexp", 1.846f }, { "vowel", -0.491f }, { "swell", 4.000f }, { "overlvl", 2.962f }, { "dronelvl", 0.000f }, { "dronenote", 0.000f }, { "droneoct", 3.000f }, { "dronefifth", 0.000f }, { "dronewidth", 0.423f }, { "dronedepth", 0.423f }, { "glasslvl", 0.013f }, { "jacklvl", 0.992f }, { "pluckpos", 0.086f }, { "quill", 0.475f }, { "buff", 0.559f }, { "comblvl", 0.000f }, { "tinehard", 0.700f }, { "tinedecay", 0.495f }, { "pipelvl", 0.000f }, { "pipereg", 2.000f }, { "pipeflue", 0.377f }, { "chiff", 0.981f }, { "pedal", 0.000f }, { "choirs", 2.000f }, { "actlvl", 0.488f }, { "acttype", 0.000f }, { "actvar", 0.618f }, { "bglvl", 0.000f }, { "space", 3.000f }, { "echotype", 2.000f }, { "roomtone", 0.000f }, { "trim", -0.0f }, { "sand", 0.000f }, { "grainms", 42.374f }, { "density", 21.369f }, { "scatter", 0.265f }, { "gpitch", 11.226f }, { "freeze", 0.000f }, { "figures", 0.000f }, { "sing", 0.000f }, { "janissary", 0.000f }, { "janmode", 1.000f }, { "combstyle", 0.000f }, { "janinst", 2.000f }, { "echodiv", 0.000f }, { "echowarp", 0.000f }, { "trumpet", 0.000f }, { "treadle", 0.327f }, { "florid", 0.000f }, { "pendamt", 0.000f }, { "pendrate", 2.506f }, { "pendlen", 1.963f }, { "pendswing", 0.960f }, { "orramt", 0.000f }, { "orryear", 237.540f }, { "idle", 0.000f }, { "echo", 0.000f }, { "echotime", 1011.377f }, { "pedalnoise", 0.000f }, { "barrels", 0.000f }, { "seqmode", 1.000f }, { "chance", 0.630f }, { "every", 5.000f }, { "gradus", 3.000f }, { "bdepth", 0.342f }, { "arkon", 0.000f }, { "strict", 1.000f }, { "syllable", 1.000f }, { "arkdepth", 0.990f }, { "temper", 1.000f }, { "homekey", 0.000f }, { "level", 0.800f }, { "third", 0.231f }, { "revmix", 0.865f }, { "revdecay", 5.003f } } },
            { "Ligna", "Plectrum", { { "pressure", 0.802f }, { "moisture", 0.288f }, { "grit", 0.500f }, { "bowspeed", 0.755f }, { "morph", 2.264f }, { "thickness", 0.984f }, { "stiffness", 0.869f }, { "drift", 0.813f }, { "driftrate", 0.020f }, { "resonance", 0.446f }, { "attack", 1.504f }, { "release", 0.014f }, { "case", 0.051f }, { "bray", 0.350f }, { "chladni", 0.118f }, { "laybell", 0.000f }, { "laymemb", 0.000f }, { "layrod", 0.000f }, { "laytongue", 0.000f }, { "chexp", 1.942f }, { "vowel", 0.564f }, { "swell", 4.000f }, { "overlvl", 2.437f }, { "dronelvl", 0.000f }, { "dronenote", 4.000f }, { "droneoct", 1.000f }, { "dronefifth", 0.000f }, { "dronewidth", 0.781f }, { "dronedepth", 0.829f }, { "glasslvl", 0.783f }, { "jacklvl", 0.211f }, { "pluckpos", 0.437f }, { "quill", 0.901f }, { "buff", 0.986f }, { "comblvl", 0.000f }, { "tinehard", 0.616f }, { "tinedecay", 0.717f }, { "pipelvl", 0.329f }, { "pipereg", 2.000f }, { "pipeflue", 0.843f }, { "chiff", 0.882f }, { "pedal", 0.000f }, { "choirs", 0.000f }, { "actlvl", 0.216f }, { "acttype", 0.000f }, { "actvar", 0.773f }, { "bglvl", 0.000f }, { "space", 4.000f }, { "echotype", 1.000f }, { "roomtone", 0.000f }, { "trim", 1.8f }, { "sand", 0.000f }, { "grainms", 233.007f }, { "density", 25.312f }, { "scatter", 0.725f }, { "gpitch", 0.589f }, { "freeze", 0.000f }, { "figures", 0.000f }, { "sing", 0.000f }, { "janissary", 0.000f }, { "janmode", 1.000f }, { "combstyle", 0.000f }, { "janinst", 3.000f }, { "echodiv", 0.000f }, { "echowarp", 0.000f }, { "trumpet", 0.000f }, { "treadle", 0.222f }, { "florid", 1.000f }, { "pendamt", 0.000f }, { "pendrate", 0.120f }, { "pendlen", 0.805f }, { "pendswing", 0.805f }, { "orramt", 0.000f }, { "orryear", 122.198f }, { "idle", 0.000f }, { "echo", 0.000f }, { "echotime", 212.473f }, { "pedalnoise", 0.000f }, { "barrels", 0.000f }, { "seqmode", 0.000f }, { "chance", 0.293f }, { "every", 6.000f }, { "gradus", 4.000f }, { "bdepth", 0.892f }, { "arkon", 0.000f }, { "strict", 1.000f }, { "syllable", 1.000f }, { "arkdepth", 0.676f }, { "temper", 1.000f }, { "homekey", 4.000f }, { "level", 0.800f }, { "third", 0.031f }, { "revmix", 0.795f }, { "revdecay", 0.882f } } },
            { "Ligna", "Juglans", { { "pressure", 0.314f }, { "moisture", 0.990f }, { "grit", 0.496f }, { "bowspeed", 0.944f }, { "morph", 2.472f }, { "thickness", 0.866f }, { "stiffness", 0.974f }, { "drift", 0.673f }, { "driftrate", 1.716f }, { "resonance", 0.311f }, { "attack", 0.143f }, { "release", 1.474f }, { "case", 0.522f }, { "bray", 0.446f }, { "chladni", 0.951f }, { "laybell", 0.000f }, { "laymemb", 0.000f }, { "layrod", 0.000f }, { "laytongue", 0.000f }, { "chexp", 2.060f }, { "vowel", 0.331f }, { "swell", 9.376f }, { "overlvl", 1.315f }, { "dronelvl", 0.000f }, { "dronenote", 6.000f }, { "droneoct", 2.000f }, { "dronefifth", 0.000f }, { "dronewidth", 0.898f }, { "dronedepth", 0.491f }, { "glasslvl", 0.134f }, { "jacklvl", 0.000f }, { "pluckpos", 0.275f }, { "quill", 0.138f }, { "buff", 0.776f }, { "comblvl", 0.000f }, { "tinehard", 0.915f }, { "tinedecay", 0.306f }, { "pipelvl", 0.938f }, { "pipereg", 2.000f }, { "pipeflue", 0.349f }, { "chiff", 0.185f }, { "pedal", 0.000f }, { "choirs", 1.000f }, { "actlvl", 0.152f }, { "acttype", 1.000f }, { "actvar", 0.468f }, { "bglvl", 0.000f }, { "space", 5.000f }, { "echotype", 1.000f }, { "roomtone", 0.000f }, { "trim", 11.1f }, { "sand", 0.000f }, { "grainms", 113.997f }, { "density", 1.488f }, { "scatter", 0.729f }, { "gpitch", 0.762f }, { "freeze", 0.000f }, { "figures", 0.000f }, { "sing", 0.000f }, { "janissary", 0.000f }, { "janmode", 1.000f }, { "combstyle", 0.000f }, { "janinst", 1.000f }, { "echodiv", 0.000f }, { "echowarp", 0.000f }, { "trumpet", 0.000f }, { "treadle", 0.060f }, { "florid", 1.000f }, { "pendamt", 0.000f }, { "pendrate", 1.484f }, { "pendlen", 1.584f }, { "pendswing", 0.162f }, { "orramt", 0.000f }, { "orryear", 94.292f }, { "idle", 0.000f }, { "echo", 0.000f }, { "echotime", 1446.814f }, { "pedalnoise", 0.000f }, { "barrels", 0.000f }, { "seqmode", 1.000f }, { "chance", 0.694f }, { "every", 8.000f }, { "gradus", 9.000f }, { "bdepth", 0.406f }, { "arkon", 0.000f }, { "strict", 1.000f }, { "syllable", 2.000f }, { "arkdepth", 0.474f }, { "temper", 1.000f }, { "homekey", 0.000f }, { "level", 0.800f }, { "third", 0.087f }, { "revmix", 0.557f }, { "revdecay", 0.531f } } },
            { "Ligna", "Buxus", { { "glasslvl", 0.0f }, { "jacklvl", 0.9f }, { "buff", 1.0f }, { "quill", 0.1f }, { "actlvl", 0.7f }, { "pedalnoise", 0.8f }, { "space", 1.0f }, { "trim", -6.9f } } },
            { "Lapides", "Haematites", { { "pressure", 0.556f }, { "moisture", 0.004f }, { "grit", 0.380f }, { "bowspeed", 0.258f }, { "morph", 2.949f }, { "thickness", 0.510f }, { "stiffness", 0.857f }, { "drift", 0.100f }, { "driftrate", 0.208f }, { "resonance", 0.106f }, { "attack", 1.568f }, { "release", 3.828f }, { "case", 0.664f }, { "bray", 0.350f }, { "chladni", 0.031f }, { "laybell", 0.000f }, { "laymemb", 0.000f }, { "layrod", 0.000f }, { "laytongue", 0.000f }, { "chexp", 2.225f }, { "vowel", 0.908f }, { "swell", 3.000f }, { "overlvl", 1.247f }, { "dronelvl", 0.000f }, { "dronenote", 2.000f }, { "droneoct", 3.000f }, { "dronefifth", 0.000f }, { "dronewidth", 0.592f }, { "dronedepth", 0.353f }, { "glasslvl", 0.646f }, { "jacklvl", 0.000f }, { "pluckpos", 0.162f }, { "quill", 0.641f }, { "buff", 0.823f }, { "comblvl", 0.000f }, { "tinehard", 0.065f }, { "tinedecay", 8.081f }, { "pipelvl", 0.000f }, { "pipereg", 1.000f }, { "pipeflue", 0.458f }, { "chiff", 0.605f }, { "pedal", 0.000f }, { "choirs", 1.000f }, { "actlvl", 0.000f }, { "acttype", 3.000f }, { "actvar", 0.686f }, { "bglvl", 0.000f }, { "space", 4.000f }, { "echotype", 2.000f }, { "roomtone", 0.027f }, { "trim", -0.1f }, { "sand", 0.000f }, { "grainms", 63.960f }, { "density", 2.025f }, { "scatter", 0.174f }, { "gpitch", 5.590f }, { "freeze", 0.000f }, { "figures", 0.000f }, { "sing", 0.000f }, { "janissary", 0.000f }, { "janmode", 1.000f }, { "combstyle", 0.000f }, { "janinst", 4.000f }, { "echodiv", 0.000f }, { "echowarp", 0.000f }, { "trumpet", 0.000f }, { "treadle", 0.084f }, { "florid", 0.000f }, { "pendamt", 0.000f }, { "pendrate", 2.421f }, { "pendlen", 1.212f }, { "pendswing", 0.225f }, { "orramt", 0.000f }, { "orryear", 6.186f }, { "idle", 0.000f }, { "echo", 0.000f }, { "echotime", 285.038f }, { "pedalnoise", 0.000f }, { "barrels", 0.000f }, { "seqmode", 1.000f }, { "chance", 0.514f }, { "every", 1.000f }, { "gradus", 12.000f }, { "bdepth", 0.509f }, { "arkon", 0.000f }, { "strict", 1.000f }, { "syllable", 1.000f }, { "arkdepth", 0.426f }, { "temper", 1.000f }, { "homekey", 2.000f }, { "level", 0.800f }, { "third", 0.350f }, { "revmix", 0.725f }, { "revdecay", 5.785f } } },
            { "Lapides", "Fornix", { { "pressure", 0.075f }, { "moisture", 0.564f }, { "grit", 0.500f }, { "bowspeed", 0.723f }, { "morph", 2.379f }, { "thickness", 0.618f }, { "stiffness", 0.375f }, { "drift", 0.329f }, { "driftrate", 0.406f }, { "resonance", 0.229f }, { "attack", 0.867f }, { "release", 7.127f }, { "case", 0.119f }, { "bray", 0.187f }, { "chladni", 0.236f }, { "laybell", 0.000f }, { "laymemb", 0.000f }, { "layrod", 0.000f }, { "laytongue", 0.000f }, { "chexp", 1.661f }, { "vowel", 0.025f }, { "swell", 5.000f }, { "overlvl", 1.093f }, { "dronelvl", 0.000f }, { "dronenote", 0.000f }, { "droneoct", 2.000f }, { "dronefifth", 0.000f }, { "dronewidth", 0.807f }, { "dronedepth", 0.022f }, { "glasslvl", 0.754f }, { "jacklvl", 0.000f }, { "pluckpos", 0.403f }, { "quill", 0.855f }, { "buff", 0.729f }, { "comblvl", 0.000f }, { "tinehard", 0.278f }, { "tinedecay", 2.157f }, { "pipelvl", 0.000f }, { "pipereg", 1.000f }, { "pipeflue", 0.260f }, { "chiff", 0.139f }, { "pedal", 0.000f }, { "choirs", 0.000f }, { "actlvl", 0.000f }, { "acttype", 3.000f }, { "actvar", 0.631f }, { "bglvl", 0.000f }, { "space", 5.000f }, { "echotype", 1.000f }, { "roomtone", 0.000f }, { "trim", 3.8f }, { "sand", 0.000f }, { "grainms", 11.909f }, { "density", 1.527f }, { "scatter", 0.524f }, { "gpitch", 8.549f }, { "freeze", 0.000f }, { "figures", 0.000f }, { "sing", 0.000f }, { "janissary", 0.000f }, { "janmode", 1.000f }, { "combstyle", 0.000f }, { "janinst", 2.000f }, { "echodiv", 4.000f }, { "echowarp", 0.229f }, { "trumpet", 0.000f }, { "treadle", 0.945f }, { "florid", 0.000f }, { "pendamt", 0.000f }, { "pendrate", 0.369f }, { "pendlen", 1.769f }, { "pendswing", 0.637f }, { "orramt", 0.000f }, { "orryear", 17.537f }, { "idle", 0.000f }, { "echo", 0.714f }, { "echotime", 187.518f }, { "pedalnoise", 0.000f }, { "barrels", 0.000f }, { "seqmode", 0.000f }, { "chance", 0.541f }, { "every", 2.000f }, { "gradus", 11.000f }, { "bdepth", 0.131f }, { "arkon", 0.000f }, { "strict", 1.000f }, { "syllable", 0.000f }, { "arkdepth", 0.833f }, { "temper", 1.000f }, { "homekey", 0.000f }, { "level", 0.800f }, { "third", 0.181f }, { "revmix", 0.326f }, { "revdecay", 0.515f } } },
            { "Lapides", "Tholus", { { "pressure", 0.253f }, { "moisture", 0.238f }, { "grit", 0.500f }, { "bowspeed", 0.703f }, { "morph", 0.112f }, { "thickness", 0.596f }, { "stiffness", 0.388f }, { "drift", 0.326f }, { "driftrate", 3.005f }, { "resonance", 0.182f }, { "attack", 2.843f }, { "release", 4.300f }, { "case", 0.017f }, { "bray", 0.282f }, { "chladni", 0.250f }, { "laybell", 0.000f }, { "laymemb", 0.000f }, { "layrod", 0.000f }, { "laytongue", 0.000f }, { "chexp", 2.090f }, { "vowel", -0.202f }, { "swell", 5.000f }, { "overlvl", 1.148f }, { "dronelvl", 0.000f }, { "dronenote", 0.000f }, { "droneoct", 1.000f }, { "dronefifth", 1.000f }, { "dronewidth", 0.323f }, { "dronedepth", 0.440f }, { "glasslvl", 0.939f }, { "jacklvl", 0.000f }, { "pluckpos", 0.121f }, { "quill", 0.073f }, { "buff", 0.122f }, { "comblvl", 0.000f }, { "tinehard", 0.350f }, { "tinedecay", 8.405f }, { "pipelvl", 0.000f }, { "pipereg", 0.000f }, { "pipeflue", 0.800f }, { "chiff", 0.506f }, { "pedal", 0.000f }, { "choirs", 2.000f }, { "actlvl", 0.000f }, { "acttype", 4.000f }, { "actvar", 0.829f }, { "bglvl", 0.000f }, { "space", 0.000f }, { "echotype", 0.000f }, { "roomtone", 0.000f }, { "trim", 0.3f }, { "sand", 0.000f }, { "grainms", 381.012f }, { "density", 1.686f }, { "scatter", 0.521f }, { "gpitch", 6.310f }, { "freeze", 0.000f }, { "figures", 0.000f }, { "sing", 0.000f }, { "janissary", 0.000f }, { "janmode", 1.000f }, { "combstyle", 0.000f }, { "janinst", 2.000f }, { "echodiv", 0.000f }, { "echowarp", 0.000f }, { "trumpet", 0.000f }, { "treadle", 0.333f }, { "florid", 0.000f }, { "pendamt", 0.000f }, { "pendrate", 0.123f }, { "pendlen", 1.843f }, { "pendswing", 0.386f }, { "orramt", 0.000f }, { "orryear", 14.158f }, { "idle", 0.000f }, { "echo", 0.473f }, { "echotime", 879.284f }, { "pedalnoise", 0.000f }, { "barrels", 0.000f }, { "seqmode", 0.000f }, { "chance", 0.946f }, { "every", 8.000f }, { "gradus", 3.000f }, { "bdepth", 0.064f }, { "arkon", 0.000f }, { "strict", 1.000f }, { "syllable", 1.000f }, { "arkdepth", 0.073f }, { "temper", 1.000f }, { "homekey", 0.000f }, { "level", 0.800f }, { "third", 0.350f }, { "revmix", 0.383f }, { "revdecay", 0.585f } } },
            { "Lapides", "Columna", { { "pressure", 0.914f }, { "moisture", 0.097f }, { "grit", 0.500f }, { "bowspeed", 0.495f }, { "morph", 0.030f }, { "thickness", 0.576f }, { "stiffness", 0.615f }, { "drift", 0.055f }, { "driftrate", 1.186f }, { "resonance", 0.452f }, { "attack", 0.219f }, { "release", 0.619f }, { "case", 0.221f }, { "bray", 0.135f }, { "chladni", 0.134f }, { "laybell", 0.000f }, { "laymemb", 0.000f }, { "layrod", 0.000f }, { "laytongue", 0.000f }, { "chexp", 2.062f }, { "vowel", 0.243f }, { "swell", 4.000f }, { "overlvl", 0.229f }, { "dronelvl", 0.000f }, { "dronenote", 0.000f }, { "droneoct", 4.000f }, { "dronefifth", 1.000f }, { "dronewidth", 0.167f }, { "dronedepth", 0.463f }, { "glasslvl", 0.969f }, { "jacklvl", 0.000f }, { "pluckpos", 0.475f }, { "quill", 0.150f }, { "buff", 0.431f }, { "comblvl", 0.000f }, { "tinehard", 0.637f }, { "tinedecay", 3.936f }, { "pipelvl", 0.000f }, { "pipereg", 2.000f }, { "pipeflue", 0.117f }, { "chiff", 0.343f }, { "pedal", 0.000f }, { "choirs", 0.000f }, { "actlvl", 0.178f }, { "acttype", 4.000f }, { "actvar", 0.614f }, { "bglvl", 0.000f }, { "space", 1.000f }, { "echotype", 0.000f }, { "roomtone", 0.000f }, { "trim", 4.2f }, { "sand", 0.000f }, { "grainms", 142.293f }, { "density", 3.322f }, { "scatter", 0.210f }, { "gpitch", 2.152f }, { "freeze", 0.000f }, { "figures", 0.000f }, { "sing", 0.000f }, { "janissary", 0.000f }, { "janmode", 1.000f }, { "combstyle", 0.000f }, { "janinst", 1.000f }, { "echodiv", 6.000f }, { "echowarp", 0.614f }, { "trumpet", 0.000f }, { "treadle", 0.693f }, { "florid", 0.000f }, { "pendamt", 0.000f }, { "pendrate", 0.860f }, { "pendlen", 1.081f }, { "pendswing", 0.652f }, { "orramt", 0.000f }, { "orryear", 131.779f }, { "idle", 0.000f }, { "echo", 0.561f }, { "echotime", 264.349f }, { "pedalnoise", 0.000f }, { "barrels", 0.000f }, { "seqmode", 1.000f }, { "chance", 0.838f }, { "every", 3.000f }, { "gradus", 10.000f }, { "bdepth", 0.134f }, { "arkon", 0.000f }, { "strict", 1.000f }, { "syllable", 1.000f }, { "arkdepth", 0.262f }, { "temper", 1.000f }, { "homekey", 0.000f }, { "level", 0.800f }, { "third", 0.350f }, { "revmix", 0.472f }, { "revdecay", 0.879f } } },
            { "Lapides", "Crypta", { { "pressure", 0.332f }, { "moisture", 0.107f }, { "grit", 0.086f }, { "bowspeed", 0.387f }, { "morph", 1.639f }, { "thickness", 0.454f }, { "stiffness", 0.287f }, { "drift", 0.701f }, { "driftrate", 0.039f }, { "resonance", 0.215f }, { "attack", 2.433f }, { "release", 2.774f }, { "case", 0.715f }, { "bray", 0.959f }, { "chladni", 0.950f }, { "laybell", 0.000f }, { "laymemb", 0.000f }, { "layrod", 0.000f }, { "laytongue", 0.000f }, { "chexp", 1.572f }, { "vowel", -0.822f }, { "swell", 8.822f }, { "overlvl", 0.631f }, { "dronelvl", 0.000f }, { "dronenote", 10.000f }, { "droneoct", 3.000f }, { "dronefifth", 0.000f }, { "dronewidth", 0.741f }, { "dronedepth", 0.884f }, { "glasslvl", 0.986f }, { "jacklvl", 0.000f }, { "pluckpos", 0.223f }, { "quill", 0.769f }, { "buff", 0.771f }, { "comblvl", 0.000f }, { "tinehard", 0.532f }, { "tinedecay", 7.755f }, { "pipelvl", 0.000f }, { "pipereg", 2.000f }, { "pipeflue", 0.591f }, { "chiff", 0.536f }, { "pedal", 0.000f }, { "choirs", 1.000f }, { "actlvl", 0.000f }, { "acttype", 1.000f }, { "actvar", 0.088f }, { "bglvl", 0.000f }, { "space", 5.000f }, { "echotype", 2.000f }, { "roomtone", 0.294f }, { "trim", -5.3f }, { "sand", 0.000f }, { "grainms", 52.061f }, { "density", 17.009f }, { "scatter", 0.081f }, { "gpitch", 4.349f }, { "freeze", 0.000f }, { "figures", 0.000f }, { "sing", 0.000f }, { "janissary", 0.000f }, { "janmode", 1.000f }, { "combstyle", 0.000f }, { "janinst", 2.000f }, { "echodiv", 0.000f }, { "echowarp", 0.000f }, { "trumpet", 0.000f }, { "treadle", 0.315f }, { "florid", 0.000f }, { "pendamt", 0.000f }, { "pendrate", 3.937f }, { "pendlen", 0.481f }, { "pendswing", 0.983f }, { "orramt", 0.000f }, { "orryear", 14.713f }, { "idle", 0.000f }, { "echo", 0.000f }, { "echotime", 1017.999f }, { "pedalnoise", 0.000f }, { "barrels", 0.000f }, { "seqmode", 0.000f }, { "chance", 0.283f }, { "every", 2.000f }, { "gradus", 10.000f }, { "bdepth", 0.499f }, { "arkon", 0.000f }, { "strict", 1.000f }, { "syllable", 2.000f }, { "arkdepth", 0.367f }, { "temper", 2.000f }, { "homekey", 3.000f }, { "level", 0.800f }, { "third", 0.094f }, { "revmix", 0.718f }, { "revdecay", 7.226f } } },
            { "Lapides", "Absis", { { "pressure", 0.367f }, { "moisture", 0.389f }, { "grit", 0.480f }, { "bowspeed", 0.396f }, { "morph", 1.768f }, { "thickness", 0.374f }, { "stiffness", 0.337f }, { "drift", 0.074f }, { "driftrate", 3.320f }, { "resonance", 0.340f }, { "attack", 1.186f }, { "release", 3.469f }, { "case", 0.358f }, { "bray", 0.350f }, { "chladni", 0.250f }, { "laybell", 0.000f }, { "laymemb", 0.000f }, { "layrod", 0.000f }, { "laytongue", 0.000f }, { "chexp", 1.764f }, { "vowel", -0.591f }, { "swell", 8.000f }, { "overlvl", 1.659f }, { "dronelvl", 0.000f }, { "dronenote", 0.000f }, { "droneoct", 3.000f }, { "dronefifth", 1.000f }, { "dronewidth", 0.058f }, { "dronedepth", 0.283f }, { "glasslvl", 0.723f }, { "jacklvl", 0.000f }, { "pluckpos", 0.216f }, { "quill", 0.742f }, { "buff", 0.011f }, { "comblvl", 0.000f }, { "tinehard", 0.082f }, { "tinedecay", 8.837f }, { "pipelvl", 0.000f }, { "pipereg", 1.000f }, { "pipeflue", 0.715f }, { "chiff", 0.573f }, { "pedal", 0.000f }, { "choirs", 1.000f }, { "actlvl", 0.226f }, { "acttype", 1.000f }, { "actvar", 0.043f }, { "bglvl", 0.000f }, { "space", 2.000f }, { "echotype", 2.000f }, { "roomtone", 0.000f }, { "trim", -2.6f }, { "sand", 0.000f }, { "grainms", 27.134f }, { "density", 1.379f }, { "scatter", 0.495f }, { "gpitch", 9.224f }, { "freeze", 0.000f }, { "figures", 0.000f }, { "sing", 0.000f }, { "janissary", 0.000f }, { "janmode", 1.000f }, { "combstyle", 0.000f }, { "janinst", 2.000f }, { "echodiv", 3.000f }, { "echowarp", 0.000f }, { "trumpet", 0.000f }, { "treadle", 0.273f }, { "florid", 0.000f }, { "pendamt", 0.000f }, { "pendrate", 0.557f }, { "pendlen", 1.206f }, { "pendswing", 0.929f }, { "orramt", 0.000f }, { "orryear", 58.190f }, { "idle", 0.000f }, { "echo", 0.393f }, { "echotime", 592.461f }, { "pedalnoise", 0.000f }, { "barrels", 0.000f }, { "seqmode", 1.000f }, { "chance", 0.438f }, { "every", 2.000f }, { "gradus", 4.000f }, { "bdepth", 0.858f }, { "arkon", 0.000f }, { "strict", 1.000f }, { "syllable", 1.000f }, { "arkdepth", 0.014f }, { "temper", 1.000f }, { "homekey", 0.000f }, { "level", 0.800f }, { "third", 0.350f }, { "revmix", 0.048f }, { "revdecay", 0.500f } } },
            { "Lapides", "Sardonyx", { { "pressure", 0.233f }, { "moisture", 0.676f }, { "grit", 0.029f }, { "bowspeed", 0.416f }, { "morph", 2.739f }, { "thickness", 0.296f }, { "stiffness", 0.714f }, { "drift", 0.317f }, { "driftrate", 0.391f }, { "resonance", 0.030f }, { "attack", 0.786f }, { "release", 4.102f }, { "case", 0.088f }, { "bray", 0.110f }, { "chladni", 0.250f }, { "laybell", 0.000f }, { "laymemb", 0.000f }, { "layrod", 0.000f }, { "laytongue", 0.000f }, { "chexp", 1.578f }, { "vowel", -0.325f }, { "swell", 6.000f }, { "overlvl", 0.652f }, { "dronelvl", 0.000f }, { "dronenote", 2.000f }, { "droneoct", 2.000f }, { "dronefifth", 1.000f }, { "dronewidth", 0.485f }, { "dronedepth", 0.098f }, { "glasslvl", 0.831f }, { "jacklvl", 0.000f }, { "pluckpos", 0.222f }, { "quill", 0.150f }, { "buff", 0.848f }, { "comblvl", 0.000f }, { "tinehard", 0.350f }, { "tinedecay", 2.749f }, { "pipelvl", 0.000f }, { "pipereg", 1.000f }, { "pipeflue", 0.113f }, { "chiff", 0.481f }, { "pedal", 0.000f }, { "choirs", 1.000f }, { "actlvl", 0.169f }, { "acttype", 2.000f }, { "actvar", 0.697f }, { "bglvl", 0.000f }, { "space", 4.000f }, { "echotype", 2.000f }, { "roomtone", 0.167f }, { "trim", 11.3f }, { "sand", 0.000f }, { "grainms", 10.343f }, { "density", 5.199f }, { "scatter", 0.601f }, { "gpitch", 11.665f }, { "freeze", 0.000f }, { "figures", 0.000f }, { "sing", 0.000f }, { "janissary", 0.000f }, { "janmode", 1.000f }, { "combstyle", 0.000f }, { "janinst", 1.000f }, { "echodiv", 0.000f }, { "echowarp", 0.000f }, { "trumpet", 0.000f }, { "treadle", 0.859f }, { "florid", 0.000f }, { "pendamt", 0.000f }, { "pendrate", 0.941f }, { "pendlen", 1.358f }, { "pendswing", 0.536f }, { "orramt", 0.000f }, { "orryear", 14.429f }, { "idle", 0.000f }, { "echo", 0.000f }, { "echotime", 516.595f }, { "pedalnoise", 0.000f }, { "barrels", 0.000f }, { "seqmode", 0.000f }, { "chance", 0.349f }, { "every", 8.000f }, { "gradus", 6.000f }, { "bdepth", 0.872f }, { "arkon", 0.000f }, { "strict", 1.000f }, { "syllable", 1.000f }, { "arkdepth", 0.971f }, { "temper", 0.000f }, { "homekey", 2.000f }, { "level", 0.800f }, { "third", 0.350f }, { "revmix", 0.863f }, { "revdecay", 5.081f } } },
            { "Lapides", "Achates", { { "pressure", 0.438f }, { "moisture", 0.624f }, { "grit", 0.299f }, { "bowspeed", 0.957f }, { "morph", 2.974f }, { "thickness", 0.362f }, { "stiffness", 0.235f }, { "drift", 0.363f }, { "driftrate", 0.026f }, { "resonance", 0.197f }, { "attack", 1.978f }, { "release", 6.323f }, { "case", 0.782f }, { "bray", 0.251f }, { "chladni", 0.135f }, { "laybell", 0.000f }, { "laymemb", 0.000f }, { "layrod", 0.000f }, { "laytongue", 0.000f }, { "chexp", 2.357f }, { "vowel", 0.669f }, { "swell", 8.000f }, { "overlvl", 3.492f }, { "dronelvl", 0.000f }, { "dronenote", 6.000f }, { "droneoct", 4.000f }, { "dronefifth", 1.000f }, { "dronewidth", 0.817f }, { "dronedepth", 0.952f }, { "glasslvl", 0.939f }, { "jacklvl", 0.000f }, { "pluckpos", 0.124f }, { "quill", 0.183f }, { "buff", 0.140f }, { "comblvl", 0.000f }, { "tinehard", 0.552f }, { "tinedecay", 0.300f }, { "pipelvl", 0.000f }, { "pipereg", 1.000f }, { "pipeflue", 0.562f }, { "chiff", 0.603f }, { "pedal", 0.000f }, { "choirs", 1.000f }, { "actlvl", 0.119f }, { "acttype", 1.000f }, { "actvar", 0.310f }, { "bglvl", 0.000f }, { "space", 5.000f }, { "echotype", 0.000f }, { "roomtone", 0.146f }, { "trim", -3.2f }, { "sand", 0.000f }, { "grainms", 26.932f }, { "density", 5.547f }, { "scatter", 0.391f }, { "gpitch", 10.980f }, { "freeze", 0.000f }, { "figures", 0.000f }, { "sing", 0.000f }, { "janissary", 0.000f }, { "janmode", 1.000f }, { "combstyle", 0.000f }, { "janinst", 1.000f }, { "echodiv", 0.000f }, { "echowarp", 0.000f }, { "trumpet", 0.000f }, { "treadle", 0.613f }, { "florid", 0.000f }, { "pendamt", 0.000f }, { "pendrate", 0.119f }, { "pendlen", 1.285f }, { "pendswing", 0.666f }, { "orramt", 0.000f }, { "orryear", 48.571f }, { "idle", 0.000f }, { "echo", 0.000f }, { "echotime", 521.847f }, { "pedalnoise", 0.000f }, { "barrels", 0.000f }, { "seqmode", 1.000f }, { "chance", 0.484f }, { "every", 7.000f }, { "gradus", 7.000f }, { "bdepth", 0.949f }, { "arkon", 0.000f }, { "strict", 1.000f }, { "syllable", 1.000f }, { "arkdepth", 0.050f }, { "temper", 1.000f }, { "homekey", 6.000f }, { "level", 0.800f }, { "third", 0.350f }, { "revmix", 0.754f }, { "revdecay", 10.557f } } },
            { "Lapides", "Basaltes", { { "pressure", 0.114f }, { "moisture", 0.365f }, { "grit", 0.086f }, { "bowspeed", 0.600f }, { "morph", 2.132f }, { "thickness", 0.691f }, { "stiffness", 0.957f }, { "drift", 0.627f }, { "driftrate", 0.557f }, { "resonance", 0.467f }, { "attack", 3.690f }, { "release", 3.353f }, { "case", 0.893f }, { "bray", 0.296f }, { "chladni", 0.295f }, { "laybell", 0.000f }, { "laymemb", 0.000f }, { "layrod", 0.000f }, { "laytongue", 0.000f }, { "chexp", 1.921f }, { "vowel", 0.076f }, { "swell", 13.204f }, { "overlvl", 2.185f }, { "dronelvl", 0.632f }, { "dronenote", 6.000f }, { "droneoct", 2.000f }, { "dronefifth", 1.000f }, { "dronewidth", 0.999f }, { "dronedepth", 0.492f }, { "glasslvl", 0.629f }, { "jacklvl", 0.000f }, { "pluckpos", 0.381f }, { "quill", 0.731f }, { "buff", 0.194f }, { "comblvl", 0.000f }, { "tinehard", 0.760f }, { "tinedecay", 0.511f }, { "pipelvl", 0.000f }, { "pipereg", 1.000f }, { "pipeflue", 0.323f }, { "chiff", 0.642f }, { "pedal", 0.000f }, { "choirs", 1.000f }, { "actlvl", 0.292f }, { "acttype", 3.000f }, { "actvar", 0.612f }, { "bglvl", 0.000f }, { "space", 0.000f }, { "echotype", 1.000f }, { "roomtone", 0.000f }, { "trim", 6.3f }, { "sand", 0.000f }, { "grainms", 26.891f }, { "density", 1.015f }, { "scatter", 0.516f }, { "gpitch", 4.152f }, { "freeze", 0.000f }, { "figures", 0.000f }, { "sing", 0.000f }, { "janissary", 0.000f }, { "janmode", 1.000f }, { "combstyle", 0.000f }, { "janinst", 4.000f }, { "echodiv", 0.000f }, { "echowarp", 0.000f }, { "trumpet", 0.000f }, { "treadle", 0.793f }, { "florid", 1.000f }, { "pendamt", 0.000f }, { "pendrate", 0.163f }, { "pendlen", 0.839f }, { "pendswing", 0.691f }, { "orramt", 0.000f }, { "orryear", 188.918f }, { "idle", 0.000f }, { "echo", 0.000f }, { "echotime", 845.108f }, { "pedalnoise", 0.000f }, { "barrels", 0.000f }, { "seqmode", 0.000f }, { "chance", 0.651f }, { "every", 1.000f }, { "gradus", 7.000f }, { "bdepth", 0.144f }, { "arkon", 0.000f }, { "strict", 1.000f }, { "syllable", 0.000f }, { "arkdepth", 0.024f }, { "temper", 1.000f }, { "homekey", 6.000f }, { "level", 0.800f }, { "third", 0.231f }, { "revmix", 0.871f }, { "revdecay", 7.835f } } },
            { "Lapides", "Marmor", { { "space", 4.0f }, { "revmix", 0.55f }, { "drift", 0.2f }, { "pressure", 0.6f }, { "trim", 0.8f } } },
            { "Lapides", "Lazurium", { { "pressure", 0.512f }, { "moisture", 0.605f }, { "grit", 0.234f }, { "bowspeed", 0.799f }, { "morph", 2.843f }, { "thickness", 0.887f }, { "stiffness", 0.543f }, { "drift", 0.984f }, { "driftrate", 0.026f }, { "resonance", 0.883f }, { "attack", 2.595f }, { "release", 6.808f }, { "case", 0.873f }, { "bray", 0.736f }, { "chladni", 0.438f }, { "laybell", 0.000f }, { "laymemb", 0.000f }, { "layrod", 0.000f }, { "laytongue", 0.000f }, { "chexp", 1.757f }, { "vowel", -0.448f }, { "swell", 11.531f }, { "overlvl", 0.991f }, { "dronelvl", 0.729f }, { "dronenote", 2.000f }, { "droneoct", 2.000f }, { "dronefifth", 1.000f }, { "dronewidth", 0.504f }, { "dronedepth", 0.049f }, { "glasslvl", 0.844f }, { "jacklvl", 0.000f }, { "pluckpos", 0.399f }, { "quill", 0.389f }, { "buff", 0.797f }, { "comblvl", 0.000f }, { "tinehard", 0.841f }, { "tinedecay", 0.335f }, { "pipelvl", 0.000f }, { "pipereg", 0.000f }, { "pipeflue", 0.677f }, { "chiff", 0.852f }, { "pedal", 0.000f }, { "choirs", 1.000f }, { "actlvl", 0.000f }, { "acttype", 2.000f }, { "actvar", 0.545f }, { "bglvl", 0.000f }, { "space", 5.000f }, { "echotype", 1.000f }, { "roomtone", 0.000f }, { "trim", -7.0f }, { "sand", 0.000f }, { "grainms", 19.779f }, { "density", 34.511f }, { "scatter", 0.118f }, { "gpitch", 6.863f }, { "freeze", 0.000f }, { "figures", 0.000f }, { "sing", 0.000f }, { "janissary", 0.000f }, { "janmode", 1.000f }, { "combstyle", 0.000f }, { "janinst", 1.000f }, { "echodiv", 0.000f }, { "echowarp", 0.000f }, { "trumpet", 0.000f }, { "treadle", 0.103f }, { "florid", 0.000f }, { "pendamt", 0.000f }, { "pendrate", 2.396f }, { "pendlen", 0.883f }, { "pendswing", 0.561f }, { "orramt", 0.000f }, { "orryear", 210.350f }, { "idle", 0.000f }, { "echo", 0.000f }, { "echotime", 683.678f }, { "pedalnoise", 0.000f }, { "barrels", 0.000f }, { "seqmode", 0.000f }, { "chance", 0.208f }, { "every", 3.000f }, { "gradus", 11.000f }, { "bdepth", 0.977f }, { "arkon", 0.000f }, { "strict", 1.000f }, { "syllable", 2.000f }, { "arkdepth", 0.820f }, { "temper", 1.000f }, { "homekey", 2.000f }, { "level", 0.800f }, { "third", 0.274f }, { "revmix", 0.667f }, { "revdecay", 4.932f } } },
            { "Lapides", "Porphyrites", { { "pressure", 0.723f }, { "moisture", 0.798f }, { "grit", 0.500f }, { "bowspeed", 0.599f }, { "morph", 1.850f }, { "thickness", 0.058f }, { "stiffness", 0.754f }, { "drift", 0.229f }, { "driftrate", 0.105f }, { "resonance", 0.026f }, { "attack", 3.917f }, { "release", 4.989f }, { "case", 0.320f }, { "bray", 0.095f }, { "chladni", 0.250f }, { "laybell", 0.000f }, { "laymemb", 0.000f }, { "layrod", 0.000f }, { "laytongue", 0.000f }, { "chexp", 1.887f }, { "vowel", -0.838f }, { "swell", 3.000f }, { "overlvl", 3.437f }, { "dronelvl", 0.803f }, { "dronenote", 10.000f }, { "droneoct", 2.000f }, { "dronefifth", 1.000f }, { "dronewidth", 0.619f }, { "dronedepth", 0.270f }, { "glasslvl", 0.921f }, { "jacklvl", 0.000f }, { "pluckpos", 0.422f }, { "quill", 0.187f }, { "buff", 0.463f }, { "comblvl", 0.000f }, { "tinehard", 0.401f }, { "tinedecay", 1.875f }, { "pipelvl", 0.000f }, { "pipereg", 0.000f }, { "pipeflue", 0.061f }, { "chiff", 0.382f }, { "pedal", 0.000f }, { "choirs", 1.000f }, { "actlvl", 0.092f }, { "acttype", 3.000f }, { "actvar", 0.319f }, { "bglvl", 0.000f }, { "space", 4.000f }, { "echotype", 1.000f }, { "roomtone", 0.000f }, { "trim", -5.6f }, { "sand", 0.000f }, { "grainms", 155.554f }, { "density", 32.333f }, { "scatter", 0.726f }, { "gpitch", 9.700f }, { "freeze", 0.000f }, { "figures", 0.000f }, { "sing", 0.000f }, { "janissary", 0.000f }, { "janmode", 1.000f }, { "combstyle", 0.000f }, { "janinst", 1.000f }, { "echodiv", 0.000f }, { "echowarp", 0.000f }, { "trumpet", 0.000f }, { "treadle", 0.815f }, { "florid", 0.000f }, { "pendamt", 0.000f }, { "pendrate", 1.050f }, { "pendlen", 1.351f }, { "pendswing", 0.265f }, { "orramt", 0.000f }, { "orryear", 203.331f }, { "idle", 0.000f }, { "echo", 0.000f }, { "echotime", 563.915f }, { "pedalnoise", 0.000f }, { "barrels", 0.000f }, { "seqmode", 1.000f }, { "chance", 0.529f }, { "every", 2.000f }, { "gradus", 8.000f }, { "bdepth", 0.944f }, { "arkon", 0.000f }, { "strict", 1.000f }, { "syllable", 2.000f }, { "arkdepth", 0.349f }, { "temper", 2.000f }, { "homekey", 10.000f }, { "level", 0.800f }, { "third", 0.350f }, { "revmix", 0.511f }, { "revdecay", 4.556f } } },
            { "Lapides", "Alabastrum", { { "pressure", 0.389f }, { "moisture", 0.555f }, { "grit", 0.292f }, { "bowspeed", 0.890f }, { "morph", 0.092f }, { "thickness", 0.646f }, { "stiffness", 0.484f }, { "drift", 0.702f }, { "driftrate", 0.934f }, { "resonance", 0.245f }, { "attack", 1.410f }, { "release", 7.162f }, { "case", 0.715f }, { "bray", 0.051f }, { "chladni", 0.250f }, { "laybell", 0.000f }, { "laymemb", 0.000f }, { "layrod", 0.000f }, { "laytongue", 0.000f }, { "chexp", 1.827f }, { "vowel", -0.228f }, { "swell", 3.000f }, { "overlvl", 2.331f }, { "dronelvl", 0.808f }, { "dronenote", 2.000f }, { "droneoct", 3.000f }, { "dronefifth", 0.000f }, { "dronewidth", 0.657f }, { "dronedepth", 0.324f }, { "glasslvl", 0.737f }, { "jacklvl", 0.000f }, { "pluckpos", 0.357f }, { "quill", 0.180f }, { "buff", 0.974f }, { "comblvl", 0.000f }, { "tinehard", 0.075f }, { "tinedecay", 3.257f }, { "pipelvl", 0.000f }, { "pipereg", 1.000f }, { "pipeflue", 0.392f }, { "chiff", 0.136f }, { "pedal", 0.000f }, { "choirs", 0.000f }, { "actlvl", 0.000f }, { "acttype", 2.000f }, { "actvar", 0.275f }, { "bglvl", 0.000f }, { "space", 5.000f }, { "echotype", 0.000f }, { "roomtone", 0.000f }, { "trim", -8.0f }, { "sand", 0.000f }, { "grainms", 15.031f }, { "density", 12.133f }, { "scatter", 0.674f }, { "gpitch", 0.338f }, { "freeze", 0.000f }, { "figures", 0.000f }, { "sing", 0.000f }, { "janissary", 0.000f }, { "janmode", 1.000f }, { "combstyle", 0.000f }, { "janinst", 4.000f }, { "echodiv", 0.000f }, { "echowarp", 0.000f }, { "trumpet", 0.000f }, { "treadle", 0.465f }, { "florid", 1.000f }, { "pendamt", 0.000f }, { "pendrate", 0.164f }, { "pendlen", 0.779f }, { "pendswing", 0.092f }, { "orramt", 0.000f }, { "orryear", 2.002f }, { "idle", 0.000f }, { "echo", 0.000f }, { "echotime", 67.315f }, { "pedalnoise", 0.000f }, { "barrels", 0.000f }, { "seqmode", 1.000f }, { "chance", 0.052f }, { "every", 4.000f }, { "gradus", 11.000f }, { "bdepth", 0.571f }, { "arkon", 0.000f }, { "strict", 1.000f }, { "syllable", 2.000f }, { "arkdepth", 0.594f }, { "temper", 1.000f }, { "homekey", 2.000f }, { "level", 0.800f }, { "third", 0.350f }, { "revmix", 0.797f }, { "revdecay", 7.461f } } },
            { "Lapides", "Iaspis", { { "pressure", 0.527f }, { "moisture", 0.876f }, { "grit", 0.500f }, { "bowspeed", 0.649f }, { "morph", 2.274f }, { "thickness", 0.224f }, { "stiffness", 0.019f }, { "drift", 0.244f }, { "driftrate", 0.021f }, { "resonance", 0.850f }, { "attack", 1.764f }, { "release", 6.100f }, { "case", 0.353f }, { "bray", 0.072f }, { "chladni", 0.250f }, { "laybell", 0.000f }, { "laymemb", 0.000f }, { "layrod", 0.000f }, { "laytongue", 0.000f }, { "chexp", 1.913f }, { "vowel", -0.714f }, { "swell", 3.000f }, { "overlvl", 3.072f }, { "dronelvl", 0.570f }, { "dronenote", 2.000f }, { "droneoct", 2.000f }, { "dronefifth", 0.000f }, { "dronewidth", 0.899f }, { "dronedepth", 0.099f }, { "glasslvl", 0.659f }, { "jacklvl", 0.000f }, { "pluckpos", 0.088f }, { "quill", 0.739f }, { "buff", 0.137f }, { "comblvl", 0.000f }, { "tinehard", 0.700f }, { "tinedecay", 0.774f }, { "pipelvl", 0.000f }, { "pipereg", 2.000f }, { "pipeflue", 0.685f }, { "chiff", 0.154f }, { "pedal", 0.000f }, { "choirs", 2.000f }, { "actlvl", 0.000f }, { "acttype", 2.000f }, { "actvar", 0.506f }, { "bglvl", 0.000f }, { "space", 4.000f }, { "echotype", 2.000f }, { "roomtone", 0.000f }, { "trim", 2.2f }, { "sand", 0.000f }, { "grainms", 68.322f }, { "density", 2.037f }, { "scatter", 0.154f }, { "gpitch", 10.913f }, { "freeze", 0.000f }, { "figures", 0.000f }, { "sing", 0.000f }, { "janissary", 0.000f }, { "janmode", 1.000f }, { "combstyle", 0.000f }, { "janinst", 2.000f }, { "echodiv", 0.000f }, { "echowarp", 0.000f }, { "trumpet", 0.000f }, { "treadle", 0.766f }, { "florid", 0.000f }, { "pendamt", 0.000f }, { "pendrate", 0.916f }, { "pendlen", 1.460f }, { "pendswing", 0.401f }, { "orramt", 0.000f }, { "orryear", 3.707f }, { "idle", 0.000f }, { "echo", 0.000f }, { "echotime", 41.748f }, { "pedalnoise", 0.000f }, { "barrels", 0.000f }, { "seqmode", 0.000f }, { "chance", 0.639f }, { "every", 3.000f }, { "gradus", 2.000f }, { "bdepth", 0.400f }, { "arkon", 0.000f }, { "strict", 1.000f }, { "syllable", 0.000f }, { "arkdepth", 0.925f }, { "temper", 0.000f }, { "homekey", 2.000f }, { "level", 0.800f }, { "third", 0.350f }, { "revmix", 0.805f }, { "revdecay", 5.874f } } },
            { "Lapides", "Onyx", { { "pressure", 0.141f }, { "moisture", 0.002f }, { "grit", 0.500f }, { "bowspeed", 0.949f }, { "morph", 2.229f }, { "thickness", 0.990f }, { "stiffness", 0.643f }, { "drift", 0.928f }, { "driftrate", 2.079f }, { "resonance", 0.300f }, { "attack", 1.056f }, { "release", 3.224f }, { "case", 0.289f }, { "bray", 0.350f }, { "chladni", 0.220f }, { "laybell", 0.000f }, { "laymemb", 0.000f }, { "layrod", 0.000f }, { "laytongue", 0.000f }, { "chexp", 1.918f }, { "vowel", 0.120f }, { "swell", 4.000f }, { "overlvl", 3.580f }, { "dronelvl", 0.647f }, { "dronenote", 8.000f }, { "droneoct", 1.000f }, { "dronefifth", 1.000f }, { "dronewidth", 0.414f }, { "dronedepth", 0.548f }, { "glasslvl", 0.814f }, { "jacklvl", 0.000f }, { "pluckpos", 0.087f }, { "quill", 0.963f }, { "buff", 0.361f }, { "comblvl", 0.000f }, { "tinehard", 0.700f }, { "tinedecay", 0.303f }, { "pipelvl", 0.000f }, { "pipereg", 1.000f }, { "pipeflue", 0.137f }, { "chiff", 0.920f }, { "pedal", 0.000f }, { "choirs", 0.000f }, { "actlvl", 0.000f }, { "acttype", 3.000f }, { "actvar", 0.323f }, { "bglvl", 0.000f }, { "space", 0.000f }, { "echotype", 2.000f }, { "roomtone", 0.000f }, { "trim", 7.076f }, { "sand", 0.000f }, { "grainms", 13.960f }, { "density", 8.640f }, { "scatter", 0.313f }, { "gpitch", 6.216f }, { "freeze", 0.000f }, { "figures", 0.000f }, { "sing", 0.000f }, { "janissary", 0.000f }, { "janmode", 1.000f }, { "combstyle", 0.000f }, { "janinst", 1.000f }, { "echodiv", 0.000f }, { "echowarp", 0.000f }, { "trumpet", 0.000f }, { "treadle", 0.976f }, { "florid", 0.000f }, { "pendamt", 0.000f }, { "pendrate", 0.700f }, { "pendlen", 1.477f }, { "pendswing", 0.171f }, { "orramt", 0.000f }, { "orryear", 231.808f }, { "idle", 0.000f }, { "echo", 0.000f }, { "echotime", 153.897f }, { "pedalnoise", 0.000f }, { "barrels", 0.000f }, { "seqmode", 1.000f }, { "chance", 0.368f }, { "every", 4.000f }, { "gradus", 8.000f }, { "bdepth", 0.668f }, { "arkon", 0.000f }, { "strict", 1.000f }, { "syllable", 1.000f }, { "arkdepth", 0.063f }, { "temper", 1.000f }, { "homekey", 8.000f }, { "level", 0.800f }, { "third", 0.350f }, { "revmix", 0.790f }, { "revdecay", 3.047f } } },
            { "Automata", "Testudo", { { "pressure", 0.523f }, { "moisture", 0.715f }, { "grit", 0.500f }, { "bowspeed", 0.907f }, { "morph", 2.958f }, { "thickness", 0.757f }, { "stiffness", 0.065f }, { "drift", 0.824f }, { "driftrate", 2.328f }, { "resonance", 0.509f }, { "attack", 1.500f }, { "release", 0.641f }, { "case", 0.176f }, { "bray", 0.350f }, { "chladni", 0.250f }, { "laybell", 0.000f }, { "laymemb", 0.000f }, { "layrod", 0.000f }, { "laytongue", 0.000f }, { "chexp", 1.544f }, { "vowel", -0.632f }, { "swell", 2.000f }, { "overlvl", 2.707f }, { "dronelvl", 0.000f }, { "dronenote", 0.000f }, { "droneoct", 2.000f }, { "dronefifth", 0.000f }, { "dronewidth", 0.650f }, { "dronedepth", 0.541f }, { "glasslvl", 0.654f }, { "jacklvl", 0.000f }, { "pluckpos", 0.171f }, { "quill", 0.052f }, { "buff", 0.193f }, { "comblvl", 0.000f }, { "tinehard", 0.067f }, { "tinedecay", 4.254f }, { "pipelvl", 0.000f }, { "pipereg", 0.000f }, { "pipeflue", 0.813f }, { "chiff", 0.797f }, { "pedal", 0.000f }, { "choirs", 2.000f }, { "actlvl", 0.000f }, { "acttype", 2.000f }, { "actvar", 0.042f }, { "bglvl", 0.000f }, { "space", 1.000f }, { "echotype", 3.000f }, { "roomtone", 0.000f }, { "trim", -5.9f }, { "sand", 0.000f }, { "grainms", 386.352f }, { "density", 49.276f }, { "scatter", 0.064f }, { "gpitch", 3.041f }, { "freeze", 0.000f }, { "figures", 0.000f }, { "sing", 0.000f }, { "janissary", 0.000f }, { "janmode", 1.000f }, { "combstyle", 0.000f }, { "janinst", 2.000f }, { "echodiv", 0.000f }, { "echowarp", 0.000f }, { "trumpet", 0.000f }, { "treadle", 0.751f }, { "florid", 0.000f }, { "pendamt", 0.000f }, { "pendrate", 1.346f }, { "pendlen", 1.503f }, { "pendswing", 0.213f }, { "orramt", 0.000f }, { "orryear", 170.322f }, { "idle", 0.000f }, { "echo", 0.000f }, { "echotime", 57.176f }, { "pedalnoise", 0.000f }, { "barrels", 0.000f }, { "seqmode", 1.000f }, { "chance", 0.875f }, { "every", 4.000f }, { "gradus", 6.000f }, { "bdepth", 0.619f }, { "arkon", 1.000f }, { "strict", 1.000f }, { "syllable", 0.000f }, { "arkdepth", 0.594f }, { "temper", 1.000f }, { "homekey", 0.000f }, { "level", 0.800f }, { "third", 0.106f }, { "revmix", 0.355f }, { "revdecay", 1.555f } } },
            { "Automata", "Galla", { { "pressure", 0.405f }, { "moisture", 0.072f }, { "grit", 0.233f }, { "bowspeed", 0.913f }, { "morph", 2.837f }, { "thickness", 0.194f }, { "stiffness", 0.227f }, { "drift", 0.654f }, { "driftrate", 3.421f }, { "resonance", 0.019f }, { "attack", 3.138f }, { "release", 4.979f }, { "case", 0.327f }, { "bray", 0.094f }, { "chladni", 0.250f }, { "laybell", 0.000f }, { "laymemb", 0.000f }, { "layrod", 0.000f }, { "laytongue", 0.000f }, { "chexp", 2.189f }, { "vowel", -0.302f }, { "swell", 2.000f }, { "overlvl", 3.430f }, { "dronelvl", 0.000f }, { "dronenote", 0.000f }, { "droneoct", 3.000f }, { "dronefifth", 1.000f }, { "dronewidth", 0.043f }, { "dronedepth", 0.042f }, { "glasslvl", 0.857f }, { "jacklvl", 0.000f }, { "pluckpos", 0.143f }, { "quill", 0.202f }, { "buff", 0.075f }, { "comblvl", 0.000f }, { "tinehard", 0.700f }, { "tinedecay", 6.282f }, { "pipelvl", 0.000f }, { "pipereg", 1.000f }, { "pipeflue", 0.709f }, { "chiff", 0.481f }, { "pedal", 0.000f }, { "choirs", 0.000f }, { "actlvl", 0.000f }, { "acttype", 1.000f }, { "actvar", 0.270f }, { "bglvl", 0.000f }, { "space", 1.000f }, { "echotype", 1.000f }, { "roomtone", 0.000f }, { "trim", 2.9f }, { "sand", 0.000f }, { "grainms", 191.571f }, { "density", 2.630f }, { "scatter", 0.459f }, { "gpitch", 5.489f }, { "freeze", 0.000f }, { "figures", 0.000f }, { "sing", 0.000f }, { "janissary", 0.000f }, { "janmode", 1.000f }, { "combstyle", 0.000f }, { "janinst", 2.000f }, { "echodiv", 0.000f }, { "echowarp", 0.000f }, { "trumpet", 0.000f }, { "treadle", 0.778f }, { "florid", 1.000f }, { "pendamt", 0.478f }, { "pendrate", 0.616f }, { "pendlen", 1.284f }, { "pendswing", 0.581f }, { "orramt", 0.000f }, { "orryear", 4.215f }, { "idle", 0.000f }, { "echo", 0.000f }, { "echotime", 228.191f }, { "pedalnoise", 0.000f }, { "barrels", 0.000f }, { "seqmode", 1.000f }, { "chance", 0.417f }, { "every", 2.000f }, { "gradus", 6.000f }, { "bdepth", 0.419f }, { "arkon", 0.000f }, { "strict", 1.000f }, { "syllable", 2.000f }, { "arkdepth", 0.793f }, { "temper", 1.000f }, { "homekey", 0.000f }, { "level", 0.800f }, { "third", 0.350f }, { "revmix", 0.504f }, { "revdecay", 2.652f } } },
            { "Automata", "Purpura", { { "pressure", 0.271f }, { "moisture", 0.104f }, { "grit", 0.500f }, { "bowspeed", 0.937f }, { "morph", 2.683f }, { "thickness", 0.444f }, { "stiffness", 0.182f }, { "drift", 0.699f }, { "driftrate", 0.020f }, { "resonance", 0.850f }, { "attack", 1.339f }, { "release", 6.412f }, { "case", 0.684f }, { "bray", 0.350f }, { "chladni", 0.250f }, { "laybell", 0.000f }, { "laymemb", 0.000f }, { "layrod", 0.000f }, { "laytongue", 0.000f }, { "chexp", 2.170f }, { "vowel", -0.940f }, { "swell", 8.000f }, { "overlvl", 3.365f }, { "dronelvl", 0.000f }, { "dronenote", 0.000f }, { "droneoct", 2.000f }, { "dronefifth", 1.000f }, { "dronewidth", 0.624f }, { "dronedepth", 0.357f }, { "glasslvl", 0.762f }, { "jacklvl", 0.000f }, { "pluckpos", 0.105f }, { "quill", 0.204f }, { "buff", 0.746f }, { "comblvl", 0.000f }, { "tinehard", 0.669f }, { "tinedecay", 5.535f }, { "pipelvl", 0.000f }, { "pipereg", 0.000f }, { "pipeflue", 0.723f }, { "chiff", 0.387f }, { "pedal", 0.000f }, { "choirs", 1.000f }, { "actlvl", 0.000f }, { "acttype", 3.000f }, { "actvar", 0.470f }, { "bglvl", 0.000f }, { "space", 3.000f }, { "echotype", 1.000f }, { "roomtone", 0.000f }, { "trim", -8.7f }, { "sand", 0.000f }, { "grainms", 227.441f }, { "density", 2.839f }, { "scatter", 0.936f }, { "gpitch", 1.354f }, { "freeze", 0.000f }, { "figures", 0.000f }, { "sing", 1.000f }, { "janissary", 0.000f }, { "janmode", 1.000f }, { "combstyle", 0.000f }, { "janinst", 3.000f }, { "echodiv", 0.000f }, { "echowarp", 0.000f }, { "trumpet", 0.000f }, { "treadle", 0.709f }, { "florid", 0.000f }, { "pendamt", 0.000f }, { "pendrate", 0.362f }, { "pendlen", 0.677f }, { "pendswing", 0.969f }, { "orramt", 0.000f }, { "orryear", 2.020f }, { "idle", 0.000f }, { "echo", 0.000f }, { "echotime", 791.649f }, { "pedalnoise", 0.000f }, { "barrels", 0.000f }, { "seqmode", 1.000f }, { "chance", 0.246f }, { "every", 4.000f }, { "gradus", 12.000f }, { "bdepth", 0.953f }, { "arkon", 1.000f }, { "strict", 1.000f }, { "syllable", 0.000f }, { "arkdepth", 0.994f }, { "temper", 1.000f }, { "homekey", 0.000f }, { "level", 0.800f }, { "third", 0.350f }, { "revmix", 0.951f }, { "revdecay", 2.756f } } },
            { "Automata", "Myrrha", { { "pressure", 0.133f }, { "moisture", 0.761f }, { "grit", 0.019f }, { "bowspeed", 0.146f }, { "morph", 2.800f }, { "thickness", 0.623f }, { "stiffness", 0.711f }, { "drift", 0.851f }, { "driftrate", 0.022f }, { "resonance", 0.436f }, { "attack", 1.793f }, { "release", 0.010f }, { "case", 0.585f }, { "bray", 0.004f }, { "chladni", 0.129f }, { "laybell", 0.000f }, { "laymemb", 0.000f }, { "layrod", 0.000f }, { "laytongue", 0.000f }, { "chexp", 1.616f }, { "vowel", -0.439f }, { "swell", 8.000f }, { "overlvl", 0.665f }, { "dronelvl", 0.000f }, { "dronenote", 3.000f }, { "droneoct", 4.000f }, { "dronefifth", 0.000f }, { "dronewidth", 0.814f }, { "dronedepth", 0.710f }, { "glasslvl", 0.973f }, { "jacklvl", 0.000f }, { "pluckpos", 0.128f }, { "quill", 0.043f }, { "buff", 0.647f }, { "comblvl", 0.000f }, { "tinehard", 0.700f }, { "tinedecay", 4.005f }, { "pipelvl", 0.000f }, { "pipereg", 1.000f }, { "pipeflue", 0.050f }, { "chiff", 0.667f }, { "pedal", 0.000f }, { "choirs", 0.000f }, { "actlvl", 0.000f }, { "acttype", 3.000f }, { "actvar", 0.103f }, { "bglvl", 0.000f }, { "space", 3.000f }, { "echotype", 1.000f }, { "roomtone", 0.000f }, { "trim", 7.2f }, { "sand", 0.000f }, { "grainms", 11.290f }, { "density", 5.975f }, { "scatter", 0.811f }, { "gpitch", 5.532f }, { "freeze", 0.000f }, { "figures", 0.000f }, { "sing", 0.000f }, { "janissary", 0.000f }, { "janmode", 1.000f }, { "combstyle", 0.000f }, { "janinst", 2.000f }, { "echodiv", 0.000f }, { "echowarp", 0.000f }, { "trumpet", 0.000f }, { "treadle", 0.399f }, { "florid", 0.000f }, { "pendamt", 0.000f }, { "pendrate", 0.226f }, { "pendlen", 0.505f }, { "pendswing", 0.594f }, { "orramt", 0.000f }, { "orryear", 69.728f }, { "idle", 0.000f }, { "echo", 0.000f }, { "echotime", 1262.217f }, { "pedalnoise", 0.000f }, { "barrels", 1.000f }, { "seqmode", 0.000f }, { "chance", 0.066f }, { "every", 1.000f }, { "gradus", 4.000f }, { "bdepth", 0.746f }, { "arkon", 0.000f }, { "strict", 1.000f }, { "syllable", 1.000f }, { "arkdepth", 0.990f }, { "temper", 1.000f }, { "homekey", 3.000f }, { "level", 0.800f }, { "third", 0.350f }, { "revmix", 0.602f }, { "revdecay", 0.696f } } },
            { "Automata", "Lacca", { { "pressure", 0.152f }, { "moisture", 0.511f }, { "grit", 0.082f }, { "bowspeed", 0.536f }, { "morph", 1.112f }, { "thickness", 0.485f }, { "stiffness", 0.613f }, { "drift", 0.766f }, { "driftrate", 1.807f }, { "resonance", 0.958f }, { "attack", 0.048f }, { "release", 0.328f }, { "case", 0.249f }, { "bray", 0.481f }, { "chladni", 0.544f }, { "laybell", 0.000f }, { "laymemb", 0.000f }, { "layrod", 0.000f }, { "laytongue", 0.000f }, { "chexp", 1.745f }, { "vowel", 0.250f }, { "swell", 11.121f }, { "overlvl", 2.483f }, { "dronelvl", 0.000f }, { "dronenote", 2.000f }, { "droneoct", 3.000f }, { "dronefifth", 1.000f }, { "dronewidth", 0.801f }, { "dronedepth", 0.357f }, { "glasslvl", 0.711f }, { "jacklvl", 0.000f }, { "pluckpos", 0.162f }, { "quill", 0.818f }, { "buff", 0.027f }, { "comblvl", 0.000f }, { "tinehard", 0.009f }, { "tinedecay", 3.704f }, { "pipelvl", 0.000f }, { "pipereg", 1.000f }, { "pipeflue", 0.822f }, { "chiff", 0.990f }, { "pedal", 0.000f }, { "choirs", 1.000f }, { "actlvl", 0.195f }, { "acttype", 1.000f }, { "actvar", 0.482f }, { "bglvl", 0.000f }, { "space", 3.000f }, { "echotype", 3.000f }, { "roomtone", 0.000f }, { "trim", 8.725f }, { "sand", 0.000f }, { "grainms", 194.459f }, { "density", 1.002f }, { "scatter", 0.723f }, { "gpitch", 0.940f }, { "freeze", 0.000f }, { "figures", 1.000f }, { "sing", 0.000f }, { "janissary", 0.000f }, { "janmode", 1.000f }, { "combstyle", 0.000f }, { "janinst", 2.000f }, { "echodiv", 0.000f }, { "echowarp", 0.000f }, { "trumpet", 0.000f }, { "treadle", 0.470f }, { "florid", 0.000f }, { "pendamt", 0.000f }, { "pendrate", 0.208f }, { "pendlen", 0.487f }, { "pendswing", 0.853f }, { "orramt", 0.000f }, { "orryear", 119.695f }, { "idle", 0.000f }, { "echo", 0.000f }, { "echotime", 64.380f }, { "pedalnoise", 0.000f }, { "barrels", 1.000f }, { "seqmode", 0.000f }, { "chance", 0.570f }, { "every", 2.000f }, { "gradus", 8.000f }, { "bdepth", 0.583f }, { "arkon", 0.000f }, { "strict", 1.000f }, { "syllable", 2.000f }, { "arkdepth", 0.498f }, { "temper", 2.000f }, { "homekey", 4.000f }, { "level", 0.800f }, { "third", 0.382f }, { "revmix", 0.032f }, { "revdecay", 2.597f } } },
            { "Automata", "Gummi", { { "pressure", 0.136f }, { "moisture", 0.623f }, { "grit", 0.500f }, { "bowspeed", 0.672f }, { "morph", 1.869f }, { "thickness", 0.761f }, { "stiffness", 0.118f }, { "drift", 0.493f }, { "driftrate", 0.070f }, { "resonance", 0.081f }, { "attack", 1.851f }, { "release", 0.113f }, { "case", 0.704f }, { "bray", 0.350f }, { "chladni", 0.250f }, { "laybell", 0.000f }, { "laymemb", 0.000f }, { "layrod", 0.000f }, { "laytongue", 0.000f }, { "chexp", 1.970f }, { "vowel", 0.526f }, { "swell", 6.000f }, { "overlvl", 3.656f }, { "dronelvl", 0.000f }, { "dronenote", 0.000f }, { "droneoct", 4.000f }, { "dronefifth", 1.000f }, { "dronewidth", 0.972f }, { "dronedepth", 0.937f }, { "glasslvl", 0.621f }, { "jacklvl", 0.000f }, { "pluckpos", 0.376f }, { "quill", 0.647f }, { "buff", 0.501f }, { "comblvl", 0.000f }, { "tinehard", 0.700f }, { "tinedecay", 0.468f }, { "pipelvl", 0.000f }, { "pipereg", 2.000f }, { "pipeflue", 0.961f }, { "chiff", 0.895f }, { "pedal", 0.000f }, { "choirs", 0.000f }, { "actlvl", 0.273f }, { "acttype", 3.000f }, { "actvar", 0.888f }, { "bglvl", 0.000f }, { "space", 1.000f }, { "echotype", 2.000f }, { "roomtone", 0.000f }, { "trim", 11.4f }, { "sand", 0.000f }, { "grainms", 17.217f }, { "density", 40.026f }, { "scatter", 0.096f }, { "gpitch", 3.341f }, { "freeze", 0.000f }, { "figures", 1.000f }, { "sing", 0.000f }, { "janissary", 0.000f }, { "janmode", 1.000f }, { "combstyle", 0.000f }, { "janinst", 4.000f }, { "echodiv", 0.000f }, { "echowarp", 0.000f }, { "trumpet", 0.000f }, { "treadle", 0.371f }, { "florid", 1.000f }, { "pendamt", 0.000f }, { "pendrate", 0.658f }, { "pendlen", 0.733f }, { "pendswing", 0.795f }, { "orramt", 0.000f }, { "orryear", 53.031f }, { "idle", 0.000f }, { "echo", 0.000f }, { "echotime", 504.401f }, { "pedalnoise", 0.000f }, { "barrels", 1.000f }, { "seqmode", 1.000f }, { "chance", 0.855f }, { "every", 2.000f }, { "gradus", 3.000f }, { "bdepth", 0.831f }, { "arkon", 0.000f }, { "strict", 1.000f }, { "syllable", 1.000f }, { "arkdepth", 0.662f }, { "temper", 1.000f }, { "homekey", 0.000f }, { "level", 0.800f }, { "third", 0.322f }, { "revmix", 0.528f }, { "revdecay", 1.000f } } },
            { "Automata", "Cornu", { { "pressure", 0.119f }, { "moisture", 0.698f }, { "grit", 0.500f }, { "bowspeed", 0.093f }, { "morph", 1.626f }, { "thickness", 0.624f }, { "stiffness", 0.441f }, { "drift", 0.896f }, { "driftrate", 0.071f }, { "resonance", 0.094f }, { "attack", 1.266f }, { "release", 0.744f }, { "case", 0.797f }, { "bray", 0.214f }, { "chladni", 0.250f }, { "laybell", 0.000f }, { "laymemb", 0.000f }, { "layrod", 0.000f }, { "laytongue", 0.000f }, { "chexp", 1.670f }, { "vowel", -0.449f }, { "swell", 8.000f }, { "overlvl", 0.583f }, { "dronelvl", 0.000f }, { "dronenote", 0.000f }, { "droneoct", 3.000f }, { "dronefifth", 0.000f }, { "dronewidth", 0.131f }, { "dronedepth", 0.057f }, { "glasslvl", 0.913f }, { "jacklvl", 0.000f }, { "pluckpos", 0.314f }, { "quill", 0.750f }, { "buff", 0.075f }, { "comblvl", 0.000f }, { "tinehard", 0.681f }, { "tinedecay", 0.619f }, { "pipelvl", 0.000f }, { "pipereg", 2.000f }, { "pipeflue", 0.355f }, { "chiff", 0.870f }, { "pedal", 0.000f }, { "choirs", 1.000f }, { "actlvl", 0.072f }, { "acttype", 4.000f }, { "actvar", 0.559f }, { "bglvl", 0.000f }, { "space", 3.000f }, { "echotype", 2.000f }, { "roomtone", 0.000f }, { "trim", -2.7f }, { "sand", 0.000f }, { "grainms", 277.791f }, { "density", 2.417f }, { "scatter", 0.952f }, { "gpitch", 11.744f }, { "freeze", 0.000f }, { "figures", 0.000f }, { "sing", 0.000f }, { "janissary", 0.000f }, { "janmode", 1.000f }, { "combstyle", 0.000f }, { "janinst", 3.000f }, { "echodiv", 0.000f }, { "echowarp", 0.000f }, { "trumpet", 0.000f }, { "treadle", 0.936f }, { "florid", 1.000f }, { "pendamt", 0.000f }, { "pendrate", 0.100f }, { "pendlen", 1.676f }, { "pendswing", 0.535f }, { "orramt", 0.000f }, { "orryear", 10.894f }, { "idle", 0.000f }, { "echo", 0.000f }, { "echotime", 813.915f }, { "pedalnoise", 0.000f }, { "barrels", 1.000f }, { "seqmode", 1.000f }, { "chance", 0.256f }, { "every", 1.000f }, { "gradus", 5.000f }, { "bdepth", 0.489f }, { "arkon", 0.000f }, { "strict", 1.000f }, { "syllable", 1.000f }, { "arkdepth", 0.407f }, { "temper", 1.000f }, { "homekey", 0.000f }, { "level", 0.800f }, { "third", 0.043f }, { "revmix", 0.510f }, { "revdecay", 1.286f } } },
            { "Automata", "Crocus", { { "pressure", 0.325f }, { "moisture", 0.287f }, { "grit", 0.693f }, { "bowspeed", 0.197f }, { "morph", 2.408f }, { "thickness", 0.325f }, { "stiffness", 0.346f }, { "drift", 0.620f }, { "driftrate", 1.241f }, { "resonance", 0.774f }, { "attack", 0.002f }, { "release", 0.096f }, { "case", 0.410f }, { "bray", 0.278f }, { "chladni", 0.090f }, { "laybell", 0.000f }, { "laymemb", 0.000f }, { "layrod", 0.000f }, { "laytongue", 0.000f }, { "chexp", 2.290f }, { "vowel", 0.322f }, { "swell", 10.430f }, { "overlvl", 3.684f }, { "dronelvl", 0.000f }, { "dronenote", 2.000f }, { "droneoct", 3.000f }, { "dronefifth", 0.000f }, { "dronewidth", 0.229f }, { "dronedepth", 0.154f }, { "glasslvl", 0.870f }, { "jacklvl", 0.000f }, { "pluckpos", 0.175f }, { "quill", 0.806f }, { "buff", 0.696f }, { "comblvl", 0.000f }, { "tinehard", 0.787f }, { "tinedecay", 2.446f }, { "pipelvl", 0.000f }, { "pipereg", 2.000f }, { "pipeflue", 0.014f }, { "chiff", 0.062f }, { "pedal", 0.000f }, { "choirs", 1.000f }, { "actlvl", 0.000f }, { "acttype", 1.000f }, { "actvar", 0.615f }, { "bglvl", 0.000f }, { "space", 3.000f }, { "echotype", 1.000f }, { "roomtone", 0.000f }, { "trim", -4.0f }, { "sand", 0.000f }, { "grainms", 72.531f }, { "density", 40.067f }, { "scatter", 0.248f }, { "gpitch", 6.912f }, { "freeze", 0.000f }, { "figures", 0.000f }, { "sing", 1.000f }, { "janissary", 0.000f }, { "janmode", 1.000f }, { "combstyle", 0.000f }, { "janinst", 1.000f }, { "echodiv", 0.000f }, { "echowarp", 0.000f }, { "trumpet", 0.000f }, { "treadle", 0.395f }, { "florid", 1.000f }, { "pendamt", 0.000f }, { "pendrate", 0.758f }, { "pendlen", 0.704f }, { "pendswing", 0.585f }, { "orramt", 0.000f }, { "orryear", 44.658f }, { "idle", 0.000f }, { "echo", 0.000f }, { "echotime", 1003.458f }, { "pedalnoise", 0.000f }, { "barrels", 0.000f }, { "seqmode", 0.000f }, { "chance", 0.440f }, { "every", 2.000f }, { "gradus", 6.000f }, { "bdepth", 0.560f }, { "arkon", 1.000f }, { "strict", 1.000f }, { "syllable", 2.000f }, { "arkdepth", 0.895f }, { "temper", 1.000f }, { "homekey", 0.000f }, { "level", 0.800f }, { "third", 0.427f }, { "revmix", 0.426f }, { "revdecay", 1.099f } } },
            { "Automata", "Alea", { { "pressure", 0.365f }, { "moisture", 0.835f }, { "grit", 0.301f }, { "bowspeed", 0.066f }, { "morph", 0.429f }, { "thickness", 0.030f }, { "stiffness", 0.487f }, { "drift", 0.568f }, { "driftrate", 0.558f }, { "resonance", 0.220f }, { "attack", 2.454f }, { "release", 5.590f }, { "case", 0.333f }, { "bray", 0.554f }, { "chladni", 0.449f }, { "laybell", 0.000f }, { "laymemb", 0.000f }, { "layrod", 0.000f }, { "laytongue", 0.000f }, { "chexp", 2.032f }, { "vowel", 0.092f }, { "swell", 3.897f }, { "overlvl", 3.577f }, { "dronelvl", 0.000f }, { "dronenote", 4.000f }, { "droneoct", 3.000f }, { "dronefifth", 1.000f }, { "dronewidth", 0.679f }, { "dronedepth", 0.925f }, { "glasslvl", 0.659f }, { "jacklvl", 0.000f }, { "pluckpos", 0.085f }, { "quill", 0.327f }, { "buff", 0.650f }, { "comblvl", 0.000f }, { "tinehard", 0.250f }, { "tinedecay", 1.459f }, { "pipelvl", 0.000f }, { "pipereg", 2.000f }, { "pipeflue", 0.662f }, { "chiff", 0.358f }, { "pedal", 0.000f }, { "choirs", 2.000f }, { "actlvl", 0.101f }, { "acttype", 1.000f }, { "actvar", 0.502f }, { "bglvl", 0.000f }, { "space", 3.000f }, { "echotype", 1.000f }, { "roomtone", 0.000f }, { "trim", 3.4f }, { "sand", 0.000f }, { "grainms", 204.211f }, { "density", 1.474f }, { "scatter", 0.545f }, { "gpitch", 5.108f }, { "freeze", 0.000f }, { "figures", 0.000f }, { "sing", 0.000f }, { "janissary", 0.000f }, { "janmode", 1.000f }, { "combstyle", 0.000f }, { "janinst", 1.000f }, { "echodiv", 0.000f }, { "echowarp", 0.000f }, { "trumpet", 0.000f }, { "treadle", 0.323f }, { "florid", 0.000f }, { "pendamt", 0.000f }, { "pendrate", 1.213f }, { "pendlen", 0.940f }, { "pendswing", 0.582f }, { "orramt", 0.457f }, { "orryear", 4.761f }, { "idle", 0.000f }, { "echo", 0.000f }, { "echotime", 948.459f }, { "pedalnoise", 0.000f }, { "barrels", 0.000f }, { "seqmode", 0.000f }, { "chance", 0.003f }, { "every", 5.000f }, { "gradus", 6.000f }, { "bdepth", 0.071f }, { "arkon", 0.000f }, { "strict", 1.000f }, { "syllable", 2.000f }, { "arkdepth", 0.376f }, { "temper", 1.000f }, { "homekey", 0.000f }, { "level", 0.800f }, { "third", 0.818f }, { "revmix", 0.003f }, { "revdecay", 6.696f } } },
            { "Automata", "Concha", { { "pressure", 0.486f }, { "moisture", 0.274f }, { "grit", 0.079f }, { "bowspeed", 0.398f }, { "morph", 0.730f }, { "thickness", 0.367f }, { "stiffness", 0.048f }, { "drift", 0.056f }, { "driftrate", 0.666f }, { "resonance", 0.257f }, { "attack", 3.118f }, { "release", 1.730f }, { "case", 0.240f }, { "bray", 0.819f }, { "chladni", 0.225f }, { "laybell", 0.000f }, { "laymemb", 0.000f }, { "layrod", 0.000f }, { "laytongue", 0.000f }, { "chexp", 1.482f }, { "vowel", -0.394f }, { "swell", 5.141f }, { "overlvl", 3.925f }, { "dronelvl", 0.000f }, { "dronenote", 10.000f }, { "droneoct", 1.000f }, { "dronefifth", 1.000f }, { "dronewidth", 0.243f }, { "dronedepth", 0.961f }, { "glasslvl", 0.990f }, { "jacklvl", 0.000f }, { "pluckpos", 0.083f }, { "quill", 0.195f }, { "buff", 0.391f }, { "comblvl", 0.000f }, { "tinehard", 0.837f }, { "tinedecay", 3.062f }, { "pipelvl", 0.000f }, { "pipereg", 0.000f }, { "pipeflue", 0.773f }, { "chiff", 0.627f }, { "pedal", 0.000f }, { "choirs", 2.000f }, { "actlvl", 0.000f }, { "acttype", 0.000f }, { "actvar", 0.370f }, { "bglvl", 0.000f }, { "space", 4.000f }, { "echotype", 2.000f }, { "roomtone", 0.000f }, { "trim", -1.5f }, { "sand", 0.000f }, { "grainms", 91.867f }, { "density", 66.077f }, { "scatter", 0.714f }, { "gpitch", 7.667f }, { "freeze", 0.000f }, { "figures", 1.000f }, { "sing", 0.000f }, { "janissary", 0.000f }, { "janmode", 1.000f }, { "combstyle", 0.000f }, { "janinst", 4.000f }, { "echodiv", 0.000f }, { "echowarp", 0.000f }, { "trumpet", 0.000f }, { "treadle", 0.662f }, { "florid", 0.000f }, { "pendamt", 0.000f }, { "pendrate", 3.143f }, { "pendlen", 1.342f }, { "pendswing", 0.524f }, { "orramt", 0.000f }, { "orryear", 195.925f }, { "idle", 0.000f }, { "echo", 0.000f }, { "echotime", 82.584f }, { "pedalnoise", 0.000f }, { "barrels", 1.000f }, { "seqmode", 1.000f }, { "chance", 0.138f }, { "every", 1.000f }, { "gradus", 10.000f }, { "bdepth", 0.811f }, { "arkon", 0.000f }, { "strict", 1.000f }, { "syllable", 2.000f }, { "arkdepth", 0.386f }, { "temper", 1.000f }, { "homekey", 0.000f }, { "level", 0.800f }, { "third", 0.838f }, { "revmix", 0.214f }, { "revdecay", 0.647f } } },
            { "Automata", "Camphora", { { "pressure", 0.144f }, { "moisture", 0.821f }, { "grit", 0.095f }, { "bowspeed", 0.333f }, { "morph", 1.774f }, { "thickness", 0.352f }, { "stiffness", 0.708f }, { "drift", 0.590f }, { "driftrate", 3.252f }, { "resonance", 0.850f }, { "attack", 0.027f }, { "release", 1.387f }, { "case", 0.099f }, { "bray", 0.350f }, { "chladni", 0.150f }, { "laybell", 0.000f }, { "laymemb", 0.000f }, { "layrod", 0.000f }, { "laytongue", 0.000f }, { "chexp", 1.564f }, { "vowel", -0.583f }, { "swell", 4.000f }, { "overlvl", 3.482f }, { "dronelvl", 0.000f }, { "dronenote", 3.000f }, { "droneoct", 3.000f }, { "dronefifth", 0.000f }, { "dronewidth", 0.254f }, { "dronedepth", 0.998f }, { "glasslvl", 0.788f }, { "jacklvl", 0.000f }, { "pluckpos", 0.243f }, { "quill", 0.408f }, { "buff", 0.801f }, { "comblvl", 0.000f }, { "tinehard", 0.700f }, { "tinedecay", 5.054f }, { "pipelvl", 0.000f }, { "pipereg", 2.000f }, { "pipeflue", 0.024f }, { "chiff", 0.418f }, { "pedal", 0.000f }, { "choirs", 2.000f }, { "actlvl", 0.000f }, { "acttype", 0.000f }, { "actvar", 0.608f }, { "bglvl", 0.000f }, { "space", 2.000f }, { "echotype", 1.000f }, { "roomtone", 0.000f }, { "trim", 14.265f }, { "sand", 0.000f }, { "grainms", 285.464f }, { "density", 52.576f }, { "scatter", 0.923f }, { "gpitch", 5.449f }, { "freeze", 0.000f }, { "figures", 1.000f }, { "sing", 0.000f }, { "janissary", 0.000f }, { "janmode", 1.000f }, { "combstyle", 0.000f }, { "janinst", 3.000f }, { "echodiv", 0.000f }, { "echowarp", 0.000f }, { "trumpet", 0.000f }, { "treadle", 0.415f }, { "florid", 1.000f }, { "pendamt", 0.000f }, { "pendrate", 1.492f }, { "pendlen", 0.777f }, { "pendswing", 0.920f }, { "orramt", 0.000f }, { "orryear", 170.753f }, { "idle", 0.000f }, { "echo", 0.000f }, { "echotime", 57.981f }, { "pedalnoise", 0.000f }, { "barrels", 1.000f }, { "seqmode", 0.000f }, { "chance", 0.339f }, { "every", 1.000f }, { "gradus", 4.000f }, { "bdepth", 0.507f }, { "arkon", 0.000f }, { "strict", 1.000f }, { "syllable", 2.000f }, { "arkdepth", 0.899f }, { "temper", 2.000f }, { "homekey", 3.000f }, { "level", 0.800f }, { "third", 0.350f }, { "revmix", 0.344f }, { "revdecay", 3.900f } } },
            { "Automata", "Sphaera", { { "pressure", 0.108f }, { "moisture", 0.127f }, { "grit", 0.500f }, { "bowspeed", 0.199f }, { "morph", 1.690f }, { "thickness", 0.588f }, { "stiffness", 0.941f }, { "drift", 0.711f }, { "driftrate", 0.053f }, { "resonance", 0.257f }, { "attack", 3.397f }, { "release", 0.053f }, { "case", 0.869f }, { "bray", 0.350f }, { "chladni", 0.250f }, { "laybell", 0.000f }, { "laymemb", 0.000f }, { "layrod", 0.000f }, { "laytongue", 0.000f }, { "chexp", 1.685f }, { "vowel", -0.816f }, { "swell", 4.000f }, { "overlvl", 2.533f }, { "dronelvl", 0.000f }, { "dronenote", 6.000f }, { "droneoct", 2.000f }, { "dronefifth", 1.000f }, { "dronewidth", 0.058f }, { "dronedepth", 0.751f }, { "glasslvl", 0.810f }, { "jacklvl", 0.000f }, { "pluckpos", 0.181f }, { "quill", 0.698f }, { "buff", 0.990f }, { "comblvl", 0.000f }, { "tinehard", 0.058f }, { "tinedecay", 1.415f }, { "pipelvl", 0.797f }, { "pipereg", 1.000f }, { "pipeflue", 0.199f }, { "chiff", 0.304f }, { "pedal", 0.000f }, { "choirs", 1.000f }, { "actlvl", 0.000f }, { "acttype", 1.000f }, { "actvar", 0.868f }, { "bglvl", 0.000f }, { "space", 2.000f }, { "echotype", 1.000f }, { "roomtone", 0.000f }, { "trim", -1.3f }, { "sand", 0.000f }, { "grainms", 13.235f }, { "density", 2.827f }, { "scatter", 0.359f }, { "gpitch", 9.203f }, { "freeze", 0.000f }, { "figures", 0.000f }, { "sing", 0.000f }, { "janissary", 0.533f }, { "janmode", 1.000f }, { "combstyle", 0.000f }, { "janinst", 3.000f }, { "echodiv", 0.000f }, { "echowarp", 0.000f }, { "trumpet", 0.000f }, { "treadle", 0.716f }, { "florid", 0.000f }, { "pendamt", 0.000f }, { "pendrate", 0.170f }, { "pendlen", 1.917f }, { "pendswing", 0.448f }, { "orramt", 0.000f }, { "orryear", 17.144f }, { "idle", 0.000f }, { "echo", 0.000f }, { "echotime", 972.296f }, { "pedalnoise", 0.000f }, { "barrels", 1.000f }, { "seqmode", 0.000f }, { "chance", 0.688f }, { "every", 4.000f }, { "gradus", 6.000f }, { "bdepth", 0.568f }, { "arkon", 0.000f }, { "strict", 1.000f }, { "syllable", 1.000f }, { "arkdepth", 0.066f }, { "temper", 0.000f }, { "homekey", 6.000f }, { "level", 0.800f }, { "third", 0.165f }, { "revmix", 0.041f }, { "revdecay", 6.139f } } },
            { "Automata", "Rota", { { "pressure", 0.935f }, { "moisture", 0.765f }, { "grit", 0.429f }, { "bowspeed", 0.656f }, { "morph", 1.711f }, { "thickness", 0.637f }, { "stiffness", 0.573f }, { "drift", 0.850f }, { "driftrate", 0.036f }, { "resonance", 0.482f }, { "attack", 1.439f }, { "release", 0.088f }, { "case", 0.649f }, { "bray", 0.154f }, { "chladni", 0.250f }, { "laybell", 0.000f }, { "laymemb", 0.000f }, { "layrod", 0.000f }, { "laytongue", 0.000f }, { "chexp", 1.940f }, { "vowel", -0.666f }, { "swell", 2.000f }, { "overlvl", 1.836f }, { "dronelvl", 0.000f }, { "dronenote", 0.000f }, { "droneoct", 3.000f }, { "dronefifth", 0.000f }, { "dronewidth", 0.652f }, { "dronedepth", 0.407f }, { "glasslvl", 0.934f }, { "jacklvl", 0.000f }, { "pluckpos", 0.284f }, { "quill", 0.598f }, { "buff", 0.312f }, { "comblvl", 0.000f }, { "tinehard", 0.409f }, { "tinedecay", 0.334f }, { "pipelvl", 0.000f }, { "pipereg", 0.000f }, { "pipeflue", 0.285f }, { "chiff", 0.155f }, { "pedal", 0.000f }, { "choirs", 2.000f }, { "actlvl", 0.000f }, { "acttype", 0.000f }, { "actvar", 0.656f }, { "bglvl", 0.000f }, { "space", 4.000f }, { "echotype", 2.000f }, { "roomtone", 0.000f }, { "trim", -10.2f }, { "sand", 0.000f }, { "grainms", 11.148f }, { "density", 1.022f }, { "scatter", 0.433f }, { "gpitch", 11.077f }, { "freeze", 0.000f }, { "figures", 0.000f }, { "sing", 0.000f }, { "janissary", 0.000f }, { "janmode", 1.000f }, { "combstyle", 0.000f }, { "janinst", 1.000f }, { "echodiv", 0.000f }, { "echowarp", 0.000f }, { "trumpet", 0.000f }, { "treadle", 0.645f }, { "florid", 1.000f }, { "pendamt", 0.317f }, { "pendrate", 1.165f }, { "pendlen", 1.067f }, { "pendswing", 0.338f }, { "orramt", 0.000f }, { "orryear", 14.662f }, { "idle", 0.000f }, { "echo", 0.000f }, { "echotime", 1393.381f }, { "pedalnoise", 0.000f }, { "barrels", 0.000f }, { "seqmode", 0.000f }, { "chance", 0.963f }, { "every", 2.000f }, { "gradus", 6.000f }, { "bdepth", 0.525f }, { "arkon", 0.000f }, { "strict", 1.000f }, { "syllable", 1.000f }, { "arkdepth", 0.024f }, { "temper", 1.000f }, { "homekey", 0.000f }, { "level", 0.800f }, { "third", 0.094f }, { "revmix", 0.039f }, { "revdecay", 1.129f } } },
            { "Automata", "Ebur", { { "barrels", 1.0f }, { "arkon", 1.0f }, { "every", 4.0f }, { "bdepth", 0.5f }, { "arkdepth", 0.5f }, { "morph", 0.4f }, { "resonance", 0.75f }, { "trim", -2.1f } } },
            { "Automata", "Succinum", { { "comblvl", 0.8f }, { "glasslvl", 0.4f }, { "barrels", 1.0f }, { "chance", 0.5f }, { "every", 1.0f }, { "bdepth", 0.6f }, { "trim", 1.1f } } },
            { "Automata", "Cylindrus", { { "pressure", 0.110f }, { "moisture", 0.737f }, { "grit", 0.459f }, { "bowspeed", 0.751f }, { "morph", 2.736f }, { "thickness", 0.390f }, { "stiffness", 0.103f }, { "drift", 0.004f }, { "driftrate", 1.042f }, { "resonance", 0.560f }, { "attack", 0.056f }, { "release", 0.056f }, { "case", 0.513f }, { "bray", 0.350f }, { "chladni", 0.250f }, { "laybell", 0.000f }, { "laymemb", 0.000f }, { "layrod", 0.000f }, { "laytongue", 0.000f }, { "chexp", 2.220f }, { "vowel", 0.445f }, { "swell", 3.000f }, { "overlvl", 3.057f }, { "dronelvl", 0.000f }, { "dronenote", 0.000f }, { "droneoct", 4.000f }, { "dronefifth", 0.000f }, { "dronewidth", 0.014f }, { "dronedepth", 0.009f }, { "glasslvl", 0.887f }, { "jacklvl", 0.000f }, { "pluckpos", 0.482f }, { "quill", 0.514f }, { "buff", 0.836f }, { "comblvl", 0.000f }, { "tinehard", 0.606f }, { "tinedecay", 2.288f }, { "pipelvl", 0.000f }, { "pipereg", 1.000f }, { "pipeflue", 0.760f }, { "chiff", 0.442f }, { "pedal", 0.000f }, { "choirs", 0.000f }, { "actlvl", 0.000f }, { "acttype", 1.000f }, { "actvar", 0.381f }, { "bglvl", 0.000f }, { "space", 1.000f }, { "echotype", 1.000f }, { "roomtone", 0.000f }, { "trim", 14.1f }, { "sand", 0.000f }, { "grainms", 49.242f }, { "density", 21.930f }, { "scatter", 0.241f }, { "gpitch", 5.638f }, { "freeze", 0.000f }, { "figures", 0.000f }, { "sing", 0.000f }, { "janissary", 0.000f }, { "janmode", 1.000f }, { "combstyle", 0.000f }, { "janinst", 4.000f }, { "echodiv", 0.000f }, { "echowarp", 0.000f }, { "trumpet", 0.000f }, { "treadle", 0.021f }, { "florid", 1.000f }, { "pendamt", 0.560f }, { "pendrate", 1.150f }, { "pendlen", 1.175f }, { "pendswing", 0.672f }, { "orramt", 0.000f }, { "orryear", 114.182f }, { "idle", 0.000f }, { "echo", 0.000f }, { "echotime", 202.306f }, { "pedalnoise", 0.000f }, { "barrels", 0.000f }, { "seqmode", 0.000f }, { "chance", 0.018f }, { "every", 2.000f }, { "gradus", 8.000f }, { "bdepth", 0.339f }, { "arkon", 0.000f }, { "strict", 1.000f }, { "syllable", 1.000f }, { "arkdepth", 0.515f }, { "temper", 1.000f }, { "homekey", 0.000f }, { "level", 0.800f }, { "third", 0.350f }, { "revmix", 0.752f }, { "revdecay", 8.037f } } },
            { "Automata", "Pix", { { "pressure", 0.543f }, { "moisture", 0.075f }, { "grit", 0.058f }, { "bowspeed", 0.673f }, { "morph", 1.240f }, { "thickness", 0.716f }, { "stiffness", 0.523f }, { "drift", 0.515f }, { "driftrate", 2.364f }, { "resonance", 0.056f }, { "release", 1.074f }, { "case", 0.289f }, { "bray", 0.079f }, { "chladni", 0.501f }, { "chexp", 1.609f }, { "vowel", -0.309f }, { "swell", 5.394f }, { "glasslvl", 0.624f }, { "pluckpos", 0.459f }, { "quill", 0.031f }, { "buff", 0.851f }, { "tinehard", 0.600f }, { "tinedecay", 0.638f }, { "pipereg", 1.748f }, { "pipeflue", 0.569f }, { "chiff", 0.905f }, { "pedal", 0.068f }, { "choirs", 1.171f }, { "acttype", 2.000f }, { "actvar", 0.234f }, { "bglvl", 0.571f }, { "space", 2.000f }, { "echotype", 2.000f }, { "roomtone", 0.036f }, { "trim", 1.9f }, { "sand", 0.434f }, { "density", 1.385f }, { "scatter", 0.025f }, { "gpitch", 1.530f }, { "janissary", 0.828f }, { "pendrate", 1.274f }, { "pendlen", 1.917f }, { "pendswing", 0.678f }, { "echo", 0.418f }, { "pedalnoise", 0.859f }, { "chance", 0.961f }, { "every", 4.000f }, { "gradus", 9.000f }, { "bdepth", 0.838f }, { "syllable", 2.000f }, { "arkdepth", 0.121f }, { "homekey", 1.000f }, { "third", 0.879f }, { "revmix", 0.953f }, { "revdecay", 8.138f } } },
            { "Automata", "Indicum", { { "pressure", 0.401f }, { "moisture", 0.312f }, { "grit", 0.500f }, { "bowspeed", 0.731f }, { "morph", 2.987f }, { "thickness", 0.090f }, { "stiffness", 0.608f }, { "drift", 0.405f }, { "driftrate", 3.494f }, { "resonance", 0.850f }, { "attack", 0.067f }, { "release", 3.640f }, { "case", 0.143f }, { "bray", 0.350f }, { "chladni", 0.250f }, { "laybell", 0.000f }, { "laymemb", 0.000f }, { "layrod", 0.000f }, { "laytongue", 0.000f }, { "chexp", 1.728f }, { "vowel", -0.446f }, { "swell", 2.000f }, { "overlvl", 1.767f }, { "dronelvl", 0.000f }, { "dronenote", 0.000f }, { "droneoct", 2.000f }, { "dronefifth", 0.000f }, { "dronewidth", 0.287f }, { "dronedepth", 0.512f }, { "glasslvl", 0.977f }, { "jacklvl", 0.000f }, { "pluckpos", 0.059f }, { "quill", 0.118f }, { "buff", 0.383f }, { "comblvl", 0.000f }, { "tinehard", 0.487f }, { "tinedecay", 1.342f }, { "pipelvl", 0.000f }, { "pipereg", 1.000f }, { "pipeflue", 0.638f }, { "chiff", 0.804f }, { "pedal", 0.000f }, { "choirs", 2.000f }, { "actlvl", 0.198f }, { "acttype", 2.000f }, { "actvar", 0.992f }, { "bglvl", 0.000f }, { "space", 2.000f }, { "echotype", 1.000f }, { "roomtone", 0.000f }, { "trim", -5.3f }, { "sand", 0.000f }, { "grainms", 39.262f }, { "density", 1.173f }, { "scatter", 0.350f }, { "gpitch", 8.357f }, { "freeze", 0.000f }, { "figures", 0.000f }, { "sing", 1.000f }, { "janissary", 0.000f }, { "janmode", 1.000f }, { "combstyle", 0.000f }, { "janinst", 2.000f }, { "echodiv", 0.000f }, { "echowarp", 0.000f }, { "trumpet", 0.000f }, { "treadle", 0.151f }, { "florid", 1.000f }, { "pendamt", 0.000f }, { "pendrate", 1.713f }, { "pendlen", 1.855f }, { "pendswing", 0.872f }, { "orramt", 0.000f }, { "orryear", 57.503f }, { "idle", 0.000f }, { "echo", 0.000f }, { "echotime", 420.159f }, { "pedalnoise", 0.000f }, { "barrels", 0.000f }, { "seqmode", 0.000f }, { "chance", 0.344f }, { "every", 5.000f }, { "gradus", 9.000f }, { "bdepth", 0.584f }, { "arkon", 1.000f }, { "strict", 1.000f }, { "syllable", 1.000f }, { "arkdepth", 0.570f }, { "temper", 1.000f }, { "homekey", 0.000f }, { "level", 0.800f }, { "third", 0.350f }, { "revmix", 0.862f }, { "revdecay", 0.792f } } },
            { "Automata", "Sepia", { { "pressure", 0.643f }, { "moisture", 0.109f }, { "grit", 0.831f }, { "bowspeed", 0.415f }, { "morph", 2.771f }, { "thickness", 0.776f }, { "stiffness", 0.167f }, { "drift", 0.133f }, { "driftrate", 0.056f }, { "resonance", 0.811f }, { "attack", 0.150f }, { "release", 0.248f }, { "case", 0.246f }, { "bray", 0.030f }, { "chladni", 0.583f }, { "laybell", 0.000f }, { "laymemb", 0.000f }, { "layrod", 0.000f }, { "laytongue", 0.000f }, { "chexp", 2.035f }, { "vowel", 0.463f }, { "swell", 9.539f }, { "overlvl", 2.272f }, { "dronelvl", 0.000f }, { "dronenote", 2.000f }, { "droneoct", 3.000f }, { "dronefifth", 0.000f }, { "dronewidth", 0.054f }, { "dronedepth", 0.491f }, { "glasslvl", 0.667f }, { "jacklvl", 0.000f }, { "pluckpos", 0.293f }, { "quill", 0.372f }, { "buff", 0.016f }, { "comblvl", 0.000f }, { "tinehard", 0.618f }, { "tinedecay", 5.796f }, { "pipelvl", 0.000f }, { "pipereg", 1.000f }, { "pipeflue", 0.684f }, { "chiff", 0.606f }, { "pedal", 0.000f }, { "choirs", 0.000f }, { "actlvl", 0.121f }, { "acttype", 1.000f }, { "actvar", 0.121f }, { "bglvl", 0.000f }, { "space", 4.000f }, { "echotype", 0.000f }, { "roomtone", 0.000f }, { "trim", 7.4f }, { "sand", 0.000f }, { "grainms", 18.518f }, { "density", 41.588f }, { "scatter", 0.453f }, { "gpitch", 5.753f }, { "freeze", 0.000f }, { "figures", 1.000f }, { "sing", 0.000f }, { "janissary", 0.000f }, { "janmode", 1.000f }, { "combstyle", 0.000f }, { "janinst", 0.000f }, { "echodiv", 0.000f }, { "echowarp", 0.000f }, { "trumpet", 0.000f }, { "treadle", 0.089f }, { "florid", 0.000f }, { "pendamt", 0.000f }, { "pendrate", 0.117f }, { "pendlen", 0.499f }, { "pendswing", 0.354f }, { "orramt", 0.000f }, { "orryear", 58.947f }, { "idle", 0.000f }, { "echo", 0.000f }, { "echotime", 42.409f }, { "pedalnoise", 0.000f }, { "barrels", 1.000f }, { "seqmode", 1.000f }, { "chance", 0.806f }, { "every", 2.000f }, { "gradus", 6.000f }, { "bdepth", 0.836f }, { "arkon", 0.000f }, { "strict", 1.000f }, { "syllable", 1.000f }, { "arkdepth", 0.176f }, { "temper", 1.000f }, { "homekey", 0.000f }, { "level", 0.800f }, { "third", 0.276f }, { "revmix", 0.867f }, { "revdecay", 10.022f } } },
            { "Automata", "Cera", { { "arkon", 1.0f }, { "morph", 3.0f }, { "arkdepth", 0.8f }, { "syllable", 1.0f }, { "drift", 0.2f }, { "pressure", 0.6f }, { "trim", -9.1f } } },
            { "Automata", "Sal", { { "pressure", 0.163f }, { "moisture", 0.093f }, { "grit", 0.301f }, { "bowspeed", 0.383f }, { "morph", 2.559f }, { "thickness", 0.888f }, { "stiffness", 0.560f }, { "drift", 0.759f }, { "driftrate", 0.217f }, { "resonance", 0.365f }, { "release", 0.010f }, { "case", 0.455f }, { "bray", 0.315f }, { "chladni", 0.458f }, { "chexp", 2.200f }, { "vowel", 0.833f }, { "swell", 3.471f }, { "glasslvl", 0.841f }, { "pluckpos", 0.068f }, { "quill", 0.812f }, { "buff", 0.442f }, { "tinehard", 0.896f }, { "tinedecay", 7.925f }, { "pipelvl", 0.514f }, { "pipereg", 0.339f }, { "pipeflue", 0.962f }, { "chiff", 0.507f }, { "pedal", 0.259f }, { "choirs", 0.113f }, { "acttype", 1.000f }, { "actvar", 0.836f }, { "space", 2.000f }, { "echotype", 2.000f }, { "trim", 6.2f }, { "sand", 0.118f }, { "density", 1.000f }, { "scatter", 0.814f }, { "gpitch", 8.372f }, { "janissary", 0.726f }, { "pendamt", 0.580f }, { "pendrate", 1.191f }, { "pendlen", 0.703f }, { "pendswing", 0.316f }, { "orramt", 0.438f }, { "echo", 0.113f }, { "pedalnoise", 0.423f }, { "chance", 0.449f }, { "every", 5.000f }, { "bdepth", 0.359f }, { "syllable", 0.000f }, { "arkdepth", 0.055f }, { "homekey", 11.000f }, { "third", 0.924f }, { "revmix", 0.679f }, { "revdecay", 0.596f } } },
            { "Automata", "Orbis", { { "pressure", 0.024f }, { "moisture", 0.513f }, { "grit", 0.175f }, { "bowspeed", 0.573f }, { "morph", 2.601f }, { "thickness", 0.976f }, { "stiffness", 0.176f }, { "drift", 0.622f }, { "driftrate", 0.568f }, { "resonance", 0.048f }, { "attack", 2.477f }, { "release", 0.013f }, { "case", 0.621f }, { "bray", 0.282f }, { "chladni", 0.250f }, { "laybell", 0.000f }, { "laymemb", 0.000f }, { "layrod", 0.000f }, { "laytongue", 0.000f }, { "chexp", 2.331f }, { "vowel", 0.139f }, { "swell", 6.000f }, { "overlvl", 0.854f }, { "dronelvl", 0.000f }, { "dronenote", 8.000f }, { "droneoct", 1.000f }, { "dronefifth", 1.000f }, { "dronewidth", 0.533f }, { "dronedepth", 0.708f }, { "glasslvl", 0.964f }, { "jacklvl", 0.000f }, { "pluckpos", 0.442f }, { "quill", 0.471f }, { "buff", 0.848f }, { "comblvl", 0.000f }, { "tinehard", 0.016f }, { "tinedecay", 0.723f }, { "pipelvl", 0.450f }, { "pipereg", 0.000f }, { "pipeflue", 0.184f }, { "chiff", 0.556f }, { "pedal", 0.000f }, { "choirs", 0.000f }, { "actlvl", 0.000f }, { "acttype", 0.000f }, { "actvar", 0.879f }, { "bglvl", 0.000f }, { "space", 5.000f }, { "echotype", 1.000f }, { "roomtone", 0.000f }, { "trim", 9.1f }, { "sand", 0.000f }, { "grainms", 92.612f }, { "density", 26.262f }, { "scatter", 0.970f }, { "gpitch", 10.074f }, { "freeze", 0.000f }, { "figures", 0.000f }, { "sing", 0.000f }, { "janissary", 0.610f }, { "janmode", 1.000f }, { "combstyle", 0.000f }, { "janinst", 1.000f }, { "echodiv", 0.000f }, { "echowarp", 0.000f }, { "trumpet", 0.000f }, { "treadle", 0.692f }, { "florid", 0.000f }, { "pendamt", 0.000f }, { "pendrate", 1.690f }, { "pendlen", 1.897f }, { "pendswing", 0.817f }, { "orramt", 0.000f }, { "orryear", 28.215f }, { "idle", 0.000f }, { "echo", 0.000f }, { "echotime", 52.311f }, { "pedalnoise", 0.000f }, { "barrels", 1.000f }, { "seqmode", 0.000f }, { "chance", 0.392f }, { "every", 4.000f }, { "gradus", 6.000f }, { "bdepth", 0.387f }, { "arkon", 0.000f }, { "strict", 1.000f }, { "syllable", 0.000f }, { "arkdepth", 0.268f }, { "temper", 2.000f }, { "homekey", 8.000f }, { "level", 0.800f }, { "third", 0.269f }, { "revmix", 0.508f }, { "revdecay", 1.751f } } },
            { "Automata", "Margarita", { { "pressure", 0.163f }, { "moisture", 0.093f }, { "grit", 0.301f }, { "bowspeed", 0.383f }, { "morph", 2.559f }, { "thickness", 0.888f }, { "stiffness", 0.560f }, { "drift", 0.759f }, { "driftrate", 0.217f }, { "resonance", 0.365f }, { "release", 0.010f }, { "case", 0.455f }, { "bray", 0.315f }, { "chladni", 0.458f }, { "chexp", 2.200f }, { "vowel", 0.833f }, { "swell", 3.471f }, { "glasslvl", 0.841f }, { "pluckpos", 0.068f }, { "quill", 0.812f }, { "buff", 0.442f }, { "tinehard", 0.896f }, { "tinedecay", 7.925f }, { "pipelvl", 0.514f }, { "pipereg", 0.339f }, { "pipeflue", 0.962f }, { "chiff", 0.507f }, { "pedal", 0.259f }, { "choirs", 0.113f }, { "acttype", 1.000f }, { "actvar", 0.836f }, { "space", 2.000f }, { "echotype", 2.000f }, { "trim", 2.9f }, { "sand", 0.118f }, { "density", 1.000f }, { "scatter", 0.814f }, { "gpitch", 8.372f }, { "janissary", 0.726f }, { "pendamt", 0.580f }, { "pendrate", 1.191f }, { "pendlen", 0.703f }, { "pendswing", 0.316f }, { "orramt", 0.438f }, { "echo", 0.113f }, { "pedalnoise", 0.423f }, { "chance", 0.449f }, { "every", 5.000f }, { "bdepth", 0.359f }, { "syllable", 0.000f }, { "arkdepth", 0.055f }, { "third", 0.386f }, { "revmix", 0.968f }, { "revdecay", 10.169f } } },
            { "Automata", "Talus", { { "pressure", 0.596f }, { "moisture", 0.333f }, { "grit", 0.500f }, { "bowspeed", 0.953f }, { "morph", 2.774f }, { "thickness", 0.734f }, { "stiffness", 0.706f }, { "drift", 0.602f }, { "driftrate", 0.995f }, { "resonance", 0.577f }, { "attack", 2.033f }, { "release", 0.010f }, { "case", 0.326f }, { "bray", 0.350f }, { "chladni", 0.250f }, { "laybell", 0.000f }, { "laymemb", 0.000f }, { "layrod", 0.000f }, { "laytongue", 0.000f }, { "chexp", 2.131f }, { "vowel", 0.901f }, { "swell", 5.000f }, { "overlvl", 2.305f }, { "dronelvl", 0.000f }, { "dronenote", 0.000f }, { "droneoct", 3.000f }, { "dronefifth", 0.000f }, { "dronewidth", 0.763f }, { "dronedepth", 0.448f }, { "glasslvl", 0.629f }, { "jacklvl", 0.000f }, { "pluckpos", 0.174f }, { "quill", 0.445f }, { "buff", 0.760f }, { "comblvl", 0.000f }, { "tinehard", 0.513f }, { "tinedecay", 0.456f }, { "pipelvl", 0.000f }, { "pipereg", 0.000f }, { "pipeflue", 0.693f }, { "chiff", 0.264f }, { "pedal", 0.000f }, { "choirs", 0.000f }, { "actlvl", 0.000f }, { "acttype", 3.000f }, { "actvar", 0.614f }, { "bglvl", 0.000f }, { "space", 3.000f }, { "echotype", 2.000f }, { "roomtone", 0.000f }, { "trim", 1.9f }, { "sand", 0.000f }, { "grainms", 12.528f }, { "density", 9.171f }, { "scatter", 0.645f }, { "gpitch", 4.343f }, { "freeze", 0.000f }, { "figures", 0.000f }, { "sing", 0.000f }, { "janissary", 0.000f }, { "janmode", 1.000f }, { "combstyle", 0.000f }, { "janinst", 2.000f }, { "echodiv", 0.000f }, { "echowarp", 0.000f }, { "trumpet", 0.000f }, { "treadle", 0.381f }, { "florid", 0.000f }, { "pendamt", 0.000f }, { "pendrate", 0.706f }, { "pendlen", 1.434f }, { "pendswing", 0.106f }, { "orramt", 0.899f }, { "orryear", 100.704f }, { "idle", 0.000f }, { "echo", 0.000f }, { "echotime", 59.005f }, { "pedalnoise", 0.000f }, { "barrels", 0.000f }, { "seqmode", 0.000f }, { "chance", 0.140f }, { "every", 7.000f }, { "gradus", 5.000f }, { "bdepth", 0.262f }, { "arkon", 0.000f }, { "strict", 1.000f }, { "syllable", 0.000f }, { "arkdepth", 0.319f }, { "temper", 1.000f }, { "homekey", 0.000f }, { "level", 0.800f }, { "third", 0.350f }, { "revmix", 0.891f }, { "revdecay", 7.189f } } },
            { "Automata", "Corallium", { { "pressure", 0.352f }, { "moisture", 0.220f }, { "grit", 0.648f }, { "bowspeed", 0.168f }, { "morph", 2.190f }, { "thickness", 0.129f }, { "stiffness", 0.543f }, { "drift", 0.075f }, { "driftrate", 0.021f }, { "resonance", 0.659f }, { "release", 2.930f }, { "case", 0.523f }, { "bray", 0.515f }, { "chladni", 0.841f }, { "chexp", 1.457f }, { "vowel", -0.975f }, { "swell", 5.585f }, { "glasslvl", 0.289f }, { "pluckpos", 0.136f }, { "quill", 0.345f }, { "buff", 0.485f }, { "tinehard", 0.268f }, { "tinedecay", 7.990f }, { "pipelvl", 0.031f }, { "pipereg", 0.652f }, { "pipeflue", 0.228f }, { "chiff", 0.600f }, { "pedal", 0.263f }, { "choirs", 0.905f }, { "actlvl", 0.275f }, { "acttype", 2.000f }, { "actvar", 0.905f }, { "space", 4.000f }, { "trim", 10.3f }, { "sand", 0.571f }, { "density", 14.261f }, { "scatter", 0.036f }, { "gpitch", 7.501f }, { "janissary", 0.238f }, { "pendrate", 0.150f }, { "pendlen", 0.601f }, { "pendswing", 0.555f }, { "orramt", 0.828f }, { "echo", 0.567f }, { "pedalnoise", 0.134f }, { "chance", 0.782f }, { "every", 1.000f }, { "gradus", 11.000f }, { "bdepth", 0.672f }, { "syllable", 2.000f }, { "arkdepth", 0.486f }, { "third", 0.698f }, { "revmix", 0.838f }, { "revdecay", 0.608f } } },
            { "Automata", "Ambra", { { "pressure", 0.245f }, { "moisture", 0.954f }, { "grit", 0.817f }, { "bowspeed", 0.071f }, { "morph", 2.676f }, { "thickness", 0.760f }, { "stiffness", 0.519f }, { "drift", 0.919f }, { "driftrate", 0.042f }, { "resonance", 0.191f }, { "release", 1.441f }, { "case", 0.701f }, { "bray", 0.899f }, { "chladni", 0.586f }, { "chexp", 1.525f }, { "vowel", 0.607f }, { "swell", 5.232f }, { "glasslvl", 0.279f }, { "jacklvl", 0.167f }, { "pluckpos", 0.290f }, { "quill", 0.587f }, { "buff", 0.876f }, { "tinehard", 0.452f }, { "tinedecay", 2.978f }, { "pipelvl", 0.810f }, { "pipereg", 1.706f }, { "pipeflue", 0.190f }, { "chiff", 0.087f }, { "pedal", 0.625f }, { "choirs", 0.968f }, { "actlvl", 0.422f }, { "acttype", 1.000f }, { "actvar", 0.934f }, { "bglvl", 0.192f }, { "space", 4.000f }, { "echotype", 1.000f }, { "roomtone", 0.079f }, { "trim", -8.9f }, { "sand", 0.795f }, { "density", 13.951f }, { "scatter", 0.173f }, { "gpitch", 7.963f }, { "janissary", 0.816f }, { "pendrate", 0.100f }, { "pendlen", 1.137f }, { "pendswing", 0.693f }, { "orramt", 0.184f }, { "pedalnoise", 0.660f }, { "seqmode", 1.000f }, { "chance", 0.455f }, { "every", 7.000f }, { "gradus", 9.000f }, { "bdepth", 0.870f }, { "arkon", 1.000f }, { "arkdepth", 0.366f }, { "third", 0.038f }, { "revmix", 0.436f }, { "revdecay", 4.377f } } },
            { "Extrema", "Minium", { { "pressure", 0.963f }, { "moisture", 0.682f }, { "grit", 0.833f }, { "bowspeed", 0.554f }, { "morph", 2.531f }, { "thickness", 0.191f }, { "stiffness", 0.389f }, { "drift", 0.892f }, { "driftrate", 1.321f }, { "resonance", 0.850f }, { "attack", 0.001f }, { "release", 0.010f }, { "case", 0.074f }, { "bray", 0.350f }, { "chladni", 0.250f }, { "laybell", 0.000f }, { "laymemb", 0.000f }, { "layrod", 0.000f }, { "laytongue", 0.000f }, { "chexp", 1.858f }, { "vowel", 0.217f }, { "swell", 2.000f }, { "overlvl", 3.336f }, { "dronelvl", 0.000f }, { "dronenote", 0.000f }, { "droneoct", 3.000f }, { "dronefifth", 0.000f }, { "dronewidth", 0.711f }, { "dronedepth", 0.529f }, { "glasslvl", 0.976f }, { "jacklvl", 0.000f }, { "pluckpos", 0.099f }, { "quill", 0.774f }, { "buff", 0.513f }, { "comblvl", 0.000f }, { "tinehard", 0.558f }, { "tinedecay", 4.088f }, { "pipelvl", 0.000f }, { "pipereg", 1.000f }, { "pipeflue", 0.604f }, { "chiff", 0.925f }, { "pedal", 0.000f }, { "choirs", 1.000f }, { "actlvl", 0.000f }, { "acttype", 4.000f }, { "actvar", 0.580f }, { "bglvl", 0.000f }, { "space", 4.000f }, { "echotype", 1.000f }, { "roomtone", 0.000f }, { "trim", -7.4f }, { "sand", 0.000f }, { "grainms", 107.947f }, { "density", 22.869f }, { "scatter", 0.543f }, { "gpitch", 5.083f }, { "freeze", 0.000f }, { "figures", 0.000f }, { "sing", 0.000f }, { "janissary", 0.000f }, { "janmode", 1.000f }, { "combstyle", 0.000f }, { "janinst", 4.000f }, { "echodiv", 0.000f }, { "echowarp", 0.000f }, { "trumpet", 0.000f }, { "treadle", 0.217f }, { "florid", 0.000f }, { "pendamt", 0.000f }, { "pendrate", 3.759f }, { "pendlen", 1.278f }, { "pendswing", 0.676f }, { "orramt", 0.000f }, { "orryear", 32.465f }, { "idle", 0.000f }, { "echo", 0.000f }, { "echotime", 203.115f }, { "pedalnoise", 0.000f }, { "barrels", 0.000f }, { "seqmode", 0.000f }, { "chance", 0.408f }, { "every", 2.000f }, { "gradus", 2.000f }, { "bdepth", 0.089f }, { "arkon", 0.000f }, { "strict", 1.000f }, { "syllable", 1.000f }, { "arkdepth", 0.794f }, { "temper", 1.000f }, { "homekey", 0.000f }, { "level", 0.800f }, { "third", 0.350f }, { "revmix", 0.910f }, { "revdecay", 1.637f } } },
            { "Extrema", "Borax", { { "pressure", 0.239f }, { "moisture", 0.360f }, { "grit", 0.500f }, { "bowspeed", 0.958f }, { "morph", 2.795f }, { "thickness", 0.230f }, { "stiffness", 0.116f }, { "drift", 0.146f }, { "driftrate", 0.042f }, { "resonance", 0.685f }, { "attack", 2.300f }, { "release", 2.860f }, { "case", 0.477f }, { "bray", 0.350f }, { "chladni", 0.250f }, { "laybell", 0.000f }, { "laymemb", 0.000f }, { "layrod", 0.000f }, { "laytongue", 0.000f }, { "chexp", 1.537f }, { "vowel", -0.227f }, { "swell", 3.000f }, { "overlvl", 0.523f }, { "dronelvl", 0.000f }, { "dronenote", 0.000f }, { "droneoct", 4.000f }, { "dronefifth", 1.000f }, { "dronewidth", 0.612f }, { "dronedepth", 0.183f }, { "glasslvl", 0.818f }, { "jacklvl", 0.000f }, { "pluckpos", 0.480f }, { "quill", 0.247f }, { "buff", 0.233f }, { "comblvl", 0.000f }, { "tinehard", 0.645f }, { "tinedecay", 1.273f }, { "pipelvl", 0.000f }, { "pipereg", 2.000f }, { "pipeflue", 0.978f }, { "chiff", 0.725f }, { "pedal", 0.000f }, { "choirs", 0.000f }, { "actlvl", 0.000f }, { "acttype", 3.000f }, { "actvar", 0.421f }, { "bglvl", 0.000f }, { "space", 0.000f }, { "echotype", 3.000f }, { "roomtone", 0.000f }, { "trim", 11.6f }, { "sand", 0.706f }, { "grainms", 145.204f }, { "density", 11.580f }, { "scatter", 0.705f }, { "gpitch", 7.000f }, { "freeze", 1.000f }, { "figures", 0.000f }, { "sing", 0.000f }, { "janissary", 0.000f }, { "janmode", 1.000f }, { "combstyle", 0.000f }, { "janinst", 2.000f }, { "echodiv", 0.000f }, { "echowarp", 0.000f }, { "trumpet", 0.000f }, { "treadle", 0.812f }, { "florid", 0.000f }, { "pendamt", 0.000f }, { "pendrate", 0.135f }, { "pendlen", 1.869f }, { "pendswing", 0.076f }, { "orramt", 0.000f }, { "orryear", 11.972f }, { "idle", 0.000f }, { "echo", 0.000f }, { "echotime", 168.320f }, { "pedalnoise", 0.000f }, { "barrels", 0.000f }, { "seqmode", 0.000f }, { "chance", 0.872f }, { "every", 3.000f }, { "gradus", 7.000f }, { "bdepth", 0.989f }, { "arkon", 0.000f }, { "strict", 1.000f }, { "syllable", 1.000f }, { "arkdepth", 0.060f }, { "temper", 1.000f }, { "homekey", 0.000f }, { "level", 0.800f }, { "third", 0.298f }, { "revmix", 0.742f }, { "revdecay", 0.612f } } },
            { "Extrema", "Tartarum", { { "pressure", 0.549f }, { "moisture", 0.164f }, { "grit", 0.036f }, { "bowspeed", 0.994f }, { "morph", 2.963f }, { "thickness", 0.632f }, { "stiffness", 0.879f }, { "drift", 0.804f }, { "driftrate", 0.431f }, { "resonance", 0.335f }, { "attack", 0.015f }, { "release", 0.155f }, { "case", 0.482f }, { "bray", 0.076f }, { "chladni", 0.013f }, { "laybell", 0.000f }, { "laymemb", 0.000f }, { "layrod", 0.000f }, { "laytongue", 0.000f }, { "chexp", 1.668f }, { "vowel", 0.148f }, { "swell", 4.000f }, { "overlvl", 0.637f }, { "dronelvl", 0.000f }, { "dronenote", 0.000f }, { "droneoct", 3.000f }, { "dronefifth", 0.000f }, { "dronewidth", 0.935f }, { "dronedepth", 0.074f }, { "glasslvl", 0.926f }, { "jacklvl", 0.000f }, { "pluckpos", 0.228f }, { "quill", 0.110f }, { "buff", 0.152f }, { "comblvl", 0.000f }, { "tinehard", 0.700f }, { "tinedecay", 0.352f }, { "pipelvl", 0.000f }, { "pipereg", 0.000f }, { "pipeflue", 0.574f }, { "chiff", 0.308f }, { "pedal", 0.000f }, { "choirs", 1.000f }, { "actlvl", 0.000f }, { "acttype", 2.000f }, { "actvar", 0.426f }, { "bglvl", 0.000f }, { "space", 0.000f }, { "echotype", 1.000f }, { "roomtone", 0.000f }, { "trim", -8.9f }, { "sand", 0.606f }, { "grainms", 333.402f }, { "density", 45.758f }, { "scatter", 0.487f }, { "gpitch", 0.000f }, { "freeze", 0.000f }, { "figures", 0.000f }, { "sing", 0.000f }, { "janissary", 0.000f }, { "janmode", 1.000f }, { "combstyle", 0.000f }, { "janinst", 2.000f }, { "echodiv", 0.000f }, { "echowarp", 0.000f }, { "trumpet", 0.000f }, { "treadle", 0.459f }, { "florid", 0.000f }, { "pendamt", 0.000f }, { "pendrate", 0.903f }, { "pendlen", 1.016f }, { "pendswing", 0.286f }, { "orramt", 0.000f }, { "orryear", 34.787f }, { "idle", 0.000f }, { "echo", 0.000f }, { "echotime", 985.270f }, { "pedalnoise", 0.000f }, { "barrels", 0.000f }, { "seqmode", 0.000f }, { "chance", 0.630f }, { "every", 7.000f }, { "gradus", 10.000f }, { "bdepth", 0.204f }, { "arkon", 0.000f }, { "strict", 1.000f }, { "syllable", 2.000f }, { "arkdepth", 0.544f }, { "temper", 1.000f }, { "homekey", 0.000f }, { "level", 0.800f }, { "third", 0.350f }, { "revmix", 0.162f }, { "revdecay", 5.193f } } },
            { "Extrema", "Antimonium", { { "jacklvl", 0.6f }, { "comblvl", 0.6f }, { "pipelvl", 0.5f }, { "actlvl", 0.5f }, { "barrels", 1.0f }, { "arkon", 1.0f }, { "space", 3.0f }, { "revmix", 0.45f }, { "bglvl", 0.3f }, { "acttype", 4.0f }, { "trim", -3.9f } } },
            { "Extrema", "Fumus", { { "pressure", 0.770f }, { "moisture", 0.999f }, { "grit", 0.679f }, { "bowspeed", 0.710f }, { "morph", 2.685f }, { "thickness", 0.873f }, { "stiffness", 0.444f }, { "drift", 0.221f }, { "driftrate", 0.307f }, { "resonance", 0.428f }, { "attack", 0.601f }, { "release", 5.849f }, { "case", 0.959f }, { "bray", 0.144f }, { "chladni", 0.713f }, { "laybell", 0.000f }, { "laymemb", 0.000f }, { "layrod", 0.000f }, { "laytongue", 0.000f }, { "chexp", 1.454f }, { "vowel", 0.270f }, { "swell", 14.124f }, { "overlvl", 1.460f }, { "dronelvl", 0.000f }, { "dronenote", 8.000f }, { "droneoct", 2.000f }, { "dronefifth", 0.000f }, { "dronewidth", 0.684f }, { "dronedepth", 0.027f }, { "glasslvl", 0.911f }, { "jacklvl", 0.000f }, { "pluckpos", 0.132f }, { "quill", 0.974f }, { "buff", 0.834f }, { "comblvl", 0.000f }, { "tinehard", 0.480f }, { "tinedecay", 0.909f }, { "pipelvl", 0.000f }, { "pipereg", 1.000f }, { "pipeflue", 0.556f }, { "chiff", 0.281f }, { "pedal", 0.000f }, { "choirs", 2.000f }, { "actlvl", 0.129f }, { "acttype", 1.000f }, { "actvar", 0.578f }, { "bglvl", 0.000f }, { "space", 2.000f }, { "echotype", 2.000f }, { "roomtone", 0.000f }, { "trim", -14.9f }, { "sand", 0.000f }, { "grainms", 209.060f }, { "density", 18.327f }, { "scatter", 0.009f }, { "gpitch", 8.396f }, { "freeze", 0.000f }, { "figures", 0.000f }, { "sing", 0.000f }, { "janissary", 0.000f }, { "janmode", 1.000f }, { "combstyle", 0.000f }, { "janinst", 4.000f }, { "echodiv", 0.000f }, { "echowarp", 0.000f }, { "trumpet", 0.000f }, { "treadle", 0.106f }, { "florid", 0.000f }, { "pendamt", 0.000f }, { "pendrate", 0.483f }, { "pendlen", 0.341f }, { "pendswing", 0.960f }, { "orramt", 0.000f }, { "orryear", 12.776f }, { "idle", 0.000f }, { "echo", 0.000f }, { "echotime", 40.627f }, { "pedalnoise", 0.000f }, { "barrels", 0.000f }, { "seqmode", 0.000f }, { "chance", 0.186f }, { "every", 4.000f }, { "gradus", 10.000f }, { "bdepth", 0.343f }, { "arkon", 0.000f }, { "strict", 1.000f }, { "syllable", 1.000f }, { "arkdepth", 0.489f }, { "temper", 1.000f }, { "homekey", 0.000f }, { "level", 0.800f }, { "third", 0.123f }, { "revmix", 0.122f }, { "revdecay", 2.165f } } },
            { "Extrema", "Nitrum", { { "revmix", 0.0f }, { "case", 1.0f }, { "bray", 0.8f }, { "resonance", 0.3f }, { "grit", 0.6f }, { "trim", -13.0f } } },
            { "Extrema", "Arsenicum", { { "moisture", 1.0f }, { "pressure", 0.15f }, { "resonance", 0.98f }, { "revmix", 0.8f }, { "revdecay", 12.0f }, { "space", 4.0f }, { "release", 8.0f }, { "trim", 1.7f } } },
            { "Extrema", "Favilla", { { "pressure", 0.712f }, { "moisture", 0.231f }, { "grit", 0.412f }, { "bowspeed", 0.902f }, { "morph", 0.331f }, { "thickness", 0.277f }, { "stiffness", 0.143f }, { "drift", 0.528f }, { "driftrate", 1.065f }, { "resonance", 0.125f }, { "attack", 0.057f }, { "release", 0.041f }, { "case", 0.641f }, { "bray", 0.669f }, { "chladni", 0.250f }, { "laybell", 0.000f }, { "laymemb", 0.000f }, { "layrod", 0.000f }, { "laytongue", 0.000f }, { "chexp", 2.214f }, { "vowel", -0.915f }, { "swell", 4.000f }, { "overlvl", 0.649f }, { "dronelvl", 0.000f }, { "dronenote", 6.000f }, { "droneoct", 4.000f }, { "dronefifth", 1.000f }, { "dronewidth", 0.423f }, { "dronedepth", 0.166f }, { "glasslvl", 0.930f }, { "jacklvl", 0.000f }, { "pluckpos", 0.309f }, { "quill", 0.665f }, { "buff", 0.640f }, { "comblvl", 0.000f }, { "tinehard", 0.700f }, { "tinedecay", 1.911f }, { "pipelvl", 0.000f }, { "pipereg", 1.000f }, { "pipeflue", 0.559f }, { "chiff", 0.124f }, { "pedal", 0.000f }, { "choirs", 2.000f }, { "actlvl", 0.000f }, { "acttype", 3.000f }, { "actvar", 0.116f }, { "bglvl", 0.000f }, { "space", 4.000f }, { "echotype", 1.000f }, { "roomtone", 0.000f }, { "trim", -12.4f }, { "sand", 0.000f }, { "grainms", 58.485f }, { "density", 34.306f }, { "scatter", 0.957f }, { "gpitch", 5.562f }, { "freeze", 0.000f }, { "figures", 0.000f }, { "sing", 0.000f }, { "janissary", 0.000f }, { "janmode", 1.000f }, { "combstyle", 0.000f }, { "janinst", 3.000f }, { "echodiv", 0.000f }, { "echowarp", 0.000f }, { "trumpet", 0.000f }, { "treadle", 0.357f }, { "florid", 0.000f }, { "pendamt", 0.000f }, { "pendrate", 2.977f }, { "pendlen", 0.428f }, { "pendswing", 0.421f }, { "orramt", 0.000f }, { "orryear", 181.673f }, { "idle", 0.000f }, { "echo", 0.000f }, { "echotime", 395.810f }, { "pedalnoise", 0.000f }, { "barrels", 0.000f }, { "seqmode", 1.000f }, { "chance", 0.525f }, { "every", 6.000f }, { "gradus", 7.000f }, { "bdepth", 0.208f }, { "arkon", 0.000f }, { "strict", 1.000f }, { "syllable", 1.000f }, { "arkdepth", 0.429f }, { "temper", 3.000f }, { "homekey", 3.000f }, { "level", 0.800f }, { "third", 0.782f }, { "revmix", 0.224f }, { "revdecay", 1.321f } } },
            { "Extrema", "Vitriolum", { { "morph", 1.0f }, { "grit", 1.0f }, { "drift", 1.0f }, { "driftrate", 4.0f }, { "resonance", 0.95f }, { "chladni", 1.0f }, { "trim", -1.4f } } },
            { "Extrema", "Ammoniacum", { { "pressure", 0.476f }, { "moisture", 0.647f }, { "grit", 0.426f }, { "bowspeed", 0.718f }, { "morph", 2.673f }, { "thickness", 0.942f }, { "stiffness", 0.323f }, { "drift", 0.007f }, { "driftrate", 0.221f }, { "resonance", 0.387f }, { "attack", 1.386f }, { "release", 2.184f }, { "case", 0.784f }, { "bray", 0.545f }, { "chladni", 0.637f }, { "laybell", 0.000f }, { "laymemb", 0.000f }, { "layrod", 0.000f }, { "laytongue", 0.000f }, { "chexp", 1.734f }, { "vowel", 0.191f }, { "swell", 12.943f }, { "overlvl", 2.108f }, { "dronelvl", 0.000f }, { "dronenote", 3.000f }, { "droneoct", 4.000f }, { "dronefifth", 1.000f }, { "dronewidth", 0.793f }, { "dronedepth", 0.440f }, { "glasslvl", 0.895f }, { "jacklvl", 0.000f }, { "pluckpos", 0.207f }, { "quill", 0.965f }, { "buff", 0.842f }, { "comblvl", 0.000f }, { "tinehard", 0.019f }, { "tinedecay", 0.808f }, { "pipelvl", 0.000f }, { "pipereg", 1.000f }, { "pipeflue", 0.982f }, { "chiff", 0.093f }, { "pedal", 0.000f }, { "choirs", 2.000f }, { "actlvl", 0.052f }, { "acttype", 2.000f }, { "actvar", 0.154f }, { "bglvl", 0.000f }, { "space", 5.000f }, { "echotype", 1.000f }, { "roomtone", 0.000f }, { "trim", -3.9f }, { "sand", 0.834f }, { "grainms", 20.331f }, { "density", 19.810f }, { "scatter", 0.945f }, { "gpitch", 7.000f }, { "freeze", 0.000f }, { "figures", 0.000f }, { "sing", 0.000f }, { "janissary", 0.000f }, { "janmode", 1.000f }, { "combstyle", 0.000f }, { "janinst", 1.000f }, { "echodiv", 0.000f }, { "echowarp", 0.000f }, { "trumpet", 0.000f }, { "treadle", 0.147f }, { "florid", 0.000f }, { "pendamt", 0.000f }, { "pendrate", 0.919f }, { "pendlen", 1.383f }, { "pendswing", 0.960f }, { "orramt", 0.000f }, { "orryear", 194.168f }, { "idle", 0.000f }, { "echo", 0.000f }, { "echotime", 465.837f }, { "pedalnoise", 0.000f }, { "barrels", 0.000f }, { "seqmode", 0.000f }, { "chance", 0.949f }, { "every", 3.000f }, { "gradus", 6.000f }, { "bdepth", 0.710f }, { "arkon", 0.000f }, { "strict", 1.000f }, { "syllable", 1.000f }, { "arkdepth", 0.733f }, { "temper", 1.000f }, { "homekey", 0.000f }, { "level", 0.800f }, { "third", 0.747f }, { "revmix", 0.992f }, { "revdecay", 0.680f } } },
            { "Extrema", "Alumen", { { "pressure", 0.707f }, { "moisture", 0.756f }, { "grit", 0.500f }, { "bowspeed", 0.089f }, { "morph", 2.505f }, { "thickness", 0.577f }, { "stiffness", 0.822f }, { "drift", 0.240f }, { "driftrate", 2.868f }, { "resonance", 0.463f }, { "attack", 3.052f }, { "release", 0.057f }, { "case", 0.070f }, { "bray", 0.350f }, { "chladni", 0.250f }, { "laybell", 0.000f }, { "laymemb", 0.000f }, { "layrod", 0.000f }, { "laytongue", 0.000f }, { "chexp", 1.838f }, { "vowel", 0.577f }, { "swell", 4.000f }, { "overlvl", 0.117f }, { "dronelvl", 0.000f }, { "dronenote", 0.000f }, { "droneoct", 2.000f }, { "dronefifth", 0.000f }, { "dronewidth", 0.956f }, { "dronedepth", 0.408f }, { "glasslvl", 0.788f }, { "jacklvl", 0.000f }, { "pluckpos", 0.062f }, { "quill", 0.523f }, { "buff", 0.117f }, { "comblvl", 0.000f }, { "tinehard", 0.595f }, { "tinedecay", 5.485f }, { "pipelvl", 0.000f }, { "pipereg", 1.000f }, { "pipeflue", 0.080f }, { "chiff", 0.155f }, { "pedal", 0.000f }, { "choirs", 0.000f }, { "actlvl", 0.102f }, { "acttype", 0.000f }, { "actvar", 0.737f }, { "bglvl", 0.000f }, { "space", 5.000f }, { "echotype", 2.000f }, { "roomtone", 0.000f }, { "trim", -5.5f }, { "sand", 0.549f }, { "grainms", 110.360f }, { "density", 30.043f }, { "scatter", 0.404f }, { "gpitch", 0.000f }, { "freeze", 0.000f }, { "figures", 0.000f }, { "sing", 0.000f }, { "janissary", 0.000f }, { "janmode", 1.000f }, { "combstyle", 0.000f }, { "janinst", 3.000f }, { "echodiv", 0.000f }, { "echowarp", 0.000f }, { "trumpet", 0.000f }, { "treadle", 0.672f }, { "florid", 0.000f }, { "pendamt", 0.000f }, { "pendrate", 3.507f }, { "pendlen", 1.748f }, { "pendswing", 0.424f }, { "orramt", 0.000f }, { "orryear", 32.650f }, { "idle", 0.000f }, { "echo", 0.000f }, { "echotime", 557.616f }, { "pedalnoise", 0.000f }, { "barrels", 0.000f }, { "seqmode", 0.000f }, { "chance", 0.735f }, { "every", 4.000f }, { "gradus", 5.000f }, { "bdepth", 0.355f }, { "arkon", 0.000f }, { "strict", 1.000f }, { "syllable", 1.000f }, { "arkdepth", 0.304f }, { "temper", 1.000f }, { "homekey", 0.000f }, { "level", 0.800f }, { "third", 0.107f }, { "revmix", 0.133f }, { "revdecay", 4.061f } } },
            { "Extrema", "Sulphur", { { "grit", 1.0f }, { "pressure", 1.0f }, { "moisture", 0.0f }, { "bowspeed", 1.0f }, { "resonance", 0.98f }, { "bray", 1.0f }, { "case", 1.0f }, { "drift", 1.0f }, { "driftrate", 4.0f }, { "trim", -10.2f } } },
            { "Extrema", "Auripigmentum", { { "morph", 3.0f }, { "pressure", 1.0f }, { "grit", 0.9f }, { "resonance", 0.98f }, { "vowel", 1.0f }, { "trim", -13.3f } } },
            { "Extrema", "Calx", { { "grit", 1.0f }, { "pressure", 0.95f }, { "bowspeed", 0.15f }, { "morph", 0.6f }, { "resonance", 0.85f }, { "trim", -1.0f } } },
            { "Extrema", "Realgar", { { "morph", 2.0f }, { "grit", 1.0f }, { "bray", 1.0f }, { "resonance", 0.98f }, { "bowspeed", 0.1f }, { "pressure", 1.0f }, { "trim", -8.2f } } },
            { "Extrema", "Cerussa", { { "pressure", 0.890f }, { "moisture", 0.826f }, { "grit", 0.691f }, { "bowspeed", 0.207f }, { "morph", 2.065f }, { "thickness", 0.307f }, { "stiffness", 0.104f }, { "drift", 0.447f }, { "driftrate", 0.020f }, { "resonance", 0.524f }, { "attack", 1.153f }, { "release", 5.459f }, { "case", 0.673f }, { "bray", 0.350f }, { "chladni", 0.250f }, { "laybell", 0.000f }, { "laymemb", 0.000f }, { "layrod", 0.000f }, { "laytongue", 0.000f }, { "chexp", 1.976f }, { "vowel", -0.569f }, { "swell", 5.000f }, { "overlvl", 1.617f }, { "dronelvl", 0.000f }, { "dronenote", 0.000f }, { "droneoct", 2.000f }, { "dronefifth", 1.000f }, { "dronewidth", 0.819f }, { "dronedepth", 0.082f }, { "glasslvl", 0.850f }, { "jacklvl", 0.000f }, { "pluckpos", 0.329f }, { "quill", 0.786f }, { "buff", 0.496f }, { "comblvl", 0.000f }, { "tinehard", 0.700f }, { "tinedecay", 1.278f }, { "pipelvl", 0.000f }, { "pipereg", 0.000f }, { "pipeflue", 0.624f }, { "chiff", 0.783f }, { "pedal", 0.000f }, { "choirs", 2.000f }, { "actlvl", 0.000f }, { "acttype", 3.000f }, { "actvar", 0.699f }, { "bglvl", 0.000f }, { "space", 3.000f }, { "echotype", 2.000f }, { "roomtone", 0.000f }, { "trim", -6.4f }, { "sand", 0.000f }, { "grainms", 25.406f }, { "density", 1.036f }, { "scatter", 0.956f }, { "gpitch", 7.142f }, { "freeze", 0.000f }, { "figures", 0.000f }, { "sing", 0.000f }, { "janissary", 0.000f }, { "janmode", 1.000f }, { "combstyle", 0.000f }, { "janinst", 0.000f }, { "echodiv", 0.000f }, { "echowarp", 0.000f }, { "trumpet", 0.000f }, { "treadle", 0.241f }, { "florid", 1.000f }, { "pendamt", 0.000f }, { "pendrate", 2.451f }, { "pendlen", 1.720f }, { "pendswing", 0.193f }, { "orramt", 0.000f }, { "orryear", 10.465f }, { "idle", 0.000f }, { "echo", 0.000f }, { "echotime", 1044.035f }, { "pedalnoise", 0.000f }, { "barrels", 0.000f }, { "seqmode", 0.000f }, { "chance", 0.193f }, { "every", 7.000f }, { "gradus", 10.000f }, { "bdepth", 0.666f }, { "arkon", 0.000f }, { "strict", 1.000f }, { "syllable", 0.000f }, { "arkdepth", 0.665f }, { "temper", 1.000f }, { "homekey", 0.000f }, { "level", 0.800f }, { "third", 0.251f }, { "revmix", 0.480f }, { "revdecay", 5.714f } } },
            // Machina: one preset for each module, so every part of the instrument can be heard from a preset
            { "Machina", "Organum",   { { "pipelvl", 0.45f }, { "pipereg", 1.0f }, { "pipeflue", 0.75f }, { "chiff", 0.35f }, { "pedal", 0.4f }, { "glasslvl", 0.6f }, { "revmix", 0.35f }, { "space", 4.0f }, { "revdecay", 5.5f }, { "trim", 0.0f } } },
            { "Machina", "Tuba",      { { "trumpet", 0.5f }, { "reedstop", 0.0f }, { "pipelvl", 0.3f }, { "pipereg", 0.0f }, { "glasslvl", 0.5f }, { "revmix", 0.3f }, { "space", 3.0f }, { "revdecay", 4.0f } } },
            { "Machina", "Cymbalum",  { { "jacklvl", 0.5f }, { "choirs", 1.0f }, { "pluckpos", 0.13f }, { "quill", 0.6f }, { "glasslvl", 0.55f }, { "revmix", 0.25f }, { "space", 2.0f } } },
            { "Machina", "Pyxis",     { { "comblvl", 0.7f }, { "combstyle", 0.25f }, { "tinehard", 0.55f }, { "tinedecay", 4.0f }, { "glasslvl", 0.35f }, { "revmix", 0.3f }, { "space", 2.0f }, { "revdecay", 3.0f } } },
            { "Machina", "Orbita",    { { "orramt", 0.55f }, { "orrsync", 3.0f }, { "orrmoves", 0.0f }, { "resonance", 0.8f }, { "revmix", 0.35f }, { "space", 4.0f } } },
            { "Machina", "Libratio",  { { "pendamt", 0.5f }, { "pendsync", 3.0f }, { "pendlen", 1.4f }, { "revmix", 0.3f }, { "space", 3.0f } } },
            { "Machina", "Rota",      { { "barrels", 1.0f }, { "seqmode", 0.0f }, { "bdepth", 0.55f }, { "every", 1.0f }, { "figures", 1.0f }, { "comblvl", 0.35f }, { "glasslvl", 0.7f }, { "revmix", 0.3f }, { "space", 2.0f } } },
            { "Machina", "Alea",      { { "barrels", 1.0f }, { "seqmode", 2.0f }, { "comblvl", 0.5f }, { "jacklvl", 0.3f }, { "glasslvl", 0.45f }, { "revmix", 0.25f }, { "space", 2.0f } } },
            { "Machina", "Arca",      { { "arkon", 1.0f }, { "sing", 2.0f }, { "arktable", 1.0f }, { "arkdepth", 0.45f }, { "pipelvl", 0.3f }, { "revmix", 0.4f }, { "space", 4.0f }, { "revdecay", 6.0f } } },
            { "Machina", "Arena",     { { "sand", 0.5f }, { "grainms", 120.0f }, { "density", 24.0f }, { "scatter", 0.4f }, { "gpitch", 12.0f }, { "revmix", 0.35f }, { "space", 3.0f } } },
            { "Machina", "Bordunus",  { { "dronelvl", 0.5f }, { "dronenote", 0.0f }, { "droneoct", 2.0f }, { "dronefifth", 1.0f }, { "dronewidth", 0.6f }, { "revmix", 0.35f }, { "space", 4.0f } } },
            { "Machina", "Echo",      { { "echo", 0.4f }, { "echotype", 3.0f }, { "echodiv", 5.0f }, { "revmix", 0.25f }, { "space", 3.0f } } },
            { "Machina", "Tympanum",  { { "janissary", 0.45f }, { "janmode", 1.0f }, { "janinst", 0.0f }, { "barrels", 1.0f }, { "seqmode", 0.0f }, { "bdepth", 0.3f }, { "pipelvl", 0.35f }, { "glasslvl", 0.6f }, { "revmix", 0.25f }, { "space", 3.0f } } }
        };
        return list;
    }

    const std::vector<std::pair<const char*, float>>& presetBase()
    {
        static const std::vector<std::pair<const char*, float>> base = []
        {
            // the values the first presets were made on, then every other parameter at its default
            std::vector<std::pair<const char*, float>> v = {
                { "pressure", 0.65f }, { "moisture", 0.25f }, { "grit", 0.4f }, { "bowspeed", 0.5f }, { "morph", 0.0f },
                { "thickness", 0.4f }, { "stiffness", 0.5f }, { "drift", 0.25f }, { "driftrate", 0.5f }, { "resonance", 0.6f },
                { "attack", 0.03f }, { "release", 1.2f }, { "level", 0.8f }, { "case", 0.5f }, { "bray", 0.35f },
                { "chladni", 0.0f }, { "chexp", 1.9f }, { "temper", 1.0f }, { "homekey", 0.0f }, { "third", 0.3f },
                { "revmix", 0.3f }, { "revdecay", 3.5f } };
            for (const auto& d : HyaloProcessor::paramDefs())
            {
                const juce::String id (d.id);
                // the search settings and the master settings belong to the player, never to a preset
                if (id == "searchdist" || id == "keeproom" || id == "keepstops" || id == "keeptuning"
                    || id == "master" || id == "mwidth" || id == "mdepth" || id == "voices" || id == "mpe" || id == "latch" || id == "oversample" || id == "exttune" || id == "seedlock" || id == "idle") continue;
                bool have = false;
                for (auto& kv : v) if (id == kv.first) have = true;
                if (! have) v.push_back ({ d.id, d.def });
            }
            return v;
        }();
        return base;
    }
}

//==============================================================================
// Your own presets: one file each in ~/Library/Audio/Presets/inter_mission/Tympanum, listed after the
// built-in ones in the folder "Servata" (kept things).
juce::File HyaloProcessor::userPresetDir()
{
    const auto base = juce::File::getSpecialLocation (juce::File::userHomeDirectory).getChildFile ("Library/Audio/Presets/inter_mission");
    return base.getChildFile ("Tympanum");
}

std::vector<HyaloProcessor::UserPreset>& HyaloProcessor::userPresets()
{
    static std::vector<UserPreset> list;
    return list;
}

void HyaloProcessor::rescanUserPresets()
{
    auto& list = userPresets();
    list.clear();
    for (const auto& f : userPresetDir().findChildFiles (juce::File::findFiles, false, "*.hyalo"))
        list.push_back ({ f.getFileNameWithoutExtension(), f });
    std::sort (list.begin(), list.end(), [] (const UserPreset& a, const UserPreset& b) { return a.name.compareNatural (b.name) < 0; });
    favourites().clear();
    favourites().addLines (userPresetDir().getChildFile ("Favourites.txt").loadFileAsString());
    favourites().removeEmptyStrings();
}

bool HyaloProcessor::saveUserPreset (const juce::String& rawName)
{
    const auto name = juce::File::createLegalFileName (rawName.trim());
    if (name.isEmpty()) return false;
    const auto dir = userPresetDir();
    if (! dir.createDirectory()) return false;
    auto state = apvts.copyState();
    state.removeProperty ("program", nullptr);
    auto xml = state.createXml();
    if (xml == nullptr || ! xml->writeTo (dir.getChildFile (name + ".hyalo"))) return false;
    rescanUserPresets();
    const auto& list = userPresets();
    for (size_t k = 0; k < list.size(); ++k)
        if (list[k].name == name) { currentProgram = (int) (presets().size() + k); thrown = 0; }
    return true;
}

// Favourites: built-in or saved, kept by folder and name in Favourites.txt beside the saved presets
juce::StringArray& HyaloProcessor::favourites()
{
    static juce::StringArray list;
    return list;
}

juce::String HyaloProcessor::favouriteKey (int i)
{
    return getProgramFolder (i) + "/" + getProgramName (i);
}

bool HyaloProcessor::isFavourite (int i) { return favourites().contains (favouriteKey (i)); }

void HyaloProcessor::toggleFavourite (int i)
{
    if (! juce::isPositiveAndBelow (i, getNumPrograms())) return;
    auto& f = favourites();
    const auto k = favouriteKey (i);
    if (f.contains (k)) f.removeString (k); else f.add (k);
    if (userPresetDir().createDirectory())
        userPresetDir().getChildFile ("Favourites.txt").replaceWithText (f.joinIntoString ("\n"));
}

juce::String HyaloProcessor::currentDisplayName()
{
    return thrown > 0 ? "Iactus " + juce::String (thrown) : getProgramName (currentProgram);
}

int HyaloProcessor::getNumPrograms() { return (int) (presets().size() + userPresets().size()); }

juce::String HyaloProcessor::getProgramFolder (int i)
{
    const int nf = (int) presets().size();
    if (juce::isPositiveAndBelow (i, nf)) return presets()[(size_t) i].folder;
    return juce::isPositiveAndBelow (i - nf, (int) userPresets().size()) ? juce::String ("Servata") : juce::String();
}

const juce::String HyaloProcessor::getProgramName (int i)
{
    const int nf = (int) presets().size();
    if (juce::isPositiveAndBelow (i, nf)) return presets()[(size_t) i].name;
    return juce::isPositiveAndBelow (i - nf, (int) userPresets().size()) ? userPresets()[(size_t) (i - nf)].name : juce::String();
}

void HyaloProcessor::setCurrentProgram (int i)
{
    if (! juce::isPositiveAndBelow (i, getNumPrograms()))
        return;
    // Hosts (Logic among them) re-select the saved program number right after restoring a session.
    // Applying the preset then would overwrite the restored settings, so that one call is skipped.
    if (restoringState && i == currentProgram) { restoringState = false; return; }
    restoringState = false;
    currentProgram = i;
    thrown = 0;
    const int nf = (int) presets().size();
    if (i >= nf)
    {
        if (auto xml = juce::XmlDocument::parse (userPresets()[(size_t) (i - nf)].file))
            if (xml->hasTagName (apvts.state.getType()))
            {
                // the search settings and the master settings are yours, not part of a saved sound
                static const char* own[] = { "searchdist", "keeproom", "keepstops", "keeptuning", "master", "mwidth", "mdepth", "voices", "mpe", "latch", "oversample", "exttune", "seedlock", "idle" };
                constexpr int nOwn = (int) (sizeof (own) / sizeof (own[0]));
                float keep[nOwn];
                for (int k = 0; k < nOwn; ++k) keep[k] = param (own[k]);
                apvts.replaceState (juce::ValueTree::fromXml (*xml));
                for (int k = 0; k < nOwn; ++k)
                    if (auto* p = apvts.getParameter (own[k])) p->setValueNotifyingHost (p->convertTo0to1 (keep[k]));
                loadMechanismState();
            }
        return;
    }
    auto set = [this] (const char* id, float v)
    {
        if (auto* p = apvts.getParameter (id))
            p->setValueNotifyingHost (p->convertTo0to1 (v));
    };
    for (const auto& kv : presetBase()) set (kv.first, kv.second);
    // Layer levels were rebalanced in 1.6 (Jacks -4 dB, Panharmonicon pipes +10 dB, percussion +6 dB): the
    // factory presets made before keep their balance. The comb is left 8 dB quieter on purpose.
    for (const auto& kv : presets()[(size_t) i].values)
    {
        const juce::String id (kv.first);
        float v = kv.second;
        if (juce::String (presets()[(size_t) i].folder) != "Machina")
        {
            if (id == "jacklvl")   v = juce::jmin (1.0f, v * 1.585f);
            if (id == "pipelvl")   v *= 0.316f;
            if (id == "trumpet")   v *= 0.56f;
            if (id == "janissary") v *= 0.5f;
        }
        set (kv.first, v);
    }
}

void HyaloProcessor::selectSlot (int slot)
{
    if (morphPos >= 0.0f) { morphPos = -1.0f; if (abStore[slot].isValid()) { apvts.replaceState (abStore[slot].createCopy()); abSlot = slot; loadMechanismState(); } return; }
    if (slot == abSlot) return;
    // each slot keeps its own sound and the name of the preset or throw it came from
    abStore[abSlot] = apvts.copyState();
    abProgram[abSlot] = currentProgram; abThrown[abSlot] = thrown;
    abSlot = slot;
    if (abStore[slot].isValid())
    {
        apvts.replaceState (abStore[slot].createCopy());
        currentProgram = abProgram[slot]; thrown = abThrown[slot];
        loadMechanismState();
    }
}

// Morph: every setting between slot A (0) and slot B (1); a choice takes the nearer slot's value
void HyaloProcessor::morphAB (float t)
{
    if (morphPos < 0.0f) abStore[abSlot] = apvts.copyState();   // keep the slot as it was before the blend began
    for (auto& s : abStore) if (! s.isValid()) s = apvts.copyState();   // a slot never visited holds the present sound
    auto valueIn = [] (const juce::ValueTree& st, const juce::String& id, float fallback)
    {
        for (int i = 0; i < st.getNumChildren(); ++i)
            if (st.getChild (i).getProperty ("id").toString() == id) return (float) st.getChild (i).getProperty ("value");
        return fallback;
    };
    static const juce::StringArray own { "master", "mwidth", "mdepth", "voices", "mpe", "latch", "oversample", "exttune", "seedlock", "idle", "searchdist", "keeproom", "keepstops", "keeptuning" };
    for (auto* p : getParameters())
        if (auto* rp = dynamic_cast<juce::RangedAudioParameter*> (p))
        {
            if (own.contains (rp->getParameterID()) || isLocked (rp->getParameterID())) continue;
            const float now = rp->convertFrom0to1 (rp->getValue());
            const float a = valueIn (abStore[0], rp->getParameterID(), now), b = valueIn (abStore[1], rp->getParameterID(), now);
            const bool stepped = rp->getNormalisableRange().interval >= 1.0f;
            const float v = stepped ? (t < 0.5f ? a : b) : a + t * (b - a);
            rp->setValueNotifyingHost (rp->convertTo0to1 (v));
        }
    morphPos = t;
}

void HyaloProcessor::copyAtoB()
{
    // copy the slot you are on into the other one and move there, so the copy is what you now hear and edit
    const int other = 1 - abSlot;
    abStore[other] = apvts.copyState();
    abStore[abSlot] = apvts.copyState();
    abProgram[other] = abProgram[abSlot] = currentProgram;
    abThrown[other] = abThrown[abSlot] = thrown;
    abSlot = other;
}

//==============================================================================
// Search
float HyaloProcessor::measureLoudness() { return measure().rms; }

// Roughness after Plomp and Levelt (1965), in Sethares' form: every pair of spectral peaks closer than
// a critical band beats against each other. The test chord is C3, G3, E4 (consonant in itself), so what
// is measured is the roughness the instrument's own partials add.
static float roughnessOf (const std::vector<float>& x, double rate)
{
    const int order = 13, N = 1 << order;
    if ((int) x.size() < N) return 0.0f;
    juce::dsp::FFT fft (order);
    std::vector<float> buf (2 * N, 0.0f);
    for (int i = 0; i < N; ++i) buf[(size_t) i] = x[x.size() - (size_t) N + (size_t) i] * (0.5f - 0.5f * std::cos (6.2831853f * (float) i / (float) N));
    fft.performFrequencyOnlyForwardTransform (buf.data());
    struct Pk { double f, a; };
    std::vector<Pk> peaks;
    for (int i = 2; i < N / 2 - 2; ++i)
        if (buf[(size_t) i] > buf[(size_t) i - 1] && buf[(size_t) i] >= buf[(size_t) i + 1] && buf[(size_t) i] > buf[(size_t) i - 2] && buf[(size_t) i] >= buf[(size_t) i + 2])
            peaks.push_back ({ i * rate / N, (double) buf[(size_t) i] });
    std::sort (peaks.begin(), peaks.end(), [] (const Pk& a, const Pk& b) { return a.a > b.a; });
    if (peaks.size() > 48) peaks.resize (48);
    double r = 0.0, e = 0.0;
    for (size_t i = 0; i < peaks.size(); ++i)
    {
        e += peaks[i].a * peaks[i].a;
        for (size_t j = i + 1; j < peaks.size(); ++j)
        {
            const double fmin = std::min (peaks[i].f, peaks[j].f), df = std::abs (peaks[i].f - peaks[j].f);
            const double sc = 0.24 / (0.0207 * fmin + 18.96);
            r += peaks[i].a * peaks[j].a * (std::exp (-3.5 * sc * df) - std::exp (-5.75 * sc * df));
        }
    }
    return e > 0.0 ? (float) (r / e) : 0.0f;
}

HyaloProcessor::Measure HyaloProcessor::measure()
{
    // The test phrase: a C3-G3-E4 chord held for a second and released, two seconds in all, plus the
    // drone when one is set. Loudness is K-weighted (ITU-R BS.1770: the ear's lift above 1.5 kHz and
    // its loss below 100 Hz) and taken as the mean of the gated integrated loudness and the loudest
    // 400 ms, so plucked sounds that die away and held sounds that swell are judged alike.
    const int rate = 48000, len = rate * 2, holdLen = rate;
    std::vector<float> mono;
    std::vector<std::unique_ptr<FaustBase>> vs;
    std::vector<ZoneUI> uis (4);
    std::vector<float> scale;
    const float droneLvl = eff ("dronelvl");
    const int droneNote = juce::jlimit (12, 96, 12 * (1 + juce::roundToInt (param ("droneoct"))) + juce::roundToInt (param ("dronenote")));
    const int notes[4] = { 48, 55, 64, droneNote };
    for (int i = 0; i < (droneLvl > 0.001f ? 4 : 3); ++i)
    {
        vs.emplace_back (createVoiceDSP());
        vs.back()->buildUserInterface (&uis[(size_t) i]);
        vs.back()->init (rate);
        for (const auto& d : paramDefs())
            if (*d.faustLabel != 0)
                if (auto* z = uis[(size_t) i].get (d.faustLabel)) *z = eff (d.id);
        if (auto* z = uis[(size_t) i].get ("freq")) *z = (float) juce::MidiMessage::getMidiNoteInHertz (notes[i]);
        if (auto* z = uis[(size_t) i].get ("gain")) *z = i == 3 ? 0.7f : 0.75f;
        if (auto* z = uis[(size_t) i].get ("gate")) *z = 1.0f;
        scale.push_back (i == 3 ? droneLvl : 1.0f);
    }
    std::unique_ptr<FaustBase> f (createFxDSP());
    ZoneUI fu; f->buildUserInterface (&fu); f->init (rate);
    for (const auto& d : paramDefs())
        if (*d.faustLabel != 0)
            if (auto* z = fu.get (d.faustLabel)) *z = eff (d.id);
    if (auto* z = fu.get ("Output Trim")) *z = 0.0f;
    std::vector<float> l (256), r (256), ol (256), orr (256), al (256), ar (256);
    // K-weighting at 48 kHz: high shelf, then high pass
    struct Bq { double b0, b1, b2, a1, a2, z1 = 0, z2 = 0; double run (double x) { const double y = b0 * x + z1; z1 = b1 * x - a1 * y + z2; z2 = b2 * x - a2 * y; return y; } };
    Bq k1[2] = { { 1.53512485958697, -2.69169618940638, 1.19839281085285, -1.69065929318241, 0.73248077421585 },
                 { 1.53512485958697, -2.69169618940638, 1.19839281085285, -1.69065929318241, 0.73248077421585 } };
    Bq k2[2] = { { 1.0, -2.0, 1.0, -1.99004745483398, 0.99007225036621 }, { 1.0, -2.0, 1.0, -1.99004745483398, 0.99007225036621 } };
    std::vector<double> power;   // K-weighted power per 100 ms
    double acc = 0.0; int accN = 0;
    for (int pos = 0; pos < len; pos += 256)
    {
        if (pos >= holdLen)
            for (auto& u : uis) if (auto* z = u.get ("gate")) *z = 0.0f;
        if (droneLvl > 0.001f) if (auto* z = uis[3].get ("gate")) *z = 1.0f;
        std::fill (al.begin(), al.end(), 0.0f); std::fill (ar.begin(), ar.end(), 0.0f);
        for (size_t vi = 0; vi < vs.size(); ++vi)
        {
            float* o[2] = { l.data(), r.data() };
            vs[vi]->compute (256, nullptr, o);
            for (int i = 0; i < 256; ++i) { al[(size_t) i] += l[(size_t) i] * scale[vi]; ar[(size_t) i] += r[(size_t) i] * scale[vi]; }
        }
        float* in[2] = { al.data(), ar.data() }; float* out[2] = { ol.data(), orr.data() };
        f->compute (256, in, out);
        for (int i = 0; i < 256; ++i)
        {
            const bool ok = std::isfinite (ol[(size_t) i]) && std::isfinite (orr[(size_t) i]);
            const double xl = ok ? ol[(size_t) i] : 0.0, xr = ok ? orr[(size_t) i] : 0.0;
            mono.push_back ((float) (0.5 * (xl + xr)));
            const double wl = k2[0].run (k1[0].run (xl)), wr = k2[1].run (k1[1].run (xr));
            acc += wl * wl + wr * wr;
            if (++accN == rate / 10) { power.push_back (acc / accN); acc = 0.0; accN = 0; }
        }
    }
    auto lufs = [] (double pw) { return -0.691 + 10.0 * std::log10 (pw + 1.0e-12); };
    double maxMomentary = -120.0;
    std::vector<double> blocks;
    for (size_t b = 0; b + 4 <= power.size(); ++b)
    {
        const double pw = 0.25 * (power[b] + power[b + 1] + power[b + 2] + power[b + 3]);
        blocks.push_back (pw);
        maxMomentary = juce::jmax (maxMomentary, lufs (pw));
    }
    auto gatedMean = [&] (double floorL) { double sm = 0.0; int n = 0; for (auto pw : blocks) if (lufs (pw) > floorL) { sm += pw; ++n; } return n > 0 ? sm / n : 0.0; };
    const double absGated = gatedMean (-70.0);
    const double integrated = lufs (gatedMean (lufs (absGated) - 10.0));
    const double loud = 0.5 * (integrated + maxMomentary);
    return { (float) std::pow (10.0, (loud + 0.691) / 20.0), roughnessOf (mono, rate) };
}

void HyaloProcessor::balanceLoudness()
{
    const float level = measureLoudness();
    const float reference = loudnessReference;
    const float trimDb = level > 1.0e-6f ? juce::jlimit (-24.0f, 18.0f, juce::Decibels::gainToDecibels (reference / level)) : 0.0f;
    if (auto* p = apvts.getParameter ("trim")) p->setValueNotifyingHost (p->convertTo0to1 (trimDb));
}

void HyaloProcessor::randomiseParams (const juce::StringArray& ids, float dist, bool tonal)
{
    static const juce::StringArray layerLevels { "jacklvl", "comblvl", "pipelvl", "sand", "pendamt", "orramt", "echo", "bglvl", "roomtone", "actlvl",
                                                 "dronelvl", "janissary", "pedal" };
    auto setN = [this] (const juce::String& id, float v01) { if (auto* p = apvts.getParameter (id)) p->setValueNotifyingHost (juce::jlimit (0.0f, 1.0f, v01)); };
    auto setV = [this] (const juce::String& id, float v) { if (auto* p = apvts.getParameter (id)) p->setValueNotifyingHost (p->convertTo0to1 (p->getNormalisableRange().snapToLegalValue (v))); };
    auto clampV = [this, &setV] (const char* id, float lo, float hi) { const float v = param (id); if (v < lo || v > hi) setV (id, juce::jlimit (lo, hi, v)); };
    for (const auto& id : ids)
    {
        auto* p = apvts.getParameter (id);
        if (p == nullptr || isLocked (id)) continue;
        float target = throwRng.nextFloat();
        if (layerLevels.contains (id) && throwRng.nextFloat() < 0.6f) target = 0.0f;   // most layers stay off in any one throw
        if (id == "dronelvl") target = throwRng.nextFloat() < 0.5f ? 0.0f : 0.45f + 0.5f * throwRng.nextFloat();
        // bells and added body layers are occasional colours, not the rule
        if (id == "combstyle" || id.startsWith ("lay")) target = throwRng.nextFloat() < 0.85f ? 0.0f : throwRng.nextFloat();
        static const juce::StringArray colours { "lift", "warmup", "shell", "water", "irreg", "lute", "pipespeech", "bellows", "sympathy", "keyspread", "eqloud", "excite" };
        if (colours.contains (id)) target = throwRng.nextFloat() < 0.75f ? 0.0f : throwRng.nextFloat();
        if (id == "reedstop") target = throwRng.nextFloat() < 0.6f ? 0.0f : 0.5f * (float) (1 + throwRng.nextInt (2));   // normalised: 0.5 clarinet, 1 oboe
        if (id == "barrels" || id == "arkon") target = throwRng.nextFloat() < 0.25f ? 1.0f : 0.0f;
        setN (id, p->getValue() + dist * (target - p->getValue()));
    }
    // limits that keep every throw stable
    if (param ("pressure") > 0.85f && param ("grit") > 0.8f) clampV ("resonance", 0.0f, 0.9f);
    clampV ("resonance", 0.0f, 0.96f);
    if (! tonal) return;
    // Consonant throws: whole-number overtones, the inharmonic settings kept low, glass and reed
    // favoured over the Bessel-tuned mercury, and no meantone wolf.
    auto inIds = [&ids] (const char* id) { return ids.contains (id); };
    if (inIds ("swell"))     { static const int h[6] = { 2, 3, 4, 5, 6, 8 }; setV ("swell", (float) h[throwRng.nextInt (6)]); }
    if (inIds ("chladni"))   clampV ("chladni", 0.0f, 0.25f);
    if (inIds ("grit"))      clampV ("grit", 0.0f, 0.5f);
    if (inIds ("bray"))      clampV ("bray", 0.0f, 0.35f);
    if (inIds ("third"))     clampV ("third", 0.0f, 0.35f);
    if (inIds ("resonance")) clampV ("resonance", 0.0f, 0.85f);
    if (inIds ("pendamt"))   clampV ("pendamt", 0.0f, 0.3f);
    if (inIds ("temper") && (juce::roundToInt (param ("temper")) == 3 || juce::roundToInt (param ("temper")) == 6))   // meantone and Pythagorean have wolves
    { static const int t[5] = { 0, 1, 2, 4, 5 }; setV ("temper", (float) t[throwRng.nextInt (5)]); }
    if (inIds ("shell"))     clampV ("shell", 0.0f, 0.2f);
    if (inIds ("morph"))     { const float m = param ("morph"); if (m > 0.4f && m < 1.6f) setV ("morph", throwRng.nextBool() ? 0.4f * throwRng.nextFloat() : 2.6f + 0.4f * throwRng.nextFloat()); }
    if (inIds ("dronenote")) setV ("dronenote", param ("homekey"));
    if (inIds ("tinehard"))  clampV ("tinehard", 0.0f, 0.7f);
}


juce::StringArray HyaloProcessor::folderNames() { return { "Vitra", "Metalla", "Ligna", "Lapides", "Automata", "Extrema", "Machina" }; }

// a Latin name for a saved throw, from things the instruments were made of and moved by
juce::String HyaloProcessor::latinName()
{
    static const char* words[] = { "Aurora", "Vesper", "Nebula", "Favonius", "Zephyrus", "Boreas", "Ventus", "Pluvia", "Ros", "Glacies",
                                   "Lumen", "Umbra", "Sonus", "Murmur", "Susurrus", "Fragor", "Tinnitus", "Clangor", "Cantus", "Carmen",
                                   "Modus", "Numerus", "Tempus", "Hora", "Saeculum", "Orbita", "Axis", "Cardo", "Clavis", "Lamina",
                                   "Filum", "Fistula", "Lingua", "Labrum", "Margo", "Ora", "Unda", "Fluctus", "Gurges", "Fons",
                                   "Silva", "Ramus", "Cortex", "Radix", "Semen", "Flos", "Folium", "Spina", "Vitis", "Uva" };
    juce::String n;
    for (int tries = 0; tries < 50; ++tries)
    {
        n = words[throwRng.nextInt ((int) (sizeof (words) / sizeof (words[0])))];
        bool used = false;
        for (int i = 0; i < getNumPrograms(); ++i) if (getProgramName (i) == n) used = true;
        if (! used) break;
    }
    return n;
}

void HyaloProcessor::throwState()
{
    if (throwFolder > 0)
    {
        // start from a preset of the chosen folder, then throw from there at half the reach
        juce::Array<int> inFolder;
        for (int i = 0; i < (int) presets().size(); ++i) if (getProgramFolder (i) == folderNames()[throwFolder - 1]) inFolder.add (i);
        if (! inFolder.isEmpty())
        {
            const int pick = inFolder[throwRng.nextInt (inFolder.size())];
            auto set = [this] (const char* id, float v) { if (! isLocked (id)) if (auto* p = apvts.getParameter (id)) p->setValueNotifyingHost (p->convertTo0to1 (v)); };
            static const juce::StringArray own { "master", "mwidth", "mdepth", "voices", "mpe", "latch", "oversample", "exttune", "seedlock", "idle", "searchdist", "keeproom", "keepstops", "keeptuning" };
            for (const auto& kv : presetBase()) if (! own.contains (kv.first)) set (kv.first, kv.second);
            for (const auto& kv : presets()[(size_t) pick].values) if (! own.contains (kv.first)) set (kv.first, kv.second);
        }
    }
    // Repeatable throws: the same sequence of throws after every load, each from its number
    if (param ("seedlock") > 0.5f) throwRng.setSeed ((juce::int64) 1650 * 7919 + throwCount + 1);
    // Move every sound parameter part of the way (Search distance) towards a fresh random value.
    // Seven throws in ten are consonant ones: constrained as above, then rendered and
    // its roughness measured; up to five tries, the smoothest kept. Then the loudness is evened out.
    thrown = ++throwCount;
    const float dist = param ("searchdist");
    const bool keepRoom = param ("keeproom") > 0.5f, keepStops = param ("keepstops") > 0.5f, keepTuning = param ("keeptuning") > 0.5f;
    if (history.empty()) history.push_back ({ apvts.copyState(), param ("morph") / 3.0f, juce::jlimit (0.0f, 1.0f, 0.5f * (param ("grit") + param ("pressure"))) });

    static const juce::StringArray fixed { "master", "mwidth", "mdepth", "voices", "mpe", "latch", "oversample", "exttune", "seedlock", "tpm", "pendsync", "orrsync", "grainsync", "level", "trim", "searchdist", "keeproom", "keepstops", "keeptuning", "freeze", "strict", "figures", "sing", "idle", "janmode" };
    static const juce::StringArray room  { "space", "revmix", "revdecay", "echo", "echotype", "echotime", "roomtone" };
    static const juce::StringArray stops { "glasslvl", "jacklvl", "pluckpos", "quill", "buff", "choirs", "comblvl", "tinehard", "tinedecay",
                                           "pipelvl", "pipereg", "pipeflue", "chiff", "pedal", "actlvl", "acttype", "actvar", "bglvl", "pedalnoise", "janissary" };
    static const juce::StringArray tuning { "temper", "homekey" };
    juce::StringArray ids;
    for (const auto& d : paramDefs())
    {
        const juce::String id (d.id);
        if (fixed.contains (id) || id.endsWith ("on") || (keepRoom && room.contains (id)) || (keepStops && stops.contains (id)) || (keepTuning && tuning.contains (id)))
            continue;
        ids.add (id);
    }
    const bool tonal = throwRng.nextFloat() < 0.7f;   // seven throws in ten are consonant
    const auto start = apvts.copyState();
    juce::ValueTree best; float bestR = 1.0e9f;
    for (int attempt = 0; attempt < (tonal ? 5 : 1); ++attempt)
    {
        if (attempt > 0) apvts.replaceState (start.createCopy());
        randomiseParams (ids, dist, tonal);
        // a throw always leaves a sounding body: judged by what is heard, so a section switched off counts as silent
        if (eff ("glasslvl") < 0.2f && eff ("jacklvl") < 0.2f && eff ("comblvl") < 0.2f && eff ("pipelvl") < 0.2f)
        {
            if (auto* p = apvts.getParameter ("railon"))   p->setValueNotifyingHost (1.0f);
            if (auto* p = apvts.getParameter ("glasslvl")) p->setValueNotifyingHost (0.8f);
        }
        if (! tonal) { best = apvts.copyState(); break; }
        const float r = measure().roughness;
        if (r < bestR) { bestR = r; best = apvts.copyState(); }
        if (r < 0.12f) break;
    }
    apvts.replaceState (best.createCopy());
    balanceLoudness();

    history.push_back ({ apvts.copyState(), param ("morph") / 3.0f, juce::jlimit (0.0f, 1.0f, 0.5f * (param ("grit") + param ("pressure"))) });
    if (history.size() > 16) history.erase (history.begin());
    historyPos = (int) history.size() - 1;
}

// The dice on one section: only that section's settings move, at full distance. Seven in ten are
// consonant, the smoothest of three kept. The section is switched on and its own level kept audible,
// then the whole is evened out in loudness.
void HyaloProcessor::randomiseSection (const juce::StringArray& ids, const char* switchId)
{
    static const juce::StringArray never { "glassw", "glassd", "jackw", "jackd", "combw", "combd", "pipew", "piped", "master", "mwidth", "mdepth", "voices", "mpe", "latch", "oversample", "exttune", "seedlock", "tpm", "pendsync", "orrsync", "grainsync", "level", "trim", "searchdist", "keeproom", "keepstops", "keeptuning", "figures", "sing", "idle", "janmode" };
    static const juce::StringArray levels { "glasslvl", "jacklvl", "comblvl", "pipelvl", "sand", "pendamt", "orramt", "actlvl", "dronelvl" };
    juce::StringArray use;
    for (const auto& id : ids) if (! never.contains (id) && ! id.endsWith ("on")) use.add (id);
    if (use.isEmpty()) return;
    auto setV = [this] (const juce::String& id, float v) { if (auto* p = apvts.getParameter (id)) p->setValueNotifyingHost (p->convertTo0to1 (v)); };
    if (switchId != nullptr) setV (switchId, 1.0f);
    const bool tonal = throwRng.nextFloat() < 0.7f;
    const auto start = apvts.copyState();
    juce::ValueTree best; float bestR = 1.0e9f;
    for (int attempt = 0; attempt < (tonal ? 3 : 1); ++attempt)
    {
        if (attempt > 0) apvts.replaceState (start.createCopy());
        randomiseParams (use, 1.0f, tonal);
        for (const auto& id : use)
            if (levels.contains (id) && param (id.toRawUTF8()) < 0.25f) setV (id, 0.35f + 0.5f * throwRng.nextFloat());
        if (! tonal) { best = apvts.copyState(); break; }
        const float r = measure().roughness;
        if (r < bestR) { bestR = r; best = apvts.copyState(); }
        if (r < 0.12f) break;
    }
    apvts.replaceState (best.createCopy());
    loadMechanismState();
    balanceLoudness();
}

// Load only the given settings from a preset (a section taken from another sound)
void HyaloProcessor::loadSectionFrom (int program, const juce::StringArray& ids)
{
    std::map<juce::String, float> vals;
    const int nf = (int) presets().size();
    if (juce::isPositiveAndBelow (program, nf))
    {
        for (const auto& kv : presetBase()) vals[kv.first] = kv.second;
        for (const auto& kv : presets()[(size_t) program].values) vals[kv.first] = kv.second;
    }
    else if (juce::isPositiveAndBelow (program - nf, (int) userPresets().size()))
    {
        if (auto xml = juce::XmlDocument::parse (userPresets()[(size_t) (program - nf)].file))
            for (auto* e : xml->getChildIterator())
                if (e->hasAttribute ("id")) vals[e->getStringAttribute ("id")] = (float) e->getDoubleAttribute ("value");
    }
    for (const auto& id : ids)
    {
        auto* p = apvts.getParameter (id);
        if (p == nullptr) continue;
        const auto it = vals.find (id);
        const float v = it != vals.end() ? it->second : p->convertFrom0to1 (p->getDefaultValue());
        p->setValueNotifyingHost (p->convertTo0to1 (v));
    }
    balanceLoudness();
}

void HyaloProcessor::recallThrow (int index)
{
    if (! juce::isPositiveAndBelow (index, (int) history.size())) return;
    const float dist = param ("searchdist");
    const bool kr = param ("keeproom") > 0.5f, ks = param ("keepstops") > 0.5f, kt = param ("keeptuning") > 0.5f;
    apvts.replaceState (history[(size_t) index].state.createCopy());
    // the search settings are yours, not part of any throw
    auto set = [this] (const char* id, float v) { if (auto* p = apvts.getParameter (id)) p->setValueNotifyingHost (p->convertTo0to1 (v)); };
    set ("searchdist", dist); set ("keeproom", kr ? 1.0f : 0.0f); set ("keepstops", ks ? 1.0f : 0.0f); set ("keeptuning", kt ? 1.0f : 0.0f);
    historyPos = index;
}

//==============================================================================
// Section switches: a section that is off sends its levels to zero.
static const std::vector<std::pair<const char*, std::vector<const char*>>>& switches()
{
    static const std::vector<std::pair<const char*, std::vector<const char*>>> t = {
        { "railon",  { "glasslvl" } },                    { "spinon",  { "drift", "overlvl", "third" } },
        { "caseon",  { "case", "bray" } },                { "jackon",  { "jacklvl" } },
        { "combon",  { "comblvl", "combstyle" } },                     { "panon",   { "pipelvl", "pedal", "janissary" } },
        { "acton",   { "actlvl", "bglvl", "pedalnoise" } }, { "roomon", { "revmix", "echo" } },
        { "sandon",  { "sand" } },                        { "pendon",  { "pendamt" } },
        { "orron",   { "orramt" } },                      { "droneon", { "dronelvl", "roomtone" } } };
    return t;
}

const char* HyaloProcessor::switchFor (const juce::String& id)
{
    for (auto& sw : switches())
        for (auto* p : sw.second)
            if (id == p) return sw.first;
    return nullptr;
}

float HyaloProcessor::eff (const char* id) const
{
    if (auto* sw = switchFor (id))
        if (apvts.getRawParameterValue (sw)->load() < 0.5f) return 0.0f;
    return param (id);
}

//==============================================================================
// Mechanisms: barrels, dice, ark
mech::Pins HyaloProcessor::getPins() const
{
    mech::Pins p {};
    for (size_t i = 0; i < p.size(); ++i) p[i] = pins[i].load();
    return p;
}

static juce::String pinsToString (const mech::Pins& p)
{
    juce::String s;
    for (auto b : p) s += juce::String::toHexString ((int) b).paddedLeft ('0', 2);
    return s;
}

void HyaloProcessor::togglePin (int state, int row)
{
    if (! juce::isPositiveAndBelow (state, 16) || ! juce::isPositiveAndBelow (row, (int) mech::numRows)) return;
    pins[(size_t) state].store ((uint8_t) (pins[(size_t) state].load() ^ (1u << row)));
    apvts.state.setProperty ("pins", pinsToString (getPins()), nullptr);
}

void HyaloProcessor::repinInterior()
{
    auto p = getPins();
    juce::Random r;
    mech::repin (p, r);
    for (size_t i = 0; i < p.size(); ++i) pins[i].store (p[i]);
    apvts.state.setProperty ("pins", pinsToString (p), nullptr);
}

void HyaloProcessor::setArkText (const juce::String& t)
{
    apvts.state.setProperty ("arktext", t, nullptr);
    auto syl = mech::scan (t, param ("strict") > 0.5f);
    juce::Random tableRng ((juce::int64) t.hashCode64());   // the same text, the same setting
    mech::setFromTables (syl, tableRng);
    {
        const juce::SpinLock::ScopedLockType lock (arkLock);
        arkSyl = std::move (syl);
    }
    arkVersion.fetch_add (1);
}

void HyaloProcessor::loadMechanismState()
{
    const auto hex = apvts.state.getProperty ("pins").toString();
    if (hex.length() == 32)
        for (int i = 0; i < 16; ++i)
            pins[(size_t) i].store ((uint8_t) hex.substring (i * 2, i * 2 + 2).getHexValue32());
    setArkText (getArkText());
}

// one die, its faces weighted by Dice weight: above 0 the middle faces (sums near 7, the home states),
// below 0 the outer faces (the rare sums and far states)
int HyaloProcessor::rollDie()
{
    const float b = param ("dicebias");
    float w[6], total = 0.0f;
    for (int k = 0; k < 6; ++k) { w[k] = std::exp (2.0f * b * (1.0f - std::abs ((float) k - 2.5f) / 2.5f)); total += w[k]; }
    float x = rng.nextFloat() * total;
    for (int k = 0; k < 6; ++k) { if (x < w[k]) return k + 1; x -= w[k]; }
    return 6;
}

void HyaloProcessor::stepBarrels (long step)
{
    const bool dice = juce::roundToInt (param ("seqmode")) == 1;
    const bool cadence = (step % 8) == 7;   // fixed cadence slot, as in the dice games
    if (dice)
    {
        const int sum = rollDie() + rollDie();
        uiDice.store (sum);
        curState = cadence ? 15 : mech::diceState (sum);
    }
    else
    {
        const int b = (int) (step % 2);   // the two barrels alternate, as on Winkel's Componium
        shiftHit = 1.0f;                   // the mechanism changing over, heard if Shift is up
        if (cadence) varIdx[b] = 7;
        else if (rng.nextFloat() < param ("chance")) varIdx[b] = rng.nextInt (7);   // the roulette shifts the idle barrel
        else varIdx[b] = (varIdx[b] + 1) % 7;
        curState = b * 8 + varIdx[b];
    }
    uiState.store (curState);
}

void HyaloProcessor::advanceMechanisms (int n)
{
    const double dppq = (double) n / sr * hostBpm / 60.0;
    if (! hostPlaying) ppq += dppq;
    const double barLen = (double) tsNum * 4.0 / (double) tsDen;
    const long bar = (long) std::floor (ppq / barLen);
    uiBarPhase.store ((float) (ppq / barLen - (double) bar));
    uiPpq.store (ppq);
    uiBpm.store (hostBpm);

    for (auto& t : modTarget) t = 0.0f;
    for (auto& b : modBy) b = 0;
    modSeen = modTarget;
    auto credit = [this] (int bit) { for (size_t m = 0; m < modTarget.size(); ++m) if (modTarget[m] != modSeen[m]) modBy[m] |= bit; modSeen = modTarget; };

    if (param ("barrels") > 0.5f)
    {
        const int every = juce::jmax (1, juce::roundToInt (param ("every")));
        long step = bar >= 0 ? bar / every : 0;
        // Speed: turns of the barrel a minute, eight steps a turn, instead of following the bars
        if (const float tpm = param ("tpm"); tpm > 0.05f)
        {
            barrelClock += (double) n / sr;
            step = (long) std::floor (barrelClock * tpm / 60.0 * 8.0);
        }
        if (step != lastStep) { lastStep = step; stepBarrels (step); }

        const float depth = param ("bdepth");
        const uint8_t mask = pins[(size_t) curState].load();
        for (int r = 0; r < mech::numRows; ++r)
            if (mask & (1u << r)) modTarget[(size_t) r] = depth * mech::rowLift (r);

        const auto partials = mech::swellPartials (juce::roundToInt (param ("gradus")));
        const int ratio = partials[(size_t) curState % partials.size()];
        uiSwell.store (ratio);
        modTarget[mSwell] = (float) ratio - std::round (param ("swell"));
        credit (1);
    }
    else
        lastStep = -1;

    // Double pendulum (Daniel Bernoulli, 1730s): two arms, the lower one chaotic. Integrated with RK4
    // at control rate; its angles steer pressure, grit, material and moisture.
    if (eff ("pendamt") > 0.001f)
    {
        const float swing = param ("pendswing");
        if (std::abs (swing - lastSwing) > 0.02f) { pend[0] = swing * 2.6; pend[1] = swing * 3.0; pend[2] = pend[3] = 0.0; lastSwing = swing; }
        // Sync: the pendulum's time runs at one unit per note value of the host's tempo instead of its own rate
        static const double pendBars[7] = { 0, 0.25, 0.5, 1, 2, 4, 8 };
        const int ps = juce::jlimit (0, 6, juce::roundToInt (param ("pendsync")));
        const double rate = ps == 0 ? param ("pendrate") : 4.0 / (pendBars[ps] * barLen * 60.0 / hostBpm);
        const double l2 = param ("pendlen"), g = 9.81, dtTotal = (double) n / sr * rate * 2.0;
        auto deriv = [l2, g] (const double* y, double* d)
        {
            const double t1 = y[0], t2 = y[1], w1 = y[2], w2 = y[3], del = t1 - t2;
            const double den = 3.0 - std::cos (2.0 * del);   // equal masses, l1 = 1
            d[0] = w1; d[1] = w2;
            d[2] = (-g * 3.0 * std::sin (t1) - g * std::sin (t1 - 2.0 * t2) - 2.0 * std::sin (del) * (w2 * w2 * l2 + w1 * w1 * std::cos (del))) / den;
            d[3] = 2.0 * std::sin (del) * (w1 * w1 * 2.0 + g * 2.0 * std::cos (t1) + w2 * w2 * l2 * std::cos (del)) / (l2 * den);
        };
        const int steps = 4;
        const double h = dtTotal / steps;
        for (int st = 0; st < steps; ++st)
        {
            double k1[4], k2[4], k3[4], k4[4], tmp[4];
            deriv (pend, k1);
            for (int i = 0; i < 4; ++i) tmp[i] = pend[i] + 0.5 * h * k1[i];
            deriv (tmp, k2);
            for (int i = 0; i < 4; ++i) tmp[i] = pend[i] + 0.5 * h * k2[i];
            deriv (tmp, k3);
            for (int i = 0; i < 4; ++i) tmp[i] = pend[i] + h * k3[i];
            deriv (tmp, k4);
            for (int i = 0; i < 4; ++i) pend[i] += h / 6.0 * (k1[i] + 2 * k2[i] + 2 * k3[i] + k4[i]);
        }
        for (int i = 2; i < 4; ++i) pend[i] = juce::jlimit (-40.0, 40.0, pend[i]);
        const float a = eff ("pendamt");
        modTarget[mech::rPressure] += a * 0.25f * (float) std::sin (pend[0]);
        modTarget[mech::rGrit]     += a * 0.3f * (float) (0.5 - 0.5 * std::cos (pend[1]));
        modTarget[mech::rMorph]    += a * 0.9f * (float) std::sin (pend[1]);
        modTarget[mech::rMoisture] += a * 0.3f * (float) std::sin (pend[0] - pend[1]);
        if (a > 0.001f) credit (2);
        uiPend[0].store ((float) pend[0]); uiPend[1].store ((float) pend[1]);
    }

    // Orrery: Mercury, Venus, Earth and Mars at their sidereal periods (0.2408, 0.6152, 1, 1.8809 years)
    if (eff ("orramt") > 0.001f)
    {
        static const double periods[4] = { 0.2408, 0.6152, 1.0, 1.8809 };
        static const double orrBars[7] = { 0, 1, 2, 4, 8, 16, 32 };
        const int os_ = juce::jlimit (0, 6, juce::roundToInt (param ("orrsync")));
        const double yearSecs = os_ == 0 ? (double) juce::jmax (0.5f, param ("orryear")) : orrBars[os_] * barLen * 60.0 / hostBpm;
        const double dYear = (double) n / sr / yearSecs;
        for (int i = 0; i < 4; ++i) { orbit[i] = std::fmod (orbit[i] + dYear / periods[i], 1.0); uiOrbit[i].store ((float) orbit[i]); }
        const float a = eff ("orramt"), tp = juce::MathConstants<float>::twoPi;
        const float s0 = std::sin (tp * (float) orbit[0]), s1 = std::sin (tp * (float) orbit[1]), s2 = std::sin (tp * (float) orbit[2]), s3 = std::sin (tp * (float) orbit[3]);
        switch (juce::jlimit (0, 2, juce::roundToInt (param ("orrmoves"))))
        {
            case 1:   // Touch: the finger
                modTarget[mech::rPressure] += a * 0.2f * s0; modTarget[mech::rMoisture] += a * 0.25f * s1;
                modTarget[mech::rSpeed] += a * 0.3f * s2;    modTarget[mech::rBray] += a * 0.25f * (0.5f + 0.5f * s3); break;
            case 2:   // Body: the sounding body
                modTarget[mech::rMorph] += a * 0.8f * s0;    modTarget[mech::rGrit] += a * 0.25f * (0.5f + 0.5f * s1);
                modTarget[mech::rChladni] += a * 0.3f * (0.5f + 0.5f * s2); modTarget[mVowel] += a * 0.8f * s3; break;
            default:  // Sound: plate, vowel, resonance, overtone
                modTarget[mech::rChladni] += a * 0.4f * (0.5f + 0.5f * s0); modTarget[mVowel] += a * 0.8f * s1;
                modTarget[mech::rResonance] += a * 0.12f * s2; modTarget[mSwell] += a * 1.5f * s3; break;
        }
        if (a > 0.001f) credit (4);
    }

    playFigures();
    playWurfel();
    singArk();
    janissary();

    // per-chunk glide towards the barrel state
    const float k = 1.0f - std::exp (-(float) n / (float) (sr * 0.12));
    // Franklin turned the spindle with a treadle and a mahogany flywheel weighted with lead: each stroke
    // of the foot speeds the bowls, the flywheel carries them between strokes. About 50 strokes a minute.
    if (const float tr = param ("treadle"); tr > 0.001f)
    {
        treadlePhase = std::fmod (treadlePhase + (double) n / sr * 0.85, 1.0);
        const float ph = (float) treadlePhase;
        const float push = std::pow (std::max (0.0f, std::sin (juce::MathConstants<float>::twoPi * ph)), 3.0f);
        flywheel += (push - flywheel) * (float) n / (float) sr * 2.5f;
        modTarget[mech::rSpeed] += tr * (0.6f * flywheel - 0.2f);
        modTarget[mech::rPressure] += tr * 0.08f * push;
        credit (8);
    }
    for (int m = 0; m < numMods; ++m) { modNow[(size_t) m] += (modTarget[(size_t) m] - modNow[(size_t) m]) * k; uiMod[(size_t) m].store (modNow[(size_t) m]); uiModBy[(size_t) m].store (modBy[(size_t) m]); }

    // the ark adds the syllable rhythm on top, without the glide
    uiSyllable.store (-1);
    if (param ("arkon") > 0.5f)
    {
        if (arkVersionAudio != arkVersion.load())
        {
            const juce::SpinLock::ScopedTryLockType lock (arkLock);
            if (lock.isLocked()) { arkSylAudio = arkSyl; arkVersionAudio = arkVersion.load(); }
        }
        if (! arkSylAudio.empty())
        {
            static const double units[3] = { 1.0, 0.5, 0.25 };
            const double u = units[juce::jlimit (0, 2, juce::roundToInt (param ("syllable")))];
            const bool tables = param ("arktable") > 0.5f;
            auto durOf = [u, tables] (const mech::Syllable& sy) { return tables && sy.minims > 0.0f ? (double) sy.minims * u : (sy.longQ ? 2.0 * u : u); };
            double total = 0.0;
            for (auto& sy : arkSylAudio) total += durOf (sy);
            double t = std::fmod (juce::jmax (0.0, ppq), total), acc = 0.0;
            for (size_t i = 0; i < arkSylAudio.size(); ++i)
            {
                const double d = durOf (arkSylAudio[i]);
                if (t < acc + d)
                {
                    const float ph = (float) ((t - acc) / d), depth = param ("arkdepth");
                    const float press = arkSylAudio[i].longQ ? 0.22f * (1.0f - 0.25f * ph) : 0.18f * std::exp (-5.0f * ph) - 0.08f;
                    modNow[mech::rPressure] += depth * (press + (ph < 0.08f ? 0.1f : 0.0f));
                    modNow[mVowel] = depth * arkSylAudio[i].vowel;
                    // Kircher's stylus floridus: a long syllable broken into four running notes, each
                    // re-articulated, the vowel turning towards the next syllable's (a melisma)
                    if (param ("florid") > 0.5f && arkSylAudio[i].longQ)
                    {
                        const float sub = std::fmod (ph * 4.0f, 1.0f);
                        const int k = (int) (ph * 4.0f);
                        modNow[mech::rPressure] += depth * 0.12f * std::exp (-8.0f * sub);
                        const float nextV = arkSylAudio[(i + 1) % arkSylAudio.size()].vowel;
                        modNow[mVowel] = depth * ((k % 2 == 1) ? 0.5f * (arkSylAudio[i].vowel + nextV) : arkSylAudio[i].vowel);
                    }
                    uiSyllable.store ((int) i);
                    break;
                }
                acc += d;
            }
        }
    }
}

//==============================================================================
// Componium and dice game as music: each barrel state (or dice throw) carries a figure that the barrels
// play on the keys you hold, sixteenth by sixteenth. Characters: '.' rest, '-' hold, 0-3 chord tone,
// a-d chord tone an octave up, A-D an octave down. State 7 and 15 are the cadences.
static const char* figureTable[16] = {
    "0---1---2---1---", "0.2.1.2.0.2.1.2.", "01210121a-2-1-0-", "0-a-2-a-1-a-2-a-",
    "A-0-1-2-3-2-1-0-", "0..1..2..a..2.1.", "aa22110022110022", "0-2-b-2-0-2-b-2-",
    "a2a1a0a2b2b1b0b2", "0.0.2.2.1.1.a.a.", "D-C-B-A-0-1-2-3-", "0--2--1--a--2--1",
    "02a202a2b1b1b1b1", "0-------a-------", "3210321032103210", "0---------------" };
// cadence figures for states 7 and 15 are the plainest: the chord, then a held bass
static const int figureFor[16] = { 0, 1, 2, 3, 4, 5, 6, 13, 8, 9, 10, 11, 12, 14, 7, 15 };

const char* HyaloProcessor::figureForState (int state) { return figureTable[figureFor[juce::jlimit (0, 15, state)]]; }

void HyaloProcessor::playFigures()
{
    const bool on = param ("figures") > 0.5f;
    const long step = (long) std::floor (ppq * 4.0);
    if (! on || heldKeys.isEmpty())
    {
        if (figNote >= 0) { noteOff (figNote, 1, 1); figNote = -1; }
        lastFigStep = step;
        return;
    }
    if (step == lastFigStep) return;
    lastFigStep = step;
    const int state = param ("barrels") > 0.5f ? curState : 0;
    const juce::String fig (figureTable[figureFor[juce::jlimit (0, 15, state)]]);
    const auto c = fig[(int) (step % 16)];
    if (c == '-') return;
    if (figNote >= 0) { noteOff (figNote, 1, 1); figNote = -1; }
    if (c == '.') return;
    auto keys = heldKeys; keys.sort();
    int idx = 0, oct = 0;
    if (c >= '0' && c <= '3') idx = c - '0';
    else if (c >= 'a' && c <= 'd') { idx = c - 'a'; oct = 12; }
    else if (c >= 'A' && c <= 'D') { idx = c - 'A'; oct = -12; }
    const int note = juce::jlimit (0, 127, keys[idx % keys.size()] + oct + 12 * (idx / keys.size()));
    noteSource = 1; noteOn (note, heldVel * ((step % 4) == 0 ? 1.0f : 0.8f)); noteSource = 0;
    figNote = note;
    captureNote (note, 1);
}

// Musikalisches Wuerfelspiel (Simrock, Bonn): sixteen bars of 3/8, each chosen from the table by two dice,
// the 176 measures played on the instrument, transposed to the lowest key held (C is the home of the table).
void HyaloProcessor::playWurfel()
{
    const bool on = param ("barrels") > 0.5f && juce::roundToInt (param ("seqmode")) == 2 && ! heldKeys.isEmpty();
    const long six = (long) std::floor (ppq * 4.0);   // sixteenths: a 3/8 bar is six of them
    auto stopAll = [this] { for (auto& a : wurfelOn) noteOff (a.first, 1, 3); wurfelOn.clear(); };
    if (! on) { stopAll(); lastSix = six; return; }
    if (six == lastSix) return;
    lastSix = six;
    for (size_t k = 0; k < wurfelOn.size();)
        if (wurfelOn[k].second <= six) { noteOff (wurfelOn[k].first, 1, 3); wurfelOn.erase (wurfelOn.begin() + (long) k); } else ++k;
    const long barAll = six / 6, pos = six % 6;
    const int bar = (int) (barAll % 16);
    if (pos == 0 && (bar == 0 || wurfelBars[0] == 0))
        for (int b = 0; b < 16; ++b) { const int sum = rollDie() + rollDie(); wurfelSums[b] = sum; wurfelBars[b] = wurfel::table[sum - 2][b]; }
    const int measure = wurfelBars[bar];
    for (int b = 0; b < 16; ++b) uiWurfel[(size_t) b].store (wurfelBars[b]);
    uiWurfelBar.store (bar);
    uiDice.store (wurfelSums[bar]);
    uiMeasure.store (measure);
    int lo = 127; for (int k : heldKeys) lo = juce::jmin (lo, k);
    int t = (lo % 12 + 12) % 12; if (t > 6) t -= 12;   // nearest transposition of C
    for (int e = wurfel::measureStart[measure - 1]; e < wurfel::measureStart[measure]; ++e)
    {
        const auto& ev = wurfel::events[e];
        if (ev.start != pos) continue;
        const int note = juce::jlimit (0, 127, (int) ev.note + t);
        noteSource = 3; noteOn (note, heldVel * (pos == 0 ? 0.95f : 0.8f)); noteSource = 0;
        wurfelOn.push_back ({ note, six + juce::jmax (1, (int) ev.len) });
        captureNote (note, 3);
    }
}

// The notes the mechanisms play, kept for dragging into the host as MIDI: the last 64 bars or so
void HyaloProcessor::captureNote (int note, int source)
{
    const juce::SpinLock::ScopedTryLockType lock (captureLock);
    if (! lock.isLocked()) return;
    captured.push_back ({ ppq, note, source });
    if (captured.size() > 4000) captured.erase (captured.begin(), captured.begin() + 1000);
}

juce::File HyaloProcessor::writeCapturedMidi (double bars)
{
    std::vector<Captured> copy;
    { const juce::SpinLock::ScopedLockType lock (captureLock); copy = captured; }
    const double barLen = (double) tsNum * 4.0 / (double) tsDen, from = ppq - bars * barLen;
    juce::MidiMessageSequence seq;
    const int tpq = 960;
    for (auto& c : copy)
    {
        if (c.ppq < from) continue;
        const double t = (c.ppq - from) * tpq;
        seq.addEvent (juce::MidiMessage::noteOn (1, c.note, (juce::uint8) 96), t);
        seq.addEvent (juce::MidiMessage::noteOff (1, c.note), t + tpq * 0.45);
    }
    seq.updateMatchedPairs();
    juce::MidiFile mf;
    mf.setTicksPerQuarterNote (tpq);
    mf.addTrack (seq);
    auto f = juce::File::getSpecialLocation (juce::File::tempDirectory).getChildFile ("Tympanum mechanisms.mid");
    f.deleteFile();
    if (auto out = f.createOutputStream()) mf.writeTo (*out);
    return f;
}

// The Ark sings: each syllable of the text becomes a note. Pitches walk number columns in the manner of
// Kircher's pinakes (scale degrees 1-8, not transcriptions of his tables) in the home key; long syllables
// get long notes. Held keys keep sounding underneath.
bool HyaloProcessor::keysActive() const
{
    return ! physicalKeys.isEmpty() || (param ("latch") > 0.5f && ! heldKeys.isEmpty());
}

bool HyaloProcessor::keysActiveUi() const
{
    return uiKeysHeld.load() || (param ("latch") > 0.5f && uiLatched.load());
}

void HyaloProcessor::singArk()
{
    const int syl = uiSyllable.load();
    if (param ("sing") < 0.5f || param ("arkon") < 0.5f || syl < 0 || ! keysActive())   // the Ark sings only while keys are held
    {
        if (sungNote >= 0) { noteOff (sungNote, 1, 2); sungNote = -1; }
        lastSyl = -1;
        return;
    }
    if (syl == lastSyl) return;
    lastSyl = syl;
    static const int columns[6][8] = { { 5, 5, 6, 5, 4, 3, 2, 1 }, { 3, 4, 5, 5, 6, 5, 4, 3 }, { 1, 3, 5, 8, 7, 5, 6, 5 },
                                       { 8, 7, 6, 5, 4, 5, 3, 2 }, { 5, 6, 7, 8, 6, 5, 4, 5 }, { 3, 2, 1, 2, 3, 4, 2, 1 } };
    static const int major[8] = { 0, 2, 4, 5, 7, 9, 11, 12 };
    const int line = (syl / 8) % 6, deg = columns[line][syl % 8] - 1;
    const int tonic = 60 + juce::roundToInt (param ("homekey"));
    if (sungNote >= 0) noteOff (sungNote, 1, 2);
    for (int& q : sungParts) if (q >= 0) { noteOff (q, 1, 2); q = -1; }
    bool longQ = false, stressed = false;
    const mech::Syllable* sy = nullptr;
    if (juce::isPositiveAndBelow (syl, (int) arkSylAudio.size())) { sy = &arkSylAudio[(size_t) syl]; longQ = sy->longQ; stressed = sy->stressed; }
    const float vel = (longQ ? 0.85f : 0.65f) * (stressed ? 1.0f : 0.88f);
    noteSource = 2;
    if (param ("arktable") > 0.5f && sy != nullptr && sy->minims > 0.0f)
    {
        // Kircher's tables: cantus, altus, tenor, bassus; Voice "Four parts" sings them all
        auto degreeNote = [&] (int d, int base) { const int dd = juce::jlimit (1, 15, d) - 1; return base + 12 * (dd / 7) + major[dd % 7]; };
        static const int bases[4] = { 12, 0, -5, -12 };
        sungNote = degreeNote (sy->degree[0], tonic + bases[0] - 12);
        noteOn (sungNote, vel);
        if (juce::roundToInt (param ("sing")) == 2)
            for (int v = 1; v < 4; ++v) { sungParts[v - 1] = degreeNote (sy->degree[v], tonic + bases[v] - 12 + (v == 2 ? 5 : 0)); noteOn (sungParts[v - 1], vel * 0.8f); }
    }
    else
    {
        sungNote = tonic + major[deg];
        noteOn (sungNote, vel);
    }
    noteSource = 0;
    captureNote (sungNote, 2);
}

// Janissary stop (fortepianos and Maelzel's Panharmonicon, c. 1800): bass drum, cymbal and triangle.
// Strike "Keys": a played layer. Each key strikes one of them by register, as loud as it was played:
// low keys (below C3) the drum, middle keys the cymbal, keys from C5 up the triangle.
// Strike "Barrels": they follow the running barrels. Drum on the bar, cymbal on the back beats when
// the state lifts the bray row, triangle on the off-beats when it lifts speed.
// In both, the sustain pedal strikes drum and cymbal together, as the Janissary pedal did.
void HyaloProcessor::strikePercussion (int note, float velocity)
{
    if (eff ("janissary") < 0.001f || param ("janmode") > 0.5f) return;
    if (hitVelZone != nullptr) *hitVelZone = (FAUSTFLOAT) juce::jlimit (0.05f, 1.0f, velocity);
    const int inst = juce::roundToInt (param ("janinst"));
    if (inst == 1) hit (drumZone); else if (inst == 2) hit (cymbalZone); else if (inst == 3) hit (triangleZone); else if (inst == 4) hit (cannonZone);
    else hit (note < 36 ? cannonZone : note < 48 ? drumZone : note < 72 ? cymbalZone : triangleZone);
}

void HyaloProcessor::janissary()
{
    const long beat = (long) std::floor (ppq), eighth = (long) std::floor (ppq * 2.0);
    // the barrels strike the drum only while keys are held (or latched), never by themselves
    if (eff ("janissary") >= 0.001f && param ("janmode") > 0.5f && param ("barrels") > 0.5f && keysActive())
    {
        if (hitVelZone != nullptr) *hitVelZone = 0.85f;
        const uint8_t mask = pins[(size_t) curState].load();
        if (beat != lastBeat)
        {
            const int inBar = (int) (((beat % tsNum) + tsNum) % tsNum);
            if (inBar == 0) hit (drumZone);
            if ((inBar % 2) == 1 && (mask & (1u << mech::rBray))) hit (cymbalZone);
        }
        if (eighth != lastEighth && (eighth % 2) == 1 && (mask & (1u << mech::rSpeed))) hit (triangleZone);
    }
    lastBeat = beat; lastEighth = eighth;
    if (eff ("janissary") >= 0.001f && sustainDown && ! lastSustainHit)
    {
        if (hitVelZone != nullptr) *hitVelZone = 0.9f;
        hit (drumZone); hit (cymbalZone);
    }
    lastSustainHit = sustainDown;
}

void HyaloProcessor::hit (FAUSTFLOAT* zone)
{
    if (zone != nullptr) *zone = (FAUSTFLOAT) (((int) *zone + 1) % 1000);
}

void HyaloProcessor::applyLinks()
{
    auto apply = [this] (Voice& v)
    {
        for (auto& l : v.links)
        {
            float x = l.value->load();
            if (l.whole) x = std::round (x);
            if (l.mod >= 0) x = juce::jlimit (l.lo, l.hi, x + modNow[(size_t) l.mod]);
            if (l.onFlag != nullptr)   // a section switched off fades its layer out over about 120 ms
            {
                const float step = (float) chunk / (0.12f * (float) sr);
                l.fade = l.onFlag->load() < 0.5f ? juce::jmax (0.0f, l.fade - step) : juce::jmin (1.0f, l.fade + step);
                x *= l.fade;
            }
            // MPE: a note's own pressure and slide take the place of the shared Pressure and Moisture
            if (l.value == rawPressure && v.mpePressure >= 0.0f) x = v.mpePressure;
            if (l.value == rawMoisture && v.mpeSlide >= 0.0f) x = v.mpeSlide;
            *l.zone = x;
        }
    };
    for (auto& v : voices) apply (v);
    for (auto& v : drones) apply (v);
}

//==============================================================================
// cents from equal temperament for each temperament, A at 0 (the same tables as the voice)
static float temperCents (int t, int pc)
{
    static const float tab[7][12] = {
        { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
        { 10.26f, 0.49f, 3.42f, 4.40f, -3.42f, 8.31f, 0.49f, 6.84f, 2.44f, 0.0f, 6.35f, -1.47f },
        { 11.73f, 1.96f, 3.91f, 5.87f, 1.96f, 9.78f, 0.0f, 7.82f, 3.91f, 0.0f, 7.82f, 3.91f },
        { 10.26f, -13.69f, 3.42f, -20.53f, -3.42f, -27.37f, -10.26f, 6.84f, -17.11f, 0.0f, -23.95f, -6.84f },
        { 5.87f, 0.0f, 1.96f, 3.91f, -1.96f, 7.82f, -1.96f, 3.91f, 1.96f, 0.0f, 5.87f, -3.91f },
        { 5.87f, -3.91f, 1.96f, 0.0f, -1.96f, 3.91f, -5.87f, 3.91f, -1.96f, 0.0f, 1.96f, -3.91f },
        { -5.87f, 7.82f, -1.96f, -11.73f, 1.96f, -7.82f, 5.87f, -3.91f, 9.78f, 0.0f, -9.78f, 3.91f } };
    return tab[juce::jlimit (0, 6, t)][((pc % 12) + 12) % 12];
}

// ISO 226:2003: the sound pressure level a pure tone needs to sound as loud as 60 dB at 1 kHz; the
// difference from 1 kHz, in dB, for a key's fundamental (log-frequency interpolation between the table's 29 points)
static float equalLoudnessDb (double hz)
{
    static const double f[29]  = { 20, 25, 31.5, 40, 50, 63, 80, 100, 125, 160, 200, 250, 315, 400, 500, 630, 800, 1000, 1250, 1600, 2000, 2500, 3150, 4000, 5000, 6300, 8000, 10000, 12500 };
    static const double af[29] = { 0.532, 0.506, 0.480, 0.455, 0.432, 0.409, 0.387, 0.367, 0.349, 0.330, 0.315, 0.301, 0.288, 0.276, 0.267, 0.259, 0.253, 0.250, 0.246, 0.244, 0.243, 0.243, 0.243, 0.242, 0.242, 0.245, 0.254, 0.271, 0.301 };
    static const double Lu[29] = { -31.6, -27.2, -23.0, -19.1, -15.9, -13.0, -10.3, -8.1, -6.2, -4.5, -3.1, -2.0, -1.1, -0.4, 0.0, 0.3, 0.5, 0.0, -2.7, -4.1, -1.0, 1.7, 2.5, 1.2, -2.1, -7.1, -11.2, -10.7, -3.1 };
    static const double Tf[29] = { 78.5, 68.7, 59.5, 51.1, 44.0, 37.5, 31.5, 26.5, 22.1, 17.9, 14.4, 11.4, 8.6, 6.2, 4.4, 3.0, 2.2, 2.4, 3.5, 1.7, -1.3, -4.2, -6.0, -5.4, -1.5, 6.0, 12.6, 13.9, 12.3 };
    auto lp = [] (int i)
    {
        const double Af = 4.47e-3 * (std::pow (10.0, 0.025 * 60.0) - 1.15) + std::pow (0.4 * std::pow (10.0, (Tf[i] + Lu[i]) / 10.0 - 9.0), af[i]);
        return (10.0 / af[i]) * std::log10 (Af) - Lu[i] + 94.0;
    };
    hz = juce::jlimit (20.0, 12500.0, hz);
    int i = 0;
    while (i < 27 && f[i + 1] < hz) ++i;
    const double t = std::log (hz / f[i]) / std::log (f[i + 1] / f[i]);
    return (float) (lp (i) + t * (lp (i + 1) - lp (i)) - lp (17));
}

double HyaloProcessor::keyHz (int note) const
{
    note = juce::jlimit (0, 127, note);
    if (scalaOn.load())
    {
        const juce::SpinLock::ScopedTryLockType lock (scalaLock);   // never wait on the audio thread
        if (lock.isLocked() && scalaHz[(size_t) note] > 0.0) return scalaHz[(size_t) note];
    }
    return juce::MidiMessage::getMidiNoteInHertz (note);
}

void HyaloProcessor::updateSympathy()
{
    const int t = juce::roundToInt (param ("temper")), home = juce::roundToInt (param ("homekey"));
    const float t60 = 2.5f;
    const float r = std::pow (0.001f, 1.0f / (t60 * (float) sr));
    for (int k = 0; k < numSym; ++k)
    {
        auto& z = sym[(size_t) k];
        z.note = 48 + k;
        double hz = keyHz (z.note);
        if (! scalaOn.load()) hz *= std::pow (2.0, temperCents (t, z.note - home) / 1200.0);
        const float w = (float) (2.0 * juce::MathConstants<double>::pi * juce::jmin (hz, 0.45 * sr) / sr);
        z.a1 = 2.0f * r * std::cos (w);
        z.a2 = r * r;
        // a glass being played is not also ringing in sympathy with itself
        bool sounding = false;
        for (auto& v : voices) if (v.active && v.note == z.note) sounding = true;
        const float target = sounding ? 0.0f : (1.0f - r) * 0.6f;
        z.g += (target - z.g) * 0.2f;
    }
}

void HyaloProcessor::renderSympathy (float* L, float* R, int n)
{
    // the instrument's own sound (Sympathy) and the side chain (Excite) both set the glasses ringing
    const float amt = 0.5f * param ("sympathy"), ext = 2.0f * param ("excite");
    const float outGain = 1.0f;
    const float* xin = exciteIn.getNumSamples() >= n ? exciteIn.getReadPointer (0) : nullptr;
    for (int i = 0; i < n; ++i)
    {
        const float x = (amt > 0.0f ? 0.5f * (L[i] + R[i]) * amt * 2.0f : 0.0f) + (xin != nullptr ? xin[i] * ext : 0.0f);
        float yl = 0.0f, yr = 0.0f;
        for (int k = 0; k < numSym; ++k)
        {
            auto& z = sym[(size_t) k];
            const float y = z.g * x + z.a1 * z.y1 - z.a2 * z.y2;
            z.y2 = z.y1; z.y1 = y;
            if (k % 2 == 0) yl += y; else yr += y;
        }
        L[i] += 0.5f * outGain * (yl + 0.4f * yr);
        R[i] += 0.5f * outGain * (yr + 0.4f * yl);
    }
    for (auto& z : sym) if (! std::isfinite (z.y1) || ! std::isfinite (z.y2)) z.y1 = z.y2 = 0.0f;
}

// Scala: .scl lists the scale's degrees in cents (with a point) or as ratios; the last is the period.
// .kbm maps keys to degrees: size, first, last, middle note, reference note, reference Hz, octave degree, map.
bool HyaloProcessor::loadScala (const juce::String& scl, const juce::String& kbm, juce::String& error)
{
    auto lines = [] (const juce::String& t)
    {
        juce::StringArray out;
        for (auto l : juce::StringArray::fromLines (t)) { l = l.trim(); if (! l.startsWith ("!")) out.add (l); }
        return out;
    };
    const auto sl = lines (scl);
    if (sl.size() < 2) { error = "Not a Scala file"; return false; }
    const juce::String title = sl[0];
    const int count = sl[1].getIntValue();
    if (count < 1 || sl.size() < 2 + count) { error = "The scale lists fewer degrees than it says"; return false; }
    std::vector<double> cents { 0.0 };
    for (int i = 0; i < count; ++i)
    {
        const auto tok = sl[2 + i].upToFirstOccurrenceOf (" ", false, false).trim();
        double c = 0.0;
        if (tok.containsChar ('.')) c = tok.getDoubleValue();
        else
        {
            const double a = tok.upToFirstOccurrenceOf ("/", false, false).getDoubleValue();
            const double b = tok.containsChar ('/') ? tok.fromFirstOccurrenceOf ("/", false, false).getDoubleValue() : 1.0;
            if (a <= 0.0 || b <= 0.0) { error = "Degree " + juce::String (i + 1) + " is not a ratio or cents"; return false; }
            c = 1200.0 * std::log2 (a / b);
        }
        cents.push_back (c);
    }
    const int N = count;
    const double period = cents.back();
    auto ratio = [&] (int d) { const int o = (int) std::floor ((double) d / N); const int j = d - o * N; return std::pow (2.0, (o * period + cents[(size_t) j]) / 1200.0); };
    // keyboard map: the default puts degree 0 on middle C with A (note 69) at 440 Hz
    int mapSize = 0, first = 0, last = 127, middle = 60, refNote = 69, octDeg = N;
    double refHz = 440.0;
    std::vector<int> map;
    if (kbm.isNotEmpty())
    {
        const auto kl = lines (kbm);
        if (kl.size() < 7) { error = "Not a keyboard map"; return false; }
        mapSize = kl[0].getIntValue(); first = kl[1].getIntValue(); last = kl[2].getIntValue(); middle = kl[3].getIntValue();
        refNote = kl[4].getIntValue(); refHz = kl[5].getDoubleValue(); octDeg = kl[6].getIntValue();
        for (int i = 0; i < mapSize; ++i) map.push_back (7 + i < kl.size() && ! kl[7 + i].startsWithIgnoreCase ("x") ? kl[7 + i].getIntValue() : -1);
        if (refHz <= 0.0) { error = "The keyboard map has no reference frequency"; return false; }
    }
    auto degreeOf = [&] (int note, bool& ok)
    {
        ok = true;
        const int m = note - middle;
        if (mapSize <= 0) return m;
        const int o = (int) std::floor ((double) m / mapSize), i = m - o * mapSize;
        if (map[(size_t) i] < 0) { ok = false; return 0; }
        return map[(size_t) i] + o * octDeg;
    };
    bool ok = true;
    const int refDeg = degreeOf (refNote, ok);
    if (! ok) { error = "The reference key is unmapped"; return false; }
    std::array<double, 128> table {};
    for (int k = 0; k < 128; ++k)
    {
        const int d = degreeOf (k, ok);
        table[(size_t) k] = (ok && k >= first && k <= last) ? refHz * ratio (d) / ratio (refDeg) : 0.0;
    }
    { const juce::SpinLock::ScopedLockType lock (scalaLock); scalaHz = table; }
    scalaTitle = title.isNotEmpty() ? title : juce::String (N) + "-note scale";
    sclText = scl; kbmText = kbm;
    scalaOn.store (true);
    if (auto* p = apvts.getParameter ("exttune")) p->setValueNotifyingHost (1.0f);
    return true;
}

void HyaloProcessor::clearScala()
{
    scalaOn.store (false);
    sclText.clear(); kbmText.clear();
    if (auto* p = apvts.getParameter ("exttune")) p->setValueNotifyingHost (0.0f);
}

//==============================================================================
juce::AudioProcessorEditor* HyaloProcessor::createEditor()
{
    return new HyaloEditor (*this);
}

void HyaloProcessor::getStateInformation (juce::MemoryBlock& destData)
{
    apvts.state.setProperty ("program", currentProgram, nullptr);
    apvts.state.setProperty ("thrown", thrown, nullptr);
    juce::String map;
    for (int c = 0; c < 128; ++c)
        if (const int idx = ccMap[(size_t) c].load(); idx > 0) map << c << ":" << paramDefs()[(size_t) idx - 1].id << ";";
    apvts.state.setProperty ("ccmap", map, nullptr);
    apvts.state.setProperty ("scl", sclText, nullptr);
    apvts.state.setProperty ("locks", locked.joinIntoString (","), nullptr);
    apvts.state.setProperty ("kbm", kbmText, nullptr);
    if (auto xml = apvts.copyState().createXml())
        copyXmlToBinary (*xml, destData);
}

void HyaloProcessor::setStateInformation (const void* data, int sizeInBytes)
{
    if (auto xml = getXmlFromBinary (data, sizeInBytes))
        if (xml->hasTagName (apvts.state.getType()))
        {
            apvts.replaceState (juce::ValueTree::fromXml (*xml));
            currentProgram = (int) apvts.state.getProperty ("program", 0);
            thrown = (int) apvts.state.getProperty ("thrown", 0);
            locked = juce::StringArray::fromTokens (apvts.state.getProperty ("locks").toString(), ",", "");
            locked.removeEmptyStrings();
            for (auto& c : ccMap) c.store (0);
            for (auto& item : juce::StringArray::fromTokens (apvts.state.getProperty ("ccmap").toString(), ";", ""))
            {
                const int c = item.upToFirstOccurrenceOf (":", false, false).getIntValue();
                const auto id = item.fromFirstOccurrenceOf (":", false, false);
                for (size_t k = 0; k < paramDefs().size(); ++k)
                    if (id == paramDefs()[k].id && c >= 0 && c < 128) ccMap[(size_t) c].store ((int) k + 1);
            }
            if (const auto scl = apvts.state.getProperty ("scl").toString(); scl.isNotEmpty())
            {
                juce::String err;
                loadScala (scl, apvts.state.getProperty ("kbm").toString(), err);
            }
            else scalaOn.store (false);
            restoringState = true;
            loadMechanismState();
        }
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new HyaloProcessor();
}

