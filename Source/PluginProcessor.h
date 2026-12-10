#pragma once

#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_audio_utils/juce_audio_utils.h>
#include <juce_dsp/juce_dsp.h>
#include <array>
#include <atomic>
#include <memory>
#include "FaustBase.h"
#include "Mechanisms.h"

struct ParamDef
{
    const char* id;
    const char* faustLabel;   // label of the Faust control it drives
    const char* name;
    float min, max, def, skewCentre;   // skewCentre < 0: linear
    const char* unit;
    bool fx;                  // true: reverb DSP, false: every voice
};

class HyaloProcessor : public juce::AudioProcessor,
                       private juce::AudioProcessorValueTreeState::Listener,
                       private juce::AsyncUpdater
{
public:
    static constexpr int numVoices = 16;   // the most the Voices setting allows

    HyaloProcessor();
    ~HyaloProcessor() override { apvts.removeParameterListener ("strict", this); }

    void prepareToPlay (double sampleRate, int samplesPerBlock) override;
    void releaseResources() override {}
    bool isBusesLayoutSupported (const BusesLayout& layouts) const override;
    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }

    const juce::String getName() const override { return "Tympanum"; }
    bool acceptsMidi() const override { return true; }
    bool producesMidi() const override { return false; }
    bool isMidiEffect() const override { return false; }
    double getTailLengthSeconds() const override { return 10.0; }

    int getNumPrograms() override;
    int getCurrentProgram() override { return currentProgram; }
    void setCurrentProgram (int) override;
    const juce::String getProgramName (int) override;
    static juce::String getProgramFolder (int);
    struct UserPreset { juce::String name; juce::File file; };
    static juce::File userPresetDir();
    static std::vector<UserPreset>& userPresets();
    static void rescanUserPresets();
    bool saveUserPreset (const juce::String& name);
    static juce::StringArray& favourites();
    juce::String favouriteKey (int program);
    bool isFavourite (int program);
    void toggleFavourite (int program);
    juce::String currentDisplayName();
    int thrown = 0;            // > 0: the sound is the n-th throw, not yet saved
    int throwCount = 0;
    void changeProgramName (int, const juce::String&) override {}

    void getStateInformation (juce::MemoryBlock& destData) override;
    void setStateInformation (const void* data, int sizeInBytes) override;

    static const std::vector<ParamDef>& paramDefs();
    static juce::AudioProcessorValueTreeState::ParameterLayout createLayout();

    juce::AudioProcessorValueTreeState apvts;
    juce::MidiKeyboardState keyboardState;

    // read by the editor
    std::array<std::atomic<int>, numVoices> uiNote;
    std::array<std::atomic<float>, numVoices> uiLevel;
    std::atomic<float> uiPeakL { 0.0f }, uiPeakR { 0.0f };
    // keys as played, for the drawings that follow the playing: time in seconds on the plugin's own clock,
    // note, velocity, and whether the key went down or came up
    static constexpr int keyRing = 64;
    struct KeyEvent { double t = -100.0; int note = -1; float vel = 0.0f; bool up = false; };
    std::array<KeyEvent, keyRing> keyEvents;
    std::atomic<int> keyHead { 0 };
    std::atomic<double> uiClock { 0.0 };
    std::atomic<float> uiCpu { 0.0f };   // share of the block's time spent computing it
    // MIDI learn: controller number -> parameter index + 1 (0: none)
    std::array<std::atomic<int>, 128> ccMap {};
    std::atomic<int> learnParam { -1 }, learnedCc { -1 };
    int ccFor (int paramIndex) const { for (int c = 0; c < 128; ++c) if (ccMap[(size_t) c].load() == paramIndex + 1) return c; return -1; }
    KeyEvent keyEvent (int back) const { return keyEvents[(size_t) ((keyHead.load() - 1 - back + 4 * keyRing) % keyRing)]; }

    // A/B comparison
    int abSlot = 0;
    int abProgram[2] = { 0, 0 }, abThrown[2] = { 0, 0 };
    juce::ValueTree abStore[2];
    void selectSlot (int slot);
    void copyAtoB();
    void morphAB (float t);
    float morphPos = -1.0f;   // -1: not morphing
    // Locked settings: left alone by throws, dice and morphs
    juce::StringArray locked;
    bool isLocked (const juce::String& id) const { return locked.contains (id); }
    void toggleLock (const juce::String& id) { if (locked.contains (id)) locked.removeString (id); else locked.add (id); }
    // Throw within a folder (0: any): the throw starts from one of that folder's presets
    int throwFolder = 0;
    static juce::StringArray folderNames();
    juce::String latinName();
    std::array<std::atomic<float>, 10> uiMod {};
    std::array<std::atomic<int>, 10> uiModBy {};
    bool keysActive() const;   // a key is down, or latched figures are playing (audio thread)
    bool keysActiveUi() const; // the same, for the editor
    std::atomic<bool> uiKeysHeld { false }, uiLatched { false };
   // which mechanisms move each: 1 Barrels, 2 Pendulum, 4 Orrery, 8 Spindle treadle   // the mechanisms' present offsets, for the controls they move
    std::atomic<float> uiLufs { -70.0f };          // short-term loudness (BS.1770, 3 s)
    static juce::String sectionOf (const juce::String& id);
private:
    juce::AudioBuffer<float> exciteIn;
    double kSr = 0.0;
    std::array<double, 5> kb1 {}, kb2 {};
    std::array<std::array<double, 4>, 2> kState {};
    std::array<double, 2> kMs { 0.0, 0.0 };
public:

    float param (const char* id) const { return apvts.getRawParameterValue (id)->load(); }
    float eff (const char* id) const;                 // the value as heard: zero when its section is switched off
    static const char* switchFor (const juce::String& id);

    // mechanisms, shared with the editor
    mech::Pins getPins() const;
    void togglePin (int state, int row);
    void repinInterior();
    void setArkText (const juce::String&);
    juce::String getArkText() const { return apvts.state.getProperty ("arktext", "Ave maris stella, Dei mater alma").toString(); }

    std::atomic<int> uiState { 0 }, uiDice { 7 }, uiSyllable { -1 }, uiSwell { 5 };
    std::atomic<float> uiPend[4] {};          // theta1, theta2 of the double pendulum, and the lower bob x, y
    std::atomic<float> uiOrbit[4] {};         // orbital phases: Mercury, Venus, Earth, Mars

    // Search: throw a new state at a distance, measure its loudness, keep a history
    struct Throw { juce::ValueTree state; float x = 0.0f, y = 0.0f; };
    void throwState();
    void randomiseParams (const juce::StringArray& ids, float dist, bool tonal);
    void recallThrow (int index);
    void randomiseSection (const juce::StringArray& ids, const char* switchId);
    void loadSectionFrom (int program, const juce::StringArray& ids);
    std::vector<Throw> history;
    int historyPos = -1;
    struct Measure { float rms = 0.0f, roughness = 0.0f; };
    Measure measure();                        // a short chord rendered offline with the current settings
    float measureLoudness();
    void balanceLoudness();                   // sets the output trim so the chord reaches the reference level
    std::atomic<float> uiBarPhase { 0.0f };
    std::atomic<double> uiPpq { 0.0 }, uiBpm { 120.0 };
    static const char* figureForState (int state);

private:
    struct Link { FAUSTFLOAT* zone; std::atomic<float>* value; int mod = -1; float lo = 0.0f, hi = 1.0f; std::atomic<float>* onFlag = nullptr; bool idleFollows = false; float fade = 1.0f; bool whole = false; };

    // modulation targets: the eight barrel rows, then vowel and swell ratio
    enum { mVowel = mech::numRows, mSwell, numMods };
    std::array<float, numMods> modNow {}, modTarget {}, modSeen {};
    std::array<int, numMods> modBy {};
    void advanceMechanisms (int numSamples);
    double pend[4] = { 1.6, 2.2, 0.0, 0.0 };  // theta1, theta2, omega1, omega2
    float lastSwing = -1.0f;
    double orbit[4] = { 0.0, 0.0, 0.0, 0.0 };
    void stepBarrels (long step);
    void applyLinks();
    void loadMechanismState();

    std::array<std::atomic<uint8_t>, 16> pins;
    juce::SpinLock arkLock;
    std::vector<mech::Syllable> arkSyl;       // guarded by arkLock
    std::vector<mech::Syllable> arkSylAudio;  // audio thread copy
    std::atomic<int> arkVersion { 0 };
    int arkVersionAudio = -1;
    double ppq = 0.0, hostBpm = 120.0;
    int tsNum = 4, tsDen = 4;
    bool hostPlaying = false;
    long lastStep = -1;
    int varIdx[2] = { 0, 0 };
    int curState = 0;
    juce::Random rng { 1821 };   // fixed seed: the same performance gives the same render
    juce::Random throwRng { juce::Random::getSystemRandom().nextInt64() };   // throws and dice differ every time
    void parameterChanged (const juce::String&, float) override { triggerAsyncUpdate(); }
    void handleAsyncUpdate() override { setArkText (getArkText()); }

    struct Voice
    {
        std::unique_ptr<FaustBase> dsp;
        ZoneUI ui;
        FAUSTFLOAT* freq = nullptr;
        FAUSTFLOAT* gain = nullptr;
        FAUSTFLOAT* gate = nullptr;
        std::vector<Link> links;
        int note = -1;
        float baseHz = 440.0f;
        bool held = false;      // key down
        bool sustained = false; // key up while sustain pedal down
        bool active = false;    // producing sound
        uint64_t stamp = 0;
        int silentSamples = 0;
        bool retrig = false;
        int channel = 1;
        FAUSTFLOAT* windZone = nullptr;
        float eqDb = 0.0f;
        int source = 0;
        float mpeBend = 1.0f, mpePressure = -1.0f, mpeSlide = -1.0f;   // per-note MPE; negative: not set
    };
    FAUSTFLOAT* dummyZone = nullptr;
    std::atomic<float>* rawPressure = nullptr;
    std::atomic<float>* rawMoisture = nullptr;
    juce::Array<int> physicalKeys;
    int followPc = -1;
    int rollDie();
    double barrelClock = 0.0;
    // the Simrock table
    void playWurfel();
    long lastSix = -1;
    int wurfelBars[16] = {}, wurfelSums[16] = {};
    std::vector<std::pair<int, long>> wurfelOn;
    int sungParts[3] = { -1, -1, -1 };
    // the barrels' change-over knock
    float shiftHit = 0.0f, shiftEnv = 0.0f;
    double shiftPh[2] = { 0.0, 0.0 };
    juce::Random shiftNoise { 7 };
    FAUSTFLOAT* grainZone = nullptr;
    int noteSource = 0;   // who is playing the next note: 0 keys, 1 barrels, 2 ark, 3 dice table
    struct Captured { double ppq; int note, source; };
    std::vector<Captured> captured;
    juce::SpinLock captureLock;
    void captureNote (int note, int source);
public:
    juce::File writeCapturedMidi (double bars);
    std::atomic<int> uiMeasure { 0 }, uiWurfelBar { -1 };
    std::array<std::atomic<int>, 16> uiWurfel {};
    std::array<std::atomic<int>, 16> uiSource {};
private:
    int voiceLimit() const;
    // Bellows: the wind reservoir sags as more pipes speak and is refilled at each treadle stroke
    float windNow = 1.0f;
    // Sympathy: the glasses that are not played ring with those that are
    static constexpr int numSym = 36;   // C3 to B5
    struct Res { float a1 = 0, a2 = 0, y1 = 0, y2 = 0, g = 0; int note = 0; };
    std::array<Res, numSym> sym;
    void updateSympathy();
    void renderSympathy (float* L, float* R, int n);
    // Oversampling of the voices (2x), for less aliasing on high notes
    std::unique_ptr<juce::dsp::Oversampling<float>> os;
    int osFactor = 1, maxBlockSize = 512;
    float* renderL = nullptr;
    float* renderR = nullptr;
    void initVoices (double rate);
public:
    // Scala tuning: a .scl scale (and optionally a .kbm keyboard map); when loaded it sets every key's frequency
    bool loadScala (const juce::String& scl, const juce::String& kbm, juce::String& error);
    void clearScala();
    juce::String scalaName() const { return scalaOn.load() ? scalaTitle : juce::String(); }
    double keyHz (int note) const;
    juce::String sclText, kbmText;
private:
    std::array<double, 128> scalaHz {};
    std::atomic<bool> scalaOn { false };
    juce::SpinLock scalaLock;
    juce::String scalaTitle;

    void renderVoices (juce::AudioBuffer<float>& buffer, int start, int end);
    void handleMidi (const juce::MidiMessage& m);
    void noteOn (int note, float velocity, int channel = 1);
    void noteOff (int note, int channel = 1, int source = 0);
    void releaseVoice (Voice& v);
    void setParamFromMidi (const char* id, float value01);

    std::array<Voice, numVoices> voices;
    std::array<Voice, 2> drones;   // the drone and its fifth
    std::unique_ptr<FaustBase> fx;
    ZoneUI fxUI;
    std::vector<Link> fxLinks;
    FAUSTFLOAT* sustainZone = nullptr;
    FAUSTFLOAT* drumZone = nullptr;
    FAUSTFLOAT* hitVelZone = nullptr;
    FAUSTFLOAT* cannonZone = nullptr;
    FAUSTFLOAT* echoZone = nullptr;
    float echoSyncMs = 380.0f;
    float warpRatio = 1.0f;
    double treadlePhase = 0.0;
    float flywheel = 0.0f;
    FAUSTFLOAT* cymbalZone = nullptr;
    FAUSTFLOAT* triangleZone = nullptr;
    void playFigures();
    void singArk();
    void janissary();
    void strikePercussion (int note, float velocity);
    void hit (FAUSTFLOAT* zone);
    juce::Array<int> heldKeys;
    float heldVel = 0.8f;
    int figNote = -1, sungNote = -1, lastSyl = -1;
    long lastFigStep = -1, lastBeat = -1, lastEighth = -1;
    bool lastSustainHit = false;

    static constexpr int chunk = 256;
    std::vector<float> voiceL, voiceR, fxInL, fxInR;

    int currentProgram = 0;
    bool restoringState = false;
    uint64_t counter = 0;
    float bendRatio = 1.0f;
    float idleGain = 1.0f;
    float masterGain = 1.0f;
    float depthLp[2] = { 0.0f, 0.0f };
    static constexpr float loudnessReference = 0.0700f;   // Hyalus at its trim: -23.1 LU on the test phrase
    float droneLp[2][2] = { { 0.0f, 0.0f }, { 0.0f, 0.0f } };
    bool sustainDown = false;
    double sr = 44100.0;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (HyaloProcessor)
};

