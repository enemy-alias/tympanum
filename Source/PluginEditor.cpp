#include "PluginEditor.h"
#ifndef JucePlugin_VersionString
 #define JucePlugin_VersionString "(test build)"
#endif
#include "BinaryData.h"

using namespace juce;

//==============================================================================
// shared drawing
namespace hy
{
    Colour rimColour (int midiNote)
    {
        // naturals in the glass's colour, lighter as they rise through the octave; accidentals grey,
        // as Franklin marked his semitone bowls apart from the naturals
        static const int deg[12] = { 0, -1, 1, -1, 2, 3, -1, 4, -1, 5, -1, 6 };
        const int d = deg[((midiNote % 12) + 12) % 12];
        if (d < 0) return col::label;
        return col::glass.interpolatedWith (col::accent, 0.1f * (float) d);
    }

    static Typeface::Ptr face (int which)
    {
        // Grenze (Omnibus-Type, OFL): a text face between roman and blackletter; Grenze Gotisch for titles
        static Typeface::Ptr r = Typeface::createSystemTypefaceFor (BinaryData::GrenzeRegular_ttf, BinaryData::GrenzeRegular_ttfSize);
        static Typeface::Ptr b = Typeface::createSystemTypefaceFor (BinaryData::GrenzeSemiBold_ttf, BinaryData::GrenzeSemiBold_ttfSize);
        static Typeface::Ptr i = Typeface::createSystemTypefaceFor (BinaryData::GrenzeItalic_ttf, BinaryData::GrenzeItalic_ttfSize);
        static Typeface::Ptr g = Typeface::createSystemTypefaceFor (BinaryData::GrenzeGotischSemiBold_ttf, BinaryData::GrenzeGotischSemiBold_ttfSize);
        return which == 3 ? g : which == 2 ? i : which == 1 ? b : r;
    }
    // titles (module names, panel names, the name of the instrument) are set in blackletter
    Font sans (float h, bool bold) { return Font (FontOptions (face (bold ? 1 : 0)).withHeight (h * 1.4f)); }
    Font gothic (float h)          { return Font (FontOptions (face (3)).withHeight (h)); }
    Font mono (float h)            { return Font (FontOptions (face (0)).withHeight (h * 1.4f)); }
    Font ital (float h)            { return Font (FontOptions (face (2)).withHeight (h * 1.4f)); }

    static Colour accentNow = col::ink;
    static bool onColour = false;
    Colour acc() { return accentNow; }
    namespace gk
    {
        static Colour ink()   { return col::ink; }
        static Colour text()  { return col::wText; }
        static Colour mid()   { return col::wMid; }
        static Colour faint() { return col::wFaint; }
    }

    // a lacquered panel, raised from the case: shadow below, light along the top edge
    // a plate set into the case: a machined bevel (light above and left, dark below and right) and an
    // engraved inner rule, as on an instrument maker's brass or a printed plate's border
    static void bevel (Graphics& g, Rectangle<float> r, bool raised)
    {
        const auto lit = Colours::white.withAlpha (raised ? 0.55f : 0.18f), shade = Colours::black.withAlpha (raised ? 0.35f : 0.45f);
        g.setColour (raised ? lit : shade);
        g.fillRect (Rectangle<float> (r.getX(), r.getY(), r.getWidth(), 1.0f));
        g.fillRect (Rectangle<float> (r.getX(), r.getY(), 1.0f, r.getHeight()));
        g.setColour (raised ? shade : lit);
        g.fillRect (Rectangle<float> (r.getX(), r.getBottom() - 1.0f, r.getWidth(), 1.0f));
        g.fillRect (Rectangle<float> (r.getRight() - 1.0f, r.getY(), 1.0f, r.getHeight()));
    }

    // Surfaces are lit from above: a raised plate is a shade lighter at its top than at its foot, with a
    // highlight on its top edge and a shadow on its lower edge; a sunk field has its shadow inside along
    // the top and left, and catches light on its lower edge. Plates cast a soft shadow on the case
    // (drawn by the editor beneath them, see castShadow).
    void drawRaised (Graphics& g, Rectangle<float> r)
    {
        g.setGradientFill (ColourGradient (col::raisedLo.brighter (0.07f), 0.0f, r.getY(), col::raisedLo.darker (0.07f), 0.0f, r.getBottom(), false));
        g.fillRect (r);
        bevel (g, r, true);
        if (r.getHeight() > 60.0f)
        {
            // the engraved rule frames the plate below its title band: a dark cut with a lit lower lip
            const auto rule = r.reduced (4.0f).withTrimmedTop (26.0f);
            g.setColour (col::text.withAlpha (0.22f)); g.drawRect (rule, 1.0f);
            g.setColour (Colours::white.withAlpha (0.25f)); g.drawRect (rule.translated (0.0f, 1.0f).withTrimmedTop (0.0f), 0.5f);
        }
    }

    static void innerShadow (Graphics& g, Rectangle<float> r, float depth, float alpha)
    {
        g.setGradientFill (ColourGradient (Colours::black.withAlpha (alpha), 0.0f, r.getY(), Colours::transparentBlack, 0.0f, r.getY() + depth, false));
        g.fillRect (r.withHeight (depth));
        g.setGradientFill (ColourGradient (Colours::black.withAlpha (alpha * 0.6f), r.getX(), 0.0f, Colours::transparentBlack, r.getX() + depth * 0.6f, 0.0f, false));
        g.fillRect (r.withWidth (depth * 0.6f));
    }

    // a figure's window: a sunk well with a glass face over it
    static void glassOver (Graphics& g, Rectangle<float> r, Colour tint)
    {
        g.setColour (col::well); g.fillRect (r);
        if (! tint.isTransparent()) { g.setColour (tint); g.fillRect (r); }
        // the glass: a faint sheen across the upper part, falling off downward
        g.setGradientFill (ColourGradient (Colours::white.withAlpha (0.07f), 0.0f, r.getY(), Colours::transparentWhite, 0.0f, r.getY() + r.getHeight() * 0.45f, false));
        g.fillRect (r);
        innerShadow (g, r, 10.0f, 0.4f);
        bevel (g, r.expanded (1.0f), false);
        g.setColour (col::ink.withAlpha (0.12f)); g.drawRect (r.reduced (3.0f), 1.0f);
    }

    void drawWell (Graphics& g, Rectangle<float> r) { glassOver (g, r, Colours::transparentBlack); }

    // a control field set into the panel
    static void drawInset (Graphics& g, Rectangle<float> r)
    {
        g.setColour (col::inset); g.fillRect (r);
        innerShadow (g, r, 5.0f, 0.22f);
        bevel (g, r, false);
    }

    // the shadow a plate casts on the case beneath it: three soft layers, offset downward
    void castShadow (Graphics& g, Rectangle<float> r)
    {
        for (int i = 3; i >= 1; --i)
        {
            const float k = (float) i;
            g.setColour (Colours::black.withAlpha (0.09f));
            g.fillRoundedRectangle (r.translated (0.0f, 1.5f * k).expanded (1.5f * k), 2.0f + 2.0f * k);
        }
    }

    // a brass face: what is selected, or pressed
    static void drawSelected (Graphics& g, Rectangle<float> b)
    {
        // pressed in: sunk below the panel, marked underneath in vermilion
        g.setColour (col::raisedLo); g.fillRect (b);
        bevel (g, b, true);
        g.setColour (col::mark); g.fillRect (Rectangle<float> (b.getX() + 6.0f, b.getBottom() - 3.0f, b.getWidth() - 12.0f, 2.0f));
    }

    // Each scheme gives the modules one colour, two (one for the modules that make or shape the sound,
    // one for the mechanisms that move in time), or five (one for each column of modules).
    struct Scheme { const char* name; uint32 cse, pan, gls, lin, txt; int n; uint32 sec[5]; uint32 sel; };
    static const Scheme schemes[] = {
        { "Maelzel", 0xff423937, 0xffbebeb3, 0xff433635, 0xfff0d696, 0xff252024, 5, { 0xffd09b2c, 0xffb63e36, 0xff4f638d, 0xff5d7a45, 0xff7a4f7e }, 0xff711518 },
        { "Intaglio",     0xff5b5c61, 0xffe2ddc6, 0xff252024, 0xffe6e1c9, 0xff252024, 1, { 0xff555152 }, 0xff252024 },
        { "Holywell",        0xff4d3635, 0xffcbc8b7, 0xff67765b, 0xffe6e1c9, 0xff252024, 2, { 0xff7d8a63, 0xffa77d35 }, 0xff33431e },
        { "Winkel",           0xff241f20, 0xffb7b5ac, 0xff413f44, 0xffebdd99, 0xff252024, 5, { 0xffd09b2c, 0xffa36629, 0xff8d746f, 0xff5b5c61, 0xff6f7f5a }, 0xffa36629 },
        { "Berlin",  0xff241f20, 0xffe6e1c9, 0xff1c1949, 0xffe2ddc6, 0xff252024, 2, { 0xff4f638d, 0xffab9649 }, 0xff1c1949 },
        { "Folio", 0xff121110, 0xfff6f3ea, 0xff121110, 0xffffffff, 0xff000000, 1, { 0xff8c1c13 }, 0xff000000 } };
    static int currentScheme = 0;
    int schemeCount() { return (int) (sizeof (schemes) / sizeof (schemes[0])); }
    String schemeName (int i) { return schemes[jlimit (0, schemeCount() - 1, i)].name; }
    Colour schemeSection (int column, bool mechanism)
    {
        const auto& k = schemes[currentScheme];
        if (k.n == 1) return Colour (k.sec[0]);
        if (k.n == 2) return Colour (k.sec[mechanism ? 1 : 0]);
        return Colour (k.sec[jlimit (0, 4, column)]);
    }
    void applyScheme (int i)
    {
        currentScheme = jlimit (0, schemeCount() - 1, i);
        const auto& k = schemes[currentScheme];
        const Colour pan (k.pan), gls (k.gls), lin (k.lin), txt (k.txt);
        col::bg = Colour (k.cse); col::raisedHi = col::raisedLo = pan;
        col::inset = pan.interpolatedWith (txt, 0.08f); col::slot = pan.interpolatedWith (txt, 0.22f);
        col::well = gls; col::ink = col::wText = lin; col::glass = lin;
        col::wMid = gls.interpolatedWith (lin, 0.6f); col::wFaint = gls.interpolatedWith (lin, 0.25f);
        col::text = txt; col::label = txt.interpolatedWith (pan, 0.25f); col::mid = txt.interpolatedWith (pan, 0.5f); col::faint = txt.interpolatedWith (pan, 0.75f);
        col::accent = Colour (k.sec[0]); col::mark = Colour (k.sel); col::index = txt;
        col::brassHi = col::brass = Colour (k.sel); col::brassLo = col::label;
    }

    // one line for each setting, shown at the foot of the window while the pointer is over it
    String helpFor (const String& id)
    {
        static const std::pair<const char*, const char*> t[] = {
            { "pressure", "Pressure: how hard the finger presses on the glass rim. Higher is louder and brighter, with more rasp." },
            { "moisture", "Moisture: how wet the finger is. Wet gives a smooth, pure tone; dry makes the finger catch and squeak." },
            { "grit", "Grit: roughness of the finger's grip on the rim. Higher adds a noisy, scratchy edge to the tone." },
            { "bowspeed", "Bow speed: how fast the glass turns under the finger. Faster gives a stronger, brighter tone." },
            { "attack", "Attack: fade-in time of each note, from instant (0) to slow swell (10)." },
            { "release", "Release: fade-out time after the key is let go, from short (0) to long ringing (10)." },
            { "lift", "Lift noise: a short squeak when the finger leaves the glass at note-off." },
            { "warmup", "Warm-up drift: each held note slowly sinks slightly flat, as a glass warms with friction." },
            { "resonance", "Resonance: how long the glass rings on by itself. Higher gives a longer, more bell-like sustain." },
            { "drift", "Drift: slow random wobble of pitch and tone, like an unevenly turning glass. 0 is steady." },
            { "driftrate", "Drift rate: speed of the Drift wobble, from slow (0) to fast (10)." },
            { "swell", "Overtone: which harmonic of each note Overtone level boosts: 2 is the octave, 3 the octave and fifth, and so on." },
            { "overlvl", "Overtone level: how loud the harmonic chosen in Overtone is. 0 is off." },
            { "third", "Difference tone: the low ghost note heard when two notes sound together (Tartini tone). Adds weight to intervals." },
            { "treadle", "Treadle pulse: a regular push in speed and pressure, about once a second, like a foot pedal driving the glasses." },
            { "bellows", "Wind sag: pipe and reed notes lose a little pitch and power when many keys are held, as from a small bellows." },
            { "irreg", "Key variation: each key gets its own fixed small difference in pitch and tone, so no two notes sound identical." },
            { "morph", "Blend: the sounding material, blending between neighbours: glass bell at 0, water membrane near 3.5, steel rod near 6.5, free reed at 10. Click a picture above for one material alone." },
            { "chladni", "Bowl modes: moves the glass's overtones from harmonic (0) to the inharmonic spacing of a real bowl (10). Glass body only." },
            { "chexp", "Mode spread: how widely the inharmonic bowl overtones are spaced. Needs Bowl modes above 0." },
            { "thickness", "Wall thickness: thicker walls give a harder, brighter tone with wider-spaced overtones." },
            { "stiffness", "Tension: tension of the water membrane. Higher raises its overtones. Membrane body only." },
            { "vowel", "Vowel: a vocal formant filter on the whole instrument, moving through u, o, a, e, i." },
            { "shell", "Shell modes: adds the low ringing modes of a thin glass shell. Glass body only." },
            { "water", "Water: water in the glass: duller, shorter, with a slight pitch sway. Glass body only." },
            { "laybell", "Glass bell mix: adds the glass bell under the chosen body, at this level." },
            { "laymemb", "Water membrane mix: adds the water membrane under the chosen body, at this level." },
            { "layrod", "Steel rod mix: adds the steel rod under the chosen body, at this level." },
            { "laytongue", "Free reed mix: adds the free reed under the chosen body, at this level." },
            { "case", "Body resonance: the wooden case's resonances under the notes. Higher adds warmth and boxiness." },
            { "bray", "Buzz: a buzzing rattle on each note, like a harp's bray pins." },
            { "glasslvl", "Glass level: volume of the glass sound (Glass and Spindle) in the mix." },
            { "level", "Output level: volume of the whole instrument before the room and echo." },
            { "sympathy", "Sympathetic resonance: notes you are not playing ring softly along with the ones you are, like open piano strings." },
            { "keyspread", "Key panning: low notes to the left, high notes to the right. 0 keeps every note centred." },
            { "eqloud", "Equal loudness: evens out perceived loudness across the keyboard so low and high notes sound equally loud." },
            { "excite", "Side-chain excite: audio sent to the plug-in's side-chain input sets the glasses ringing. Choose the source in Logic's side-chain menu." },
            { "jacklvl", "Level: volume of the plucked harpsichord strings." },
            { "choirs", "Strings per key: one string, two strings in unison, two with one an octave up, or three." },
            { "pluckpos", "Pluck position: where the string is plucked. Near the end (0) is thin and nasal; toward the middle (10) is round." },
            { "quill", "Quill hardness: soft leather (0) gives a mellow pluck; hard quill (10) gives a bright, sharp pluck." },
            { "buff", "Felt mute: felt against the strings. Higher gives a shorter, muted, lute-like note." },
            { "lute", "Lute stop: plucks very close to the end of the string for a thin, nasal tone." },
            { "comblvl", "Level: volume of the music box's steel tines." },
            { "combstyle", "Bell level: volume of small bells struck with the tines." },
            { "tinehard", "Hardness: hardness of the pin striking the tine. Higher is brighter and more percussive." },
            { "tinedecay", "Decay: how long the tines and bells ring, from short (0) to long (10)." },
            { "pipelvl", "Level: volume of the organ flue pipes." },
            { "pipereg", "Register: octave of the pipes: 16 ft is an octave below, 8 ft at pitch, 4 ft an octave above." },
            { "pipeflue", "Pipe openness: stopped pipes at 0 (hollow, odd harmonics) to open pipes at 10 (full and bright)." },
            { "chiff", "Chiff: the breathy spit at the start of each pipe note." },
            { "pedal", "Bass pipe: adds a pipe an octave below to notes under C3." },
            { "pipespeech", "Pipe attack: how slowly pipe notes start and stop. 0 is immediate." },
            { "trumpet", "Reed level: volume of the reed pipes." },
            { "reedstop", "Reed type: the reed pipe's character: trumpet (bright), clarinet (hollow) or oboe (nasal)." },
            { "janissary", "Percussion level: volume of the drum, cymbal and triangle stop." },
            { "janinst", "Percussion type: which percussion sounds, or all of them spread across the keyboard." },
            { "janmode", "Percussion trigger: struck by each key you play, or in rhythm by the Barrels (page 2)." },
            { "acttype", "Mechanism: which instrument's key and mechanism noise is heard." },
            { "actlvl", "Level: volume of the key clicks and mechanism knocks on each note." },
            { "actvar", "Variation: how much each key click differs from the last in pitch and level." },
            { "bglvl", "Running noise: a constant hum and whirr of the mechanism, heard under the notes." },
            { "pedalnoise", "Pedal noise: the thump and damper sound when the sustain pedal (CC 64) is pressed or released." },
            { "idle", "Noise between notes: On keeps the running noise and room tone sounding when nothing is played; Off fades them out 1.5 s after the last note." },
            { "space", "Room type: the reverb's room, from open air (no walls) to a large cathedral. Needs Level above 0." },
            { "revmix", "Level: how much reverb is heard. 0 is dry." },
            { "revdecay", "Reverb decay: how long the reverb tail lasts, from short (0) to very long (10). Needs Level above 0." },
            { "echotype", "Echo type: plain repeats, or the colour of a famous echo: a whispering gallery, many fast repeats, or a dome." },
            { "echo", "Echo level: volume of the echo. 0 is off." },
            { "echodiv", "Echo sync: echo time as a note value of the project tempo. Free uses Echo time instead." },
            { "echotime", "Echo time: time between repeats, from short (0) to long (10). Used when Echo sync is Free." },
            { "echowarp", "Echo pitch bend: each new note bends the pitch of the echoes already sounding." },
            { "roomtone", "Room tone: the quiet air of an empty room, under everything." },
            { "mwidth", "Width: stereo width of the whole instrument. 0 is mono, 10 is widest." },
            { "mdepth", "Depth: distance of the whole instrument from the listener. Higher sounds further away: quieter, duller and more reverberant." },
            { "sand", "Level: volume of the granular layer, cut from the instrument's own sound." },
            { "grainms", "Grain length: length of each grain, from short clicks (0) to long smears (10)." },
            { "density", "Grain rate: how many grains start each second. Low gives separate grains; high gives a smooth cloud." },
            { "scatter", "Spray: how far back in the last 1.5 s each grain is taken from. 0 takes every grain from the newest sound." },
            { "gpitch", "Grain pitch: transposition of the grains in semitones above the played notes." },
            { "freeze", "Freeze: holds the current sound and keeps playing grains from it." },
            { "grainsync", "Grain length sync: grain length as a note value of the project tempo. Free uses Grain length instead." },
            { "pendamt", "Level: how far the pendulum moves the Glass and Material settings. Its motion is chaotic, never repeating exactly." },
            { "pendrate", "Rate: speed of the pendulum's swing, from slow (0) to fast (10)." },
            { "pendsync", "Rate sync: one swing per note value of the project tempo. Free uses Rate instead." },
            { "pendlen", "Chaos: length of the lower arm. Longer makes the motion wilder and less regular." },
            { "pendswing", "Swing: how far the pendulum is pulled back when playback starts. Larger gives wilder motion." },
            { "orramt", "Level: how far the four planets move their settings, each in a slow regular cycle at its own speed." },
            { "orryear", "Cycle length: time of one Earth orbit, from a few seconds (0) to four minutes (10). Used when Cycle sync is Free." },
            { "orrsync", "Cycle sync: one Earth orbit per this many bars of the project. Free uses Cycle length instead." },
            { "orrmoves", "Target: what the planets move: the tone (bowl modes, vowel, resonance, overtone), the Glass settings, or the Material." },
            { "dronelvl", "Level: volume of the drone, a note that sounds continuously while the Drone is on." },
            { "dronenote", "Note: the drone's pitch." },
            { "dronefollow", "Follow keys: the drone takes the pitch of the lowest key you hold." },
            { "droneoct", "Octave: the drone's octave." },
            { "dronefifth", "Add fifth: adds a second drone a fifth above." },
            { "dronewidth", "Stereo width: how far apart the drone and its fifth sit, left and right." },
            { "dronedepth", "Distance: how far back the drone sits: quieter and duller." },
            { "seqmode", "Step order: the barrels change step in turn (with a chance of jumping) or by a throw of two dice." },
            { "chance", "Jump chance: how likely the barrels are to jump to a random step instead of the next one." },
            { "every", "Step length: how many bars each barrel step lasts." },
            { "gradus", "Overtone range: how complex the overtones the barrels choose may be. Low keeps to octaves and fifths." },
            { "bdepth", "Level: how far the barrel pins move the Glass and Material settings at each step." },
            { "figures", "Arpeggiator: held keys are played as patterns in time with the project, instead of sounding directly." },
            { "latch", "Latch: the pattern keeps playing after you let go of the keys, until you play new keys." },
            { "dicebias", "Dice weight: 5 is fair dice. Lower favours rare outer sums; higher favours the common middle ones. Also used by Barrels when Step order is By dice." },
            { "tpm", "Free rotation: at 0 the barrel steps follow the bars of the project; above 0 the barrels turn at their own speed." },
            { "shift", "Step knock: a wooden knock each time the barrels move to a new step." },
            { "arkon", "Ark: the text you type shapes the tone and rhythm, one syllable at a time." },
            { "arkdepth", "Level: how strongly each syllable's vowel and length shape the tone." },
            { "sing", "Singing: the Ark plays a melody from the text while you hold keys: one voice, or four-part harmony." },
            { "arktable", "Melody source: plain scale steps, or Kircher's 1650 tables of four-part harmony." },
            { "florid", "Melody style: one note per syllable (plain), or with passing notes (ornamented)." },
            { "syllable", "Note value: the length of one syllable as a note value of the project tempo." },
            { "strict", "Text rule: Latin sets long and short syllables by Latin verse rules; Any language uses vowel length." },
            { "searchdist", "Throw distance: how far a dice throw moves away from the current sound." },
            { "keeproom", "Keep room: dice throws leave the room and echo unchanged." },
            { "keepstops", "Keep instruments: dice throws leave the instrument levels unchanged." },
            { "keeptuning", "Keep tuning: dice throws leave the tuning unchanged." } };
        for (auto& [k, v] : t) if (id == k) return v;
        return {};
    }

    float centsFor (int note, int temperament, int homeKey)
    {
        // cents from equal temperament with A fixed; tables indexed from the home key
        static const float t[7][12] = {
            { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
            { 10.26f, 0.49f, 3.42f, 4.40f, -3.42f, 8.31f, 0.49f, 6.84f, 2.44f, 0.0f, 6.35f, -1.47f },
            { 11.73f, 1.96f, 3.91f, 5.87f, 1.96f, 9.78f, 0.0f, 7.82f, 3.91f, 0.0f, 7.82f, 3.91f },
            { 10.26f, -13.69f, 3.42f, -20.53f, -3.42f, -27.37f, -10.26f, 6.84f, -17.11f, 0.0f, -23.95f, -6.84f },
            { 5.87f, 0.0f, 1.96f, 3.91f, -1.96f, 7.82f, -1.96f, 3.91f, 1.96f, 0.0f, 5.87f, -3.91f },
            { 5.87f, -3.91f, 1.96f, 0.0f, -1.96f, 3.91f, -5.87f, 3.91f, -1.96f, 0.0f, 1.96f, -3.91f },
            { -5.87f, 7.82f, -1.96f, -11.73f, 1.96f, -7.82f, 5.87f, -3.91f, 9.78f, 0.0f, -9.78f, 3.91f } };
        const int pc = (((note - homeKey) % 12) + 12) % 12;
        return t[jlimit (0, 6, temperament)][pc];
    }

    static void label (Graphics& g, const String& s, Rectangle<float> r, Justification j, Colour c, Font f)
    {
        g.setColour (c); g.setFont (f); g.drawText (s, r, j, false);
    }

    static Path circle (Point<float> c, float r) { Path p; p.addEllipse (c.x - r, c.y - r, 2 * r, 2 * r); return p; }

    //==========================================================================
    // Every continuous setting reads 0 to 10 in steps of 0.5; settings with set positions (registers,
    // harmonics, semitones, note values, on and off) are steps chosen with the arrows or by clicking a step.
    static bool steppedById (const String& id) { return id == "pipereg" || id == "swell" || id == "gpitch" || id == "every" || id == "gradus"; }

    static String noteName (int pc) { static const char* k[12] = { "C", "C#", "D", "Eb", "E", "F", "F#", "G", "Ab", "A", "Bb", "B" }; return k[((pc % 12) + 12) % 12]; }

    // the name of each step, as a player would say it
    static String stepName (const String& id, int v)
    {
        auto pick = [v] (std::initializer_list<const char*> names) { int i = 0; for (auto* n : names) if (i++ == v) return String (n); return String (v); };
        if (id == "dronenote" || id == "homekey") return noteName (v);
        if (id == "droneoct") return "Octave " + String (v);
        if (id == "every") return String (v) + (v == 1 ? " bar" : " bars");
        if (id == "gradus") return String (v);
        if (id == "swell") return "Harmonic " + String (v);
        if (id == "gpitch") return v == 0 ? String ("Unison") : "+" + String (v) + " st";
        if (id == "pipereg") return pick ({ "16 ft (low)", "8 ft (normal)", "4 ft (high)" });
        if (id == "choirs") return pick ({ "One string", "Two strings", "Two, octave up", "Three strings" });
        if (id == "lute" || id == "dronefifth" || id == "freeze" || id == "figures" || id == "latch" || id == "mpe") return pick ({ "Off", "On" });
        if (id == "dronefollow") return pick ({ "Off", "Lowest key" });
        if (id == "space") return pick ({ "Open air", "Small hall", "Chamber", "Gallery", "Church", "Cathedral" });
        if (id == "echotype") return pick ({ "Plain", "Whispering", "Many repeats", "Dome" });
        if (id == "echodiv") return pick ({ "Free", "1/32", "1/16", "1/8", "1/8 dotted", "1/4", "1/4 dotted", "1/2", "1 bar" });
        if (id == "acttype") return pick ({ "Harpsichord", "Organ", "Music box", "Glass harmonica", "Componium" });
        if (id == "reedstop") return pick ({ "Trumpet", "Clarinet", "Oboe" });
        if (id == "janinst") return pick ({ "All, by key", "Bass drum", "Cymbal", "Triangle", "Cannon" });
        if (id == "janmode") return pick ({ "Keys", "Barrels" });
        if (id == "idle") return pick ({ "On", "Off" });
        if (id == "grainsync") return pick ({ "Free", "1/32", "1/16", "1/8", "1/4", "1/2" });
        if (id == "pendsync") return pick ({ "Free", "1/4", "1/2", "1 bar", "2 bars", "4 bars", "8 bars" });
        if (id == "orrsync") return pick ({ "Free", "1 bar", "2 bars", "4 bars", "8 bars", "16 bars", "32 bars" });
        if (id == "orrmoves") return pick ({ "Tone", "Glass", "Material" });
        if (id == "strict") return pick ({ "Any language", "Latin" });
        if (id == "florid") return pick ({ "Plain", "Ornamented" });
        if (id == "syllable") return pick ({ "1/4", "1/8", "1/16" });
        if (id == "sing") return pick ({ "Off", "One voice", "Four voices" });
        if (id == "arktable") return pick ({ "Scale steps", "Kircher" });
        if (id == "seqmode") return pick ({ "In turn", "By dice", "Waltz" });
        if (id == "voices") return pick ({ "4", "6", "8", "12", "16" });
        if (id == "temper") return pick ({ "Equal", "Kirnberger III", "Werckmeister III", "Meantone", "Vallotti", "Young", "Pythagorean" });
        return String (v);
    }

    void RowLook::drawLinearSlider (Graphics&, int, int, int, int, float, float, float, Slider::SliderStyle, Slider&) {}

    //==========================================================================
    // Every setting has one form: its name and value on the first line; below, an arrow at each end and a
    // track between them, ticked at each step, filled up to the index. Continuous settings step by 0.5 of
    // 10; settings with set positions step from one position to the next. Drag or click the track, or
    // click an arrow. Option-click resets, double-click types a value, right-click for MIDI learn.
    Row::Row (AudioProcessorValueTreeState& apvts, const String& id, const String& l)
        : label (l), paramId (id)
    {
        param = apvts.getParameter (id);
        state = &apvts;
        if (param != nullptr)
        {
            const auto& rg = param->getNormalisableRange();
            if ((rg.interval >= 1.0f && rg.end - rg.start <= 16.0f) || steppedById (id))
            {
                stepLo = roundToInt (rg.start);
                steps = roundToInt (rg.end - rg.start) + 1;
            }
            attachment = std::make_unique<ParameterAttachment> (*param, [this] (float) { repaint(); });
            attachment->sendInitialUpdate();
        }
        setRepaintsOnMouseActivity (true);
    }

    Row::~Row() { attachment.reset(); }

    bool Row::isChoice() const { return steps > 0; }

    // positions on the track: 21 for a continuous setting (0 to 10 by 0.5), one per step otherwise
    int Row::positions() const { return steps > 0 ? steps : 21; }

    int Row::stepNow() const
    {
        if (param == nullptr) return 0;
        if (steps > 0) return jlimit (0, steps - 1, roundToInt (param->convertFrom0to1 (param->getValue())) - stepLo);
        return roundToInt (param->getValue() * 20.0f);
    }

    void Row::setStep (int i)
    {
        if (param == nullptr) return;
        i = jlimit (0, positions() - 1, i);
        const float v = steps > 0 ? param->convertTo0to1 ((float) (stepLo + i)) : (float) i / 20.0f;
        param->setValueNotifyingHost (v);
        repaint();
    }

    // continuous settings: a plain slider across the row; stepped settings: an arrow at each end, the steps between
    Rectangle<float> Row::trackArea() const { return getLocalBounds().toFloat().withTrimmedTop (13.0f).withHeight (9.0f).reduced (steps > 0 ? 16.0f : 3.0f, 0.0f); }

    int Row::positionAt (float x) const
    {
        const auto t = trackArea();
        const int n = positions();
        if (n <= 1) return 0;
        if (steps > 0 && steps <= 12) return jlimit (0, n - 1, (int) ((x - t.getX()) / (t.getWidth() / (float) n)));   // cells
        return jlimit (0, n - 1, roundToInt ((x - t.getX()) / t.getWidth() * (float) (n - 1)));
    }

    void Row::mouseDoubleClick (const MouseEvent& e) { if (! isChoice() && e.position.y < 13.0f) typeValue(); }

    void Row::typeValue()
    {
        if (param == nullptr || isChoice()) return;
        entry = std::make_unique<TextEditor>();
        entry->setFont (sans (11.0f));
        entry->setJustification (Justification::centredRight);
        entry->setColour (TextEditor::backgroundColourId, col::inset);
        entry->setColour (TextEditor::textColourId, col::text);
        entry->setColour (TextEditor::outlineColourId, col::edge);
        entry->setColour (TextEditor::focusedOutlineColourId, col::accent);
        entry->setText (valueText(), false);
        entry->selectAll();
        entry->setBounds (getLocalBounds().withHeight (13).removeFromRight (48));
        addAndMakeVisible (*entry);
        entry->grabKeyboardFocus();
        auto done = [this] (bool apply)
        {
            if (entry == nullptr) return;
            if (apply)
            {
                const float v = jlimit (0.0f, 10.0f, std::round (entry->getText().retainCharacters ("0123456789.").getFloatValue() * 2.0f) / 2.0f);
                param->beginChangeGesture(); param->setValueNotifyingHost (v / 10.0f); param->endChangeGesture();
            }
            MessageManager::callAsync ([sp = SafePointer<Row> (this)] { if (sp) { sp->entry.reset(); sp->repaint(); } });
        };
        entry->onReturnKey = [done] { done (true); };
        entry->onEscapeKey = [done] { done (false); };
        entry->onFocusLost = [done] { done (false); };
    }

    void Row::showMenu()
    {
        if (param == nullptr || state == nullptr) return;
        auto* proc = dynamic_cast<HyaloProcessor*> (&state->processor);
        if (proc == nullptr) return;
        int index = -1;
        for (size_t k = 0; k < HyaloProcessor::paramDefs().size(); ++k) if (paramId == HyaloProcessor::paramDefs()[k].id) index = (int) k;
        if (index < 0) return;
        const int cc = proc->ccFor (index);
        PopupMenu m;
        m.addItem (1, "Learn MIDI controller");
        m.addItem (2, cc >= 0 ? "Forget controller " + String (cc) : String ("No controller"), cc >= 0);
        m.addItem (3, "Reset to default");
        m.addItem (4, "Keep when throwing dice", true, proc->isLocked (paramId));
        m.showMenuAsync (PopupMenu::Options().withTargetComponent (this), [proc, index, cc, sp = SafePointer<Row> (this)] (int r)
        {
            if (! sp) return;
            if (r == 4) { proc->toggleLock (sp->paramId); sp->repaint(); }
            if (r == 1) proc->learnParam.store (index);
            if (r == 2 && cc >= 0) proc->ccMap[(size_t) cc].store (0);
            if (r == 3) { auto* p = sp->param; p->beginChangeGesture(); p->setValueNotifyingHost (p->getDefaultValue()); p->endChangeGesture(); }
        });
    }

    void Row::mouseDown (const MouseEvent& e)
    {
        if (param == nullptr) return;
        if (e.mods.isPopupMenu()) { showMenu(); return; }
        if (e.mods.isAltDown()) { param->beginChangeGesture(); param->setValueNotifyingHost (param->getDefaultValue()); param->endChangeGesture(); repaint(); return; }
        const auto t = trackArea();
        param->beginChangeGesture();
        gesture = true;
        if (steps > 0 && e.position.x < t.getX())          { pressedSide = -1; setStep (stepNow() - 1); }
        else if (steps > 0 && e.position.x > t.getRight()) { pressedSide = 1;  setStep (stepNow() + 1); }
        else if (e.position.y >= 11.0f)        { dragging = true; setStep (positionAt (e.position.x)); }
        pressedAt = Time::getMillisecondCounter();
        repaint();
    }

    void Row::mouseDrag (const MouseEvent& e) { if (dragging) setStep (positionAt (e.position.x)); }

    void Row::mouseUp (const MouseEvent&)
    {
        if (gesture && param != nullptr) param->endChangeGesture();
        gesture = dragging = false; pressedSide = 0; repaint();
    }

    void Row::resized() {}

    // What a setting needs before it can be heard, as an instruction naming the control to change
    static String inactiveWhy (AudioProcessorValueTreeState& s, const String& id)
    {
        auto v = [&s] (const char* p) { auto* a = s.getRawParameterValue (p); return a != nullptr ? a->load() : 1.0f; };
        auto off = [&v] (const char* p) { return v (p) < 0.001f; };
        const bool bell = ! (v ("morph") > 0.98f && off ("laybell"));
        if ((id == "chladni" || id == "chexp" || id == "shell" || id == "water") && ! bell) return "the body has no glass bell";
        if (id == "chexp" && off ("chladni")) return "Bowl modes is at 0";
        if (id == "stiffness" && (v ("morph") < 0.02f || v ("morph") > 1.98f) && off ("laymemb")) return "the body has no water membrane";
        if (id == "driftrate" && off ("drift")) return "Drift is at 0";
        if (id == "swell" && off ("overlvl")) return "Overtone level is at 0";
        if ((id == "choirs" || id == "pluckpos" || id == "quill" || id == "buff" || id == "lute") && off ("jacklvl")) return "Level is at 0";
        if ((id == "tinehard" || id == "tinedecay") && off ("comblvl") && off ("combstyle")) return "Level and Bell level are at 0";
        if ((id == "pipereg" || id == "pipeflue" || id == "chiff" || id == "pipespeech" || id == "pedal") && off ("pipelvl")) return "Level is at 0";
        if (id == "bellows" && off ("pipelvl") && off ("trumpet")) return "Level and Reed level are at 0";
        if (id == "reedstop" && off ("trumpet")) return "Reed level is at 0";
        if ((id == "janinst" || id == "janmode") && off ("janissary")) return "Percussion level is at 0";
        if ((id == "acttype" || id == "actvar") && off ("actlvl")) return "Level is at 0";
        if (id == "idle" && off ("bglvl") && off ("roomtone")) return "Running noise and Room tone are at 0";
        if ((id == "space" || id == "revdecay") && off ("revmix")) return "Level is at 0";
        if ((id == "echotype" || id == "echodiv" || id == "echotime" || id == "echowarp") && off ("echo")) return "Echo level is at 0";
        if (id == "echotime" && v ("echodiv") > 0.5f) return "Echo sync is set to a note value";
        if ((id == "grainms" || id == "density" || id == "scatter" || id == "gpitch" || id == "freeze" || id == "grainsync") && off ("sand")) return "Level is at 0";
        if (id == "grainms" && v ("grainsync") > 0.5f) return "Grain length sync is set to a note value";
        if ((id == "pendrate" || id == "pendlen" || id == "pendswing" || id == "pendsync") && off ("pendamt")) return "Level is at 0";
        if (id == "pendrate" && v ("pendsync") > 0.5f) return "Rate sync is set to a note value";
        if ((id == "orryear" || id == "orrsync" || id == "orrmoves") && off ("orramt")) return "Level is at 0";
        if (id == "orryear" && v ("orrsync") > 0.5f) return "Cycle sync is set to a note value";
        if ((id == "dronenote" || id == "droneoct" || id == "dronefifth" || id == "dronewidth" || id == "dronedepth" || id == "dronefollow") && off ("dronelvl")) return "Level is at 0";
        if (id == "dronewidth" && v ("dronefifth") < 0.5f) return "Add fifth is off";
        if (id == "dronenote" && v ("dronefollow") > 0.5f) return "Follow keys is on";
        if (id == "chance" && v ("seqmode") > 0.5f) return "Step order is By dice";
        if (id == "latch" && v ("figures") < 0.5f && v ("seqmode") < 1.5f) return "Arpeggiator is off";
        if (id == "dicebias" && v ("seqmode") < 0.5f) return "Step order is In turn";
        if (id == "shift" && v ("seqmode") > 0.5f) return "Step order is By dice";
        if ((id == "strict" || id == "florid" || id == "syllable") && off ("arkdepth") && v ("sing") < 0.5f) return "Level is at 0 and Singing is off";
        return {};
    }

    void Row::refreshActive()
    {
        if (state == nullptr) return;
        const auto w = inactiveWhy (*state, paramId);
        int by = 0;
        static const char* modIds[10] = { "pressure", "moisture", "grit", "bowspeed", "morph", "chladni", "resonance", "bray", "vowel", "swell" };
        if (auto* proc = dynamic_cast<HyaloProcessor*> (&state->processor))
            for (int k = 0; k < 10; ++k) if (paramId == modIds[k] && std::abs (proc->uiMod[(size_t) k].load()) > 1.0e-3f) by = proc->uiModBy[(size_t) k].load();
        // the mover is held for two seconds after it was last seen, so the help line does not flicker
        const auto now = Time::getMillisecondCounter();
        if (by != 0) { movedBy = by; movedSeen = now; }
        else if (now - movedSeen > 2000) movedBy = 0;
        if (w == why) return;
        why = w;
        applyAlpha();
        repaint();
    }

    String Row::movedByText() const
    {
        StringArray who;
        if (movedBy & 1) who.add ("Barrels");
        if (movedBy & 2) who.add ("Pendulum");
        if (movedBy & 4) who.add ("Orrery");
        if (movedBy & 8) who.add ("Treadle pulse (Spindle)");
        return who.isEmpty() ? String() : "Moved now by " + who.joinIntoString (" and ") + ".";
    }

    String Row::valueText() const
    {
        if (param == nullptr) return {};
        if (isChoice()) return stepName (paramId, stepLo + stepNow());
        const float x = (float) stepNow() / 2.0f;
        return String (x, std::fmod (x, 1.0f) == 0.0f ? 0 : 1);
    }

    void Row::paint (Graphics& g)
    {
        const auto top = getLocalBounds().toFloat().withHeight (13.0f);
        hy::label (g, label, top, Justification::centredLeft, col::label, sans (11.0f));
        if (state != nullptr)
            if (auto* pr = dynamic_cast<HyaloProcessor*> (&state->processor); pr != nullptr && pr->isLocked (paramId))
                hy::label (g, "kept", top.withTrimmedLeft ((float) GlyphArrangement::getStringWidthInt (sans (11.0f), label) + 6.0f).withWidth (40.0f), Justification::centredLeft, col::faint, sans (9.0f));
        hy::label (g, valueText(), top, Justification::centredRight, col::text, sans (11.0f));

        const auto t = trackArea();
        const int n = positions(), now = stepNow();
        const bool pressing = pressedSide != 0 && Time::getMillisecondCounter() - pressedAt < 400;
        const auto mp = isMouseOver() ? getMouseXYRelative().toFloat() : Point<float> (-1.0f, -1.0f);
        const float cy = t.getCentreY();
        for (int side = -1; side <= 1 && steps > 0; side += 2)
        {
            const auto b = Rectangle<float> (side < 0 ? 0.0f : (float) getWidth() - 14.0f, t.getY(), 14.0f, t.getHeight());
            const bool down = pressing && pressedSide == side;
            if (down) { g.setColour (col::text.withAlpha (0.18f)); g.fillRect (b); }
            const float cx = b.getCentreX(), d = (float) side;
            Path chev; chev.startNewSubPath (cx - 2.0f * d, cy - 3.5f); chev.lineTo (cx + 2.0f * d, cy); chev.lineTo (cx - 2.0f * d, cy + 3.5f);
            const bool canMove = side < 0 ? now > 0 : now < n - 1;
            g.setColour (! canMove ? col::faint : (b.contains (mp) || down) ? col::mark : col::text);
            g.strokePath (chev, PathStrokeType (1.6f, PathStrokeType::mitered, PathStrokeType::butt));
        }
        // the track: a slot filled up to the index, a tick at each step (at each whole number for 0 to 10)
        const float x0 = t.getX(), x1 = t.getRight();
        const bool cells = steps > 0 && steps <= 12;
        const float cw = (x1 - x0) / (float) n;
        const float px = cells ? x0 + cw * ((float) now + 0.5f) : x0 + (x1 - x0) * (float) now / (float) (n - 1);
        // the slot is cut into the plate: shadow on its upper edge, light on its lower
        g.setColour (col::slot); g.fillRect (Rectangle<float> (x0, cy - 1.5f, x1 - x0, 3.0f));
        g.setColour (Colours::black.withAlpha (0.3f)); g.fillRect (Rectangle<float> (x0, cy - 1.5f, x1 - x0, 1.0f));
        g.setColour (Colours::white.withAlpha (0.35f)); g.fillRect (Rectangle<float> (x0, cy + 1.5f, x1 - x0, 1.0f));
        g.setColour (look.accent); g.fillRect (Rectangle<float> (x0, cy - 1.0f, px - x0, 2.5f));
        g.setColour (col::faint);
        if (cells) for (int i = 1; i < n; ++i) g.fillRect (Rectangle<float> (std::round (x0 + cw * (float) i), cy - 3.5f, 1.0f, 7.0f));
        else for (int i = 0; i <= 10; ++i) g.fillRect (Rectangle<float> (std::round (x0 + (x1 - x0) * (float) i / 10.0f), cy + 2.5f, 1.0f, i % 5 == 0 ? 2.5f : 1.0f));
        // the index: a small raised cap that throws a shadow to its lower right
        const auto cap = Rectangle<float> (std::round (px) - 2.0f, cy - 5.0f, 4.0f, 10.0f);
        g.setColour (Colours::black.withAlpha (0.25f)); g.fillRect (cap.translated (1.0f, 1.0f));
        const auto capC = t.expanded (0.0f, 3.0f).contains (mp) || dragging ? col::mark : col::index;
        g.setGradientFill (ColourGradient (capC.brighter (0.35f), 0.0f, cap.getY(), capC.darker (0.2f), 0.0f, cap.getBottom(), false));
        g.fillRect (cap);
    }

    //==========================================================================
    ArkField::ArkField()
    {
        setWantsKeyboardFocus (false);
        setMouseClickGrabsKeyboardFocus (false);
        setReturnKeyStartsNewLine (false);
        onReturnKey = [this] { release(); };
        onEscapeKey = [this] { release(); };
    }

    void ArkField::mouseDown (const MouseEvent& e)
    {
        setWantsKeyboardFocus (true);
        grabKeyboardFocus();
        TextEditor::mouseDown (e);
    }

    void ArkField::focusLost (FocusChangeType t)
    {
        TextEditor::focusLost (t);
        setWantsKeyboardFocus (false);
        if (onCommit) onCommit();
    }

    void ArkField::release()
    {
        setWantsKeyboardFocus (false);
        giveAwayKeyboardFocus();
        if (onCommit) onCommit();
    }

    void beginP (AudioProcessorValueTreeState& s, const char* id) { if (auto* p = s.getParameter (id)) p->beginChangeGesture(); }
    void endP   (AudioProcessorValueTreeState& s, const char* id) { if (auto* p = s.getParameter (id)) p->endChangeGesture(); }
    void setP   (AudioProcessorValueTreeState& s, const char* id, float v)
    {
        if (auto* p = s.getParameter (id)) p->setValueNotifyingHost (p->convertTo0to1 (p->getNormalisableRange().snapToLegalValue (v)));
    }

    //==========================================================================
    Segmented::Segmented (StringArray i, int sel) : selected (sel), items (std::move (i)) {}

    void Segmented::paint (Graphics& g)
    {
        auto r = getLocalBounds().toFloat();
        drawInset (g, r);
        const float w = (r.getWidth() - 4.0f) / (float) items.size();
        for (int i = 0; i < items.size(); ++i)
        {
            auto b = Rectangle<float> (r.getX() + 2.0f + w * (float) i, r.getY() + 2.0f, w - 2.0f, r.getHeight() - 4.0f);
            if (i == selected)
            {
                drawSelected (g, b);
            }
            hy::label (g, items[i], b, Justification::centred, i == selected ? col::text : col::mid, sans (11.0f));
        }
    }

    void Segmented::mouseDown (const MouseEvent& e)
    {
        const int i = jlimit (0, items.size() - 1, (int) (e.position.x / ((float) getWidth() / (float) items.size())));
        selected = i; repaint();
        if (onChange) onChange (i);
    }
}

using namespace hy;

//==============================================================================
// Glass: end-on view of the nested rims, the sounding notes, their partials
static float rimRadius (int note) { return jlimit (18.0f, 132.0f, 128.0f - (float) (note - 52) * 2.9f); }

// how much of each body sounds: nearness to the Class setting or its own layer, whichever is more,
// as shares of one
static void bodyShares (const HyaloProcessor& p, float* w)
{
    static const char* lay[4] = { "laybell", "laymemb", "layrod", "laytongue" };
    const float morph = p.param ("morph");
    float sum = 0.0f;
    for (int i = 0; i < 4; ++i) { w[i] = jmax (0.0f, 1.0f - std::abs (morph - (float) i), p.param (lay[i])); sum += w[i]; }
    for (int i = 0; i < 4; ++i) w[i] /= jmax (0.001f, sum);
}

static std::vector<float> partialRatios (const HyaloProcessor& p, int count)
{
    const float thick = p.param ("thickness"), pres = p.param ("pressure");
    const float chl = p.param ("chladni"), pex = p.param ("chexp");
    static const float merc[8] = { 1.0f, 1.59f, 2.14f, 2.30f, 2.65f, 2.92f, 3.16f, 3.50f };
    float w[4];
    bodyShares (p, w);
    std::vector<float> out;
    const float B = thick * (0.15f + 0.85f * pres) * 0.0012f;
    for (int k = 0; k < count; ++k)
    {
        const float n = (float) (k + 1);
        const float glassH = n * std::sqrt (1.0f + B * (n * n - 1.0f));
        const float glass = (1.0f - chl) * glassH + chl * std::pow ((n + 1.0f) / 2.0f, pex) / std::pow (1.0f, pex);
        const float spring = n * (1.0f + 0.012f * (n - 1.0f));
        out.push_back (w[0] * glass + w[1] * merc[k] + w[2] * spring + w[3] * n);
    }
    return out;
}

void GlassView::paint (Graphics& g)
{
    auto full = getLocalBounds().toFloat();
    drawRaised (g, full);
    auto wellR = full.reduced (12.0f, 0.0f).withTrimmedTop (30.0f).withTrimmedBottom (12.0f);   // the modules' margins and title band
    drawWell (g, wellR);
    int sounding = 0;
    for (size_t i = 0; i < HyaloProcessor::numVoices; ++i) if (proc.uiNote[i].load() >= 0) ++sounding;
    label (g, "Voices", { 12, 4, 300, 20 }, Justification::centredLeft, col::text, gothic (19.0f));
    juce::ignoreUnused (sounding);
    Graphics::ScopedSaveState save (g);
    g.reduceClipRegion (wellR.toNearestInt());
    g.setOrigin (wellR.getTopLeft().toInt());
    auto r = wellR.withPosition (0, 0);
    const Point<float> c (190.0f, r.getCentreY());
    const int temper = roundToInt (proc.param ("temper")), home = roundToInt (proc.param ("homekey"));

    g.setColour (col::wFaint);
    for (int n = 52; n <= 88; n += 2)
        g.strokePath (circle (c, rimRadius (n)), PathStrokeType (0.75f));

    // A rose-engine figure (the ornamental lathe of the period's watch dials and snuffboxes) cut from
    // the whole setting: each line is a ring pushed out by two rosettes. Lobes of the first: the
    // overtone; of the second: the glass's mode (Chladni); their depth: drift and resonance; the twist
    // from line to line: pressure against moisture; squared toward the reed, softened toward mercury.
    // The stops cut their own rosettes over it: jacks in twelve lobes, the comb in fine teeth, the
    // pipes as a slow wave. It turns with the barrels' position when they run.
    {
        const float sw = proc.param ("swell"), chl = proc.param ("chladni"), dr = proc.param ("drift"), rs = proc.param ("resonance");
        const float pr = proc.param ("pressure"), mo = proc.param ("moisture"), mp = proc.param ("morph");
        const float jl = proc.eff ("jacklvl"), cl = proc.eff ("comblvl"), pl = proc.eff ("pipelvl");
        // the spindle turns at the bow speed (Franklin's treadle drove it at about one turn a second); with the
        // barrels running the figure also follows their position. It swells a little with the sound.
        const float dt = jlimit (0.0f, 0.1f, time - lastTime);
        lastTime = time;
        this->turn = std::fmod (this->turn + dt * (0.15f + 1.2f * proc.param ("bowspeed")), MathConstants<float>::twoPi);
        const float turn = this->turn + (proc.param ("barrels") > 0.5f ? (float) std::fmod (proc.uiPpq.load() * 0.125, 1.0) * MathConstants<float>::twoPi : 0.0f);
        const float swellK = 1.0f + 2.5f * jlimit (0.0f, 0.4f, jmax (proc.uiPeakL.load(), proc.uiPeakR.load()));
        const int k1 = jmax (2, roundToInt (sw) * 2), k2 = 3 + roundToInt (4.0f * chl);
        const float a1 = (0.025f + 0.08f * dr) * swellK, a2 = (0.015f + 0.06f * rs) * swellK, twist = 0.04f + 0.25f * (pr - mo + 1.0f) * 0.5f;
        const float squ = jlimit (0.0f, 1.0f, mp - 2.0f), soft = jmax (0.0f, 1.0f - std::abs (mp - 1.0f));
        const float rIn = rimRadius (52), rOut = rimRadius (88);
        auto rosette = [&] (int lines, float r0, float r1, std::function<float (float, int)> f, Colour cl, float width)
        {
            g.setColour (cl);
            for (int L = 0; L < lines; ++L)
            {
                const float Rb = r0 + (r1 - r0) * (float) L / (float) jmax (1, lines - 1);
                Path p;
                for (int s2 = 0; s2 <= 720; ++s2)
                {
                    const float t = (float) s2 / 720.0f * MathConstants<float>::twoPi;
                    const float rr = Rb * (1.0f + f (t, L));
                    const Point<float> q (c.x + rr * std::cos (t + turn), c.y + rr * std::sin (t + turn));
                    if (s2 == 0) p.startNewSubPath (q); else p.lineTo (q);
                }
                p.closeSubPath();
                g.strokePath (p, PathStrokeType (width));
            }
        };
        rosette (18, rIn, rOut, [&] (float t, int L)
        {
            float x = a1 * std::sin ((float) k1 * t + (float) L * twist) + a2 * std::sin ((float) k2 * t - (float) L * twist * 1.5f);
            x = x * (1.0f - 0.5f * soft) + squ * 0.6f * a1 * (std::sin ((float) k1 * t + (float) L * twist) > 0.0f ? 1.0f : -1.0f);
            return x;
        }, col::ink.withAlpha (0.2f), 0.7f);
        if (jl > 0.01f) rosette (6, rIn, rOut, [&] (float t, int L) { return 0.06f * jl * std::sin (12.0f * t + (float) L * 0.5f); }, col::accent.withAlpha (0.25f), 0.7f);
        if (cl > 0.01f) rosette (4, rIn * 1.2f, rOut * 0.9f, [&] (float t, int) { return 0.02f * cl * std::sin (48.0f * t); }, col::accent.withAlpha (0.2f), 0.7f);
        if (pl > 0.01f) rosette (5, rIn, rOut, [&] (float t, int L) { return 0.05f * pl * std::sin (3.0f * t + (float) L * 1.2f); }, col::accent.withAlpha (0.3f), 0.7f);
    }

    struct V { int note; float level; int source; };
    std::vector<V> vs;
    for (size_t i = 0; i < HyaloProcessor::numVoices; ++i)
    {
        // only notes that can be heard: a voice still fading below -60 dB is left out
        const int n = proc.uiNote[i].load();
        if (n >= 0 && proc.uiLevel[i].load() > 0.001f) vs.push_back ({ n, proc.uiLevel[i].load(), proc.uiSource[i].load() });
    }
    if (vs.size() > 8) vs.resize (8);   // the table holds eight
    std::sort (vs.begin(), vs.end(), [] (const V& a, const V& b) { return a.note < b.note; });

    // Each sounding note is drawn as its body: a glass rim bending in its mode (more nodes with the
    // Chladni setting, less bending when thicker), a mercury surface rippling at its stiffness, a spring
    // coiled round, a reed tongue swinging in its slot. Blends between materials are drawn between.
    const float grit = proc.param ("grit"), thick = proc.param ("thickness");
    const float stiff = proc.param ("stiffness"), chl = proc.param ("chladni");
    float w[4];
    bodyShares (proc, w);
    for (size_t i = 0; i < vs.size(); ++i)
    {
        const auto& v = vs[i];
        const float R = rimRadius (v.note), lv = jlimit (0.0f, 1.0f, v.level * 6.0f);
        const float a = (0.012f + 0.05f * lv) * (1.35f - 0.7f * thick), ph = -1.55f + 0.08f * std::sin (time * 0.9f + (float) i * 1.7f);
        const float modeN = 2.0f + std::round (3.0f * chl);
        const auto colour = rimColour (v.note);
        auto body = [&] (float amp, float k, float phase)
        {
            Path p;
            for (int s = 0; s <= 360; ++s)
            {
                const float t = (float) s / 360.0f * MathConstants<float>::twoPi;
                // glass: rim mode
                const float rg = R * (1.0f + amp * std::cos (k * (t - phase)));
                // mercury: travelling surface ripples, finer when stiffer
                const float ripples = 8.0f + std::round (14.0f * stiff);
                const float rm = R * (1.0f + amp * 0.45f * std::sin (ripples * t - time * 4.0f) * (0.6f + 0.4f * std::cos (2.0f * (t - phase))));
                // spring: the ring wound as a coil
                const float coil = 36.0f, rs = R + 4.0f * std::cos (coil * t + time * 2.0f);
                const float ts = t + 0.035f * std::sin (coil * t + time * 2.0f);
                // free reed: squared slot with the tongue flapping on the finger side
                const float pw = 6.0f, sq = R / std::pow (std::pow (std::abs (std::cos (t)), pw) + std::pow (std::abs (std::sin (t)), pw), 1.0f / pw) * 0.92f;
                const float rr2 = sq * (1.0f + amp * 1.6f * std::exp (-6.0f * (1.0f - std::cos (t - phase))) * std::sin (time * 14.0f));
                const float tt = w[2] * ts + (1.0f - w[2]) * t;
                const float rr = w[0] * rg + w[1] * rm + w[2] * rs + w[3] * rr2;
                const Point<float> q (c.x + rr * std::cos (tt), c.y + rr * std::sin (tt));
                if (s == 0) p.startNewSubPath (q); else p.lineTo (q);
            }
            p.closeSubPath();
            return p;
        };
        g.setColour (colour.withAlpha (0.35f));
        g.strokePath (body (a * (0.4f + grit), modeN + 1.0f, ph + 0.3f), PathStrokeType (0.9f));
        g.setColour (colour.withAlpha (0.45f + 0.55f * lv));
        g.strokePath (body (a, modeN, ph), PathStrokeType (1.5f));
    }
    g.setColour (col::wMid);
    g.strokePath (circle (c, 9.0f), PathStrokeType (1.25f));
    g.fillPath (circle (c, 2.5f));


    // note table
    const float tx = r.getWidth() - 360.0f - 12.0f;
    auto head = sans (10.0f);
    label (g, "Note", { tx, 16, 60, 14 }, Justification::centredLeft, col::wMid, head);
    label (g, "Hz", { tx + 60, 16, 60, 14 }, Justification::centredRight, col::wMid, head);
    label (g, "Cents", { tx + 130, 16, 60, 14 }, Justification::centredRight, col::wMid, head);
    label (g, "Level", { tx + 200, 16, 60, 14 }, Justification::centredRight, col::wMid, head);
    label (g, "Source", { tx + 270, 16, 90, 14 }, Justification::centredRight, col::wMid, head);
    static const String by[4] = { "Keys", "Barrels", "Ark", "W" + String (CharPointer_UTF8 ("\xc3\xbc")) + "rfelspiel" };
    const bool scala = proc.scalaName().isNotEmpty();
    g.setColour (col::wFaint); g.drawHorizontalLine (36, tx, tx + 360.0f);
    static const char* names[12] = { "C", "C#", "D", "Eb", "E", "F", "F#", "G", "Ab", "A", "Bb", "B" };
    if (vs.empty())
        label (g, "n/a", { tx, 46, 200, 14 }, Justification::centredLeft, col::wMid, sans (11.0f));
    for (size_t i = 0; i < vs.size(); ++i)
    {
        const auto& v = vs[i];
        const float y = 40.0f + 18.0f * (float) i;
        const double et = 440.0 * std::pow (2.0, (v.note - 69) / 12.0);
        const float cents = scala ? (float) (1200.0 * std::log2 (proc.keyHz (v.note) / et)) : centsFor (v.note, temper, home);
        const double hz = scala ? proc.keyHz (v.note) : et * std::pow (2.0, cents / 1200.0);
        g.setColour (rimColour (v.note)); g.fillPath (circle ({ tx + 4, y + 7 }, 4.0f));
        label (g, String (names[v.note % 12]) + String (v.note / 12 - 1), { tx + 14, y, 50, 14 }, Justification::centredLeft, col::wText, mono (11.0f));
        label (g, String (hz, 1), { tx + 60, y, 60, 14 }, Justification::centredRight, col::wText, mono (11.0f));
        label (g, (cents >= 0 ? "+" : "") + String (cents, 1), { tx + 130, y, 60, 14 }, Justification::centredRight, col::wText, mono (11.0f));
        g.setColour (col::wFaint); g.fillRect (tx + 210.0f, y + 5.5f, 50.0f, 3.0f);
        g.setColour (col::wMid);   g.fillRect (tx + 210.0f, y + 5.5f, 50.0f * jlimit (0.0f, 1.0f, v.level * 6.0f), 3.0f);
        label (g, by[jlimit (0, 3, v.source)], { tx + 270, y, 90, 14 }, Justification::centredRight, col::wText, sans (11.0f));
    }

    // partials, log frequency 100 Hz to 8 kHz
    const float lx0 = tx, lx1 = tx + 360.0f, ly0 = r.getBottom() - 34.0f;
    auto lx = [&] (double hz) { return lx0 + (lx1 - lx0) * (float) (std::log (hz / 100.0) / std::log (80.0)); };
    label (g, "Partials", { tx, ly0 - 94, 100, 14 }, Justification::centredLeft, col::wMid, head);
    g.setColour (col::wFaint); g.drawHorizontalLine ((int) ly0, lx0, lx1);
    for (int hz : { 100, 200, 500, 1000, 2000, 5000 })
    {
        g.setColour (col::wFaint); g.drawVerticalLine ((int) lx (hz), ly0, ly0 + 4);
        label (g, hz >= 1000 ? String (hz / 1000) + "k" : String (hz), { lx (hz) - 20, ly0 + 6, 40, 12 }, Justification::centred, col::wMid, mono (9.0f));
    }
    // the partials of every sounding note summed into one spectrum: 60 bands, a bar for each band
    const auto ratios = partialRatios (proc, 8);
    constexpr int nb = 60;
    float band[nb] = {};
    for (const auto& v : vs)
    {
        const double f0 = 440.0 * std::pow (2.0, (v.note - 69) / 12.0 + centsFor (v.note, temper, home) / 1200.0);
        for (size_t k = 0; k < ratios.size(); ++k)
        {
            const double hz = f0 * ratios[k];
            if (hz < 100.0 || hz >= 8000.0) continue;
            const int b = jlimit (0, nb - 1, (int) (nb * std::log (hz / 100.0) / std::log (80.0)));
            band[b] = jmax (band[b], jlimit (0.0f, 1.0f, v.level * 6.0f) / std::pow ((float) k + 1.0f, 0.55f));
        }
    }
    const float bw = (lx1 - lx0) / (float) nb;
    g.setColour (col::wText.withAlpha (0.85f));
    for (int b = 0; b < nb; ++b)
        if (band[b] > 0.0f)
            g.fillRect (Rectangle<float> (lx0 + bw * (float) b + 0.5f, ly0 - 70.0f * band[b], bw - 1.0f, 70.0f * band[b]));
}

void GlassView::mouseDown (const MouseEvent& e)
{
    const Point<float> c (200.0f, 30.0f + ((float) getHeight() - 40.0f) * 0.5f);
    const float r = e.position.getDistanceFrom (c);
    if (r < 16.0f || r > 136.0f) return;
    heldNote = jlimit (40, 96, roundToInt (52.0f + (128.0f - r) / 2.9f));
    pressAtDown = proc.param ("pressure");
    beginP (proc.apvts, "pressure");
    proc.keyboardState.noteOn (1, heldNote, 0.8f);
}

void GlassView::mouseDrag (const MouseEvent& e)
{
    if (heldNote < 0) return;
    setP (proc.apvts, "pressure", jlimit (0.0f, 1.0f, pressAtDown + (float) e.getDistanceFromDragStartX() / 300.0f));
}

void GlassView::mouseUp (const MouseEvent&)
{
    if (heldNote < 0) return;
    proc.keyboardState.noteOff (1, heldNote, 0.0f);
    endP (proc.apvts, "pressure");
    heldNote = -1;
}

//==============================================================================
static double besselJ (int nu, double x)
{
    double fct = 1; for (int q = 1; q <= nu; ++q) fct *= q;
    double term = std::pow (x / 2, nu) / fct, s = 0;
    for (int k = 0; k < 40; ++k) { if (k > 0) term *= -(x * x / 4) / (k * (k + nu)); s += term; }
    return s;
}

BodyPanel::BodyPanel (HyaloProcessor& p)
    : proc (p), material (p.apvts, "morph", "Blend")
{
    addAndMakeVisible (material);
    material.setStacked (true);
    for (auto [id, l] : { std::pair<const char*, const char*> { "chladni", "Bowl modes" }, { "chexp", "Mode spread" },
                          { "thickness", "Wall thickness" }, { "stiffness", "Tension" }, { "vowel", "Vowel" },
                          { "shell", "Shell modes" }, { "water", "Water" } })
    {
        rows.push_back (std::make_unique<Row> (p.apvts, id, l));
        rows.back()->setStacked (true);
        addAndMakeVisible (*rows.back());
    }

}

// The figure of the body's current mode, drawn the way Chladni made them visible: sand gathers on the
// lines that stay still. Glass is a bell (nodal diameters and a circle), mercury a membrane (nodal circles
// at the zeros of J0), the spring a coil (nodes along it), the free reed a tongue clamped at one end.
static double besselZero (int nu, int k)
{
    int found = 0; double prev = besselJ (nu, 0.5), x = 0.5;
    for (x = 0.55; x < 60.0; x += 0.05)
    {
        const double v = besselJ (nu, x);
        if ((v < 0) != (prev < 0) && ++found == k)
        {
            double lo = x - 0.05, hi = x;
            for (int it = 0; it < 40; ++it) { const double mid = 0.5 * (lo + hi); if ((besselJ (nu, mid) < 0) == (besselJ (nu, lo) < 0)) lo = mid; else hi = mid; }
            return 0.5 * (lo + hi);
        }
        prev = v;
    }
    return x;
}

void BodyPanel::updateFigure()
{
    const float morph = proc.param ("morph"), chl = proc.param ("chladni"), stiff = proc.param ("stiffness");
    const int mat = jlimit (0, 3, roundToInt (morph));
    const int n = 2 + roundToInt (3.0f * chl), rings = 1 + roundToInt (2.0f * stiff), coilNodes = 2 * (2 + roundToInt (3.0f * chl)), reedMode = 2 + roundToInt (chl);
    const String key = String (mat) + ":" + String (n) + ":" + String (rings) + ":" + String (reedMode);
    if (key == figureKey) return;
    figureKey = key;
    sand.clear(); sandSize.clear();
    std::function<double (double, double)> U;
    std::function<bool (double, double)> inside = [] (double x, double y) { return x * x + y * y < 0.985; };
    if (mat == 0)
    {
        const double k = besselZero (n, 2);
        U = [n, k] (double x, double y) { return besselJ (n, k * std::sqrt (x * x + y * y)) * std::cos (n * std::atan2 (y, x)); };
        figureText = "Still lines on the glass: " + String (n) + " across";
    }
    else if (mat == 1)
    {
        const double k = besselZero (0, rings + 1);
        U = [k] (double x, double y) { return besselJ (0, k * std::sqrt (x * x + y * y)); };
        figureText = "Still lines on the water: " + String (rings) + (rings == 1 ? " ring" : " rings");
    }
    else if (mat == 2)
    {
        U = [coilNodes] (double x, double y) { return std::cos (coilNodes * 0.5 * std::atan2 (y, x)); };
        inside = [] (double x, double y) { const double r = std::sqrt (x * x + y * y); return std::abs (r - 0.68) < 0.12; };
        figureText = "Still points on the rod: " + String (coilNodes);
    }
    else
    {
        static const double bl[3] = { 1.875, 4.694, 7.855 }, sg[3] = { 0.734, 1.0185, 0.9992 };
        const int m = jlimit (1, 3, reedMode) - 1;
        U = [m] (double x, double) { const double u = (x + 0.9) / 1.8 * bl[m]; return std::cosh (u) - std::cos (u) - sg[m] * (std::sinh (u) - std::sin (u)); };
        inside = [] (double x, double y) { return std::abs (x) < 0.9 && std::abs (y) < 0.32; };
        figureText = "Reed vibrating in mode " + String (m + 1);
    }
    Random rnd (11);
    for (int i = 0; i < 60000 && sand.size() < 900; ++i)
    {
        const double x = 2 * rnd.nextDouble() - 1, y = 2 * rnd.nextDouble() - 1;
        if (! inside (x, y)) continue;
        const double e = 1e-3, u = U (x, y);
        const double gx = (U (x + e, y) - U (x - e, y)) / (2 * e), gy = (U (x, y + e) - U (x, y - e)) / (2 * e);
        if (std::abs (u) / (std::hypot (gx, gy) + 1e-9) < 0.016 * (0.4 + 0.6 * rnd.nextDouble()))
        {
            sand.push_back ({ (float) x, (float) y });
            sandSize.push_back (0.45f + 0.4f * rnd.nextFloat());
        }
    }
    figureMat = mat;
}

void BodyPanel::resized()
{
    auto r = getLocalBounds().reduced (12, 0);
    r.removeFromTop (30);
    tileArea = r.removeFromTop (90).toFloat();
    r.removeFromTop (8);
    material.setBounds (r.removeFromTop (22));      // rows 22 high and figures 8 above them, as in every module
    r.removeFromTop (8);
    const int rowPitch = 22;
    auto lower = r.removeFromTop ((int) rows.size() * rowPitch);
    chladniArea = lower.removeFromLeft (lower.getHeight()).toFloat();
    lower.removeFromLeft (12);
    for (auto& row : rows) row->setBounds (lower.removeFromTop (rowPitch));
}

// the layer bar of body k: the level at which that body sounds whatever the Class setting
Rectangle<float> BodyPanel::layerBar (int k) const
{
    const float w = (tileArea.getWidth() - 36.0f) / 4.0f;
    return { tileArea.getX() + (w + 12.0f) * (float) k, tileArea.getY() + 78.0f, w, 12.0f };
}

static const char* layerIds[4] = { "laybell", "laymemb", "layrod", "laytongue" };

void BodyPanel::mouseDown (const MouseEvent& e)
{
    for (int k = 0; k < 4; ++k)
        if (layerBar (k).contains (e.position)) { dragging = 10 + k; beginP (proc.apvts, layerIds[k]); mouseDrag (e); return; }
    dragging = tileArea.withHeight (60.0f).contains (e.position) ? 1 : chladniArea.contains (e.position) ? 2 : 0;
    if (dragging == 1) { beginP (proc.apvts, "morph"); }
    if (dragging == 2) { beginP (proc.apvts, "chladni"); beginP (proc.apvts, "chexp"); }
    mouseDrag (e);
}

void BodyPanel::mouseDrag (const MouseEvent& e)
{
    if (dragging == 1)
    {
        // tile centres are the pure materials, between them the blends
        const float w = (tileArea.getWidth() - 36.0f) / 4.0f;
        const float u = (e.position.x - tileArea.getX() - w * 0.5f) / (w + 12.0f);
        setP (proc.apvts, "morph", jlimit (0.0f, 3.0f, u));
    }
    else if (dragging >= 10)
    {
        const auto b = layerBar (dragging - 10);
        setP (proc.apvts, layerIds[dragging - 10], jlimit (0.0f, 1.0f, (e.position.x - b.getX()) / b.getWidth()));
    }
    else if (dragging == 2)
    {
        setP (proc.apvts, "chexp", jmap (jlimit (0.0f, 1.0f, (e.position.x - chladniArea.getX()) / chladniArea.getWidth()), 1.4f, 2.4f));
        setP (proc.apvts, "chladni", jlimit (0.0f, 1.0f, 1.0f - (e.position.y - chladniArea.getY()) / chladniArea.getHeight()));
    }
    repaint();
}

void BodyPanel::mouseUp (const MouseEvent&)
{
    if (dragging == 1) endP (proc.apvts, "morph");
    if (dragging == 2) { endP (proc.apvts, "chladni"); endP (proc.apvts, "chexp"); }
    if (dragging >= 10) endP (proc.apvts, layerIds[dragging - 10]);
    dragging = 0;
}

void BodyPanel::paint (Graphics& g)
{
    drawRaised (g, getLocalBounds().toFloat());
    label (g, "Material", { 12, 4, 200, 20 }, Justification::centredLeft, col::text, gothic (19.0f));

    const float morph = proc.param ("morph");
    const float w = (tileArea.getWidth() - 36.0f) / 4.0f;
    // Chladni's classes of sounding body (Die Akustik, Leipzig, 1802), each with the instrument it is taken from
    static const char* names[4] = { "Glass bell", "Water membrane", "Steel rod", "Free reed" };
    static const char* kinds[4] = { "", "", "", "" };
    for (int i = 0; i < 4; ++i)
    {
        auto t = Rectangle<float> (tileArea.getX() + (w + 12.0f) * (float) i, tileArea.getY(), w, 48.0f);
        drawWell (g, t);
        const float lay = proc.param (layerIds[i]);
        const float wt = jmax (0.0f, 1.0f - std::abs (morph - (float) i), lay), op = jmax (0.22f, wt);
        const auto c = t.getCentre();
        // each body drawn in section, as in the period's treatises: one weight of line, one scale
        g.setColour (col::ink.withAlpha (op));
        const PathStrokeType line (1.2f);
        if (i == 0)
        {
            // Franklin's glass: "as near as possible in the form of hemispheres, having each an open neck
            // or socket in the middle" (1762), cut through its axis, threaded on the spindle
            Path bowl;
            bowl.startNewSubPath (c.x + 14.0f, c.y - 24.0f);
            bowl.cubicTo (c.x - 22.0f, c.y - 24.0f, c.x - 22.0f, c.y + 24.0f, c.x + 14.0f, c.y + 24.0f);
            g.strokePath (bowl, line);
            g.fillRect (Rectangle<float> (c.x - 26.0f, c.y - 4.0f, 6.0f, 8.0f));              // the neck
            g.setColour (col::ink.withAlpha (op * 0.55f));
            g.fillRect (Rectangle<float> (c.x - 40.0f, c.y - 0.5f, 80.0f, 1.0f));            // the spindle
        }
        else if (i == 1)
        {
            // a stemmed water glass, tuned by its water: the bowl, the water line, the stem and foot
            Path gl;
            gl.startNewSubPath (c.x - 16.0f, c.y - 24.0f);
            gl.quadraticTo (c.x - 16.0f, c.y + 6.0f, c.x, c.y + 8.0f);
            gl.quadraticTo (c.x + 16.0f, c.y + 6.0f, c.x + 16.0f, c.y - 24.0f);
            gl.startNewSubPath (c.x, c.y + 8.0f); gl.lineTo (c.x, c.y + 22.0f);
            gl.startNewSubPath (c.x - 12.0f, c.y + 24.0f); gl.lineTo (c.x + 12.0f, c.y + 24.0f);
            g.strokePath (gl, line);
            g.setColour (col::ink.withAlpha (op * 0.55f));
            g.fillRect (Rectangle<float> (c.x - 14.5f, c.y - 8.0f, 29.0f, 1.0f));            // the water line
        }
        else if (i == 2)
        {
            // a clock gong in plan: a steel wire wound flat, fixed at the centre, an Archimedean spiral
            Path sp;
            for (int k = 0; k <= 240; ++k)
            {
                const float th = (float) k / 240.0f * 4.0f * MathConstants<float>::twoPi, rr = 3.0f + 2.9f * th / MathConstants<float>::pi;
                const Point<float> q (c.x + rr * std::cos (th), c.y + rr * std::sin (th));
                if (k == 0) sp.startNewSubPath (q); else sp.lineTo (q);
            }
            g.strokePath (sp, line);
            g.fillRect (Rectangle<float> (c.x - 2.0f, c.y - 2.0f, 4.0f, 4.0f));              // the block
        }
        else
        {
            // a free reed in plan: the brass plate, its slot, and the tongue riveted at one end
            g.drawRect (Rectangle<float> (c.x - 36.0f, c.y - 12.0f, 72.0f, 24.0f), 1.2f);
            g.drawRect (Rectangle<float> (c.x - 26.0f, c.y - 4.0f, 52.0f, 8.0f), 1.0f);
            g.fillRect (Rectangle<float> (c.x - 25.0f, c.y - 2.5f, 49.0f, 5.0f));
            g.fillEllipse (Rectangle<float> (3.0f, 3.0f).withCentre ({ c.x - 31.0f, c.y }));
        }
        label (g, names[i], { t.getX(), t.getBottom() + 4.0f, t.getWidth(), 14.0f }, Justification::centred,
               wt > 0.3f ? col::text : col::mid, sans (11.0f));
        // the layer bar: hovered or held it names its level in place of the caption
        const auto lb = layerBar (i);
        const bool hot = lb.expanded (0.0f, 2.0f).contains (getMouseXYRelative().toFloat()) || dragging == 10 + i;
        label (g, hot ? "Mix " + String (std::round (lay * 20.0f) / 2.0f, std::fmod (std::round (lay * 20.0f), 2.0f) == 0.0f ? 0 : 1) : String (kinds[i]), { t.getX(), t.getBottom() + 17.0f, t.getWidth(), 11.0f },
               Justification::centred, hot ? col::text : col::label, sans (8.5f));
        const float sy = lb.getCentreY();
        g.setColour (col::slot);   g.fillRect (Rectangle<float> (lb.getX(), sy - 1.0f, lb.getWidth(), 2.0f));
        g.setColour (col::accent); g.fillRect (Rectangle<float> (lb.getX(), sy - 1.0f, lb.getWidth() * lay, 2.0f));
        g.setColour (col::index);  g.fillRect (Rectangle<float> (lb.getX() + lb.getWidth() * lay - 1.0f, sy - 4.0f, 2.0f, 8.0f));
    }

    drawWell (g, chladniArea);
    updateFigure();
    // Chladni's square plate (Entdeckungen, 1787): the nodal lines where the sand collects, the zeros of
    // cos(n pi x) cos(m pi y) - cos(m pi x) cos(n pi y), traced exactly by marching squares. The mode
    // numbers follow the Chladni and exponent settings; a thicker plate stiffens toward fewer lines.
    {
        const int n = 1 + roundToInt (proc.param ("chladni") * 5.0f);
        const int m = n + 1 + roundToInt (jlimit (0.0f, 3.0f, proc.param ("chexp") - 1.0f) * (1.0f - 0.5f * proc.param ("thickness")));
        const auto plate = chladniArea.reduced (10.0f);
        const int N = 72;
        std::vector<float> z ((size_t) (N + 1) * (N + 1));
        auto at = [&] (int i, int j) -> float& { return z[(size_t) j * (N + 1) + (size_t) i]; };
        for (int j = 0; j <= N; ++j)
            for (int i = 0; i <= N; ++i)
            {
                const float x = (float) i / (float) N, y = (float) j / (float) N, pi = MathConstants<float>::pi;
                at (i, j) = std::cos ((float) n * pi * x) * std::cos ((float) m * pi * y) - std::cos ((float) m * pi * x) * std::cos ((float) n * pi * y);
            }
        Path nodal;
        const float cw = plate.getWidth() / (float) N, ch = plate.getHeight() / (float) N;
        auto P = [&] (int i, int j, int i2, int j2) {
            const float a0 = at (i, j), a1 = at (i2, j2), t = a0 / (a0 - a1);
            return Point<float> (plate.getX() + cw * ((float) i + t * (float) (i2 - i)), plate.getY() + ch * ((float) j + t * (float) (j2 - j)));
        };
        for (int j = 0; j < N; ++j)
            for (int i = 0; i < N; ++i)
            {
                std::vector<Point<float>> pts;
                if ((at (i, j) > 0) != (at (i + 1, j) > 0))         pts.push_back (P (i, j, i + 1, j));
                if ((at (i + 1, j) > 0) != (at (i + 1, j + 1) > 0)) pts.push_back (P (i + 1, j, i + 1, j + 1));
                if ((at (i, j + 1) > 0) != (at (i + 1, j + 1) > 0)) pts.push_back (P (i, j + 1, i + 1, j + 1));
                if ((at (i, j) > 0) != (at (i, j + 1) > 0))         pts.push_back (P (i, j, i, j + 1));
                for (size_t k = 0; k + 1 < pts.size(); k += 2) { nodal.startNewSubPath (pts[k]); nodal.lineTo (pts[k + 1]); }
            }
        g.setColour (col::wFaint); g.drawRect (plate, 1.0f);
        g.setColour (col::ink); g.strokePath (nodal, PathStrokeType (1.2f, PathStrokeType::curved, PathStrokeType::rounded));
        // Sand: Chladni's grains, thrown off where the plate moves and gathered where it rests. The louder
        // the glasses sound, the closer the grains lie to the nodal lines.
        {
            float act = 0.0f;
            for (size_t i = 0; i < HyaloProcessor::numVoices; ++i) if (proc.uiNote[i].load() >= 0) act = jmax (act, proc.uiLevel[i].load());
            sandLevel += (jlimit (0.0f, 1.0f, act * 6.0f) - sandLevel) * 0.08f;
            const float keep = 1.0f - 0.92f * sandLevel;   // fraction of the plate's amplitude a grain may still sit on
            Random grains (1787);
            g.setColour (col::wText.withAlpha (0.75f));
            for (int k = 0; k < 900; ++k)
            {
                const float x = grains.nextFloat(), y = grains.nextFloat(), pi = MathConstants<float>::pi;
                const float amp = std::abs (std::cos ((float) n * pi * x) * std::cos ((float) m * pi * y) - std::cos ((float) m * pi * x) * std::cos ((float) n * pi * y)) / 2.0f;
                if (amp <= keep * 0.5f) g.fillRect (Rectangle<float> (plate.getX() + x * plate.getWidth(), plate.getY() + y * plate.getHeight(), 1.2f, 1.2f));
            }
        }
        figureText = "Sand pattern, mode " + String (n) + " by " + String (m);
    }
}

//==============================================================================
Module::Module (AudioProcessorValueTreeState& s, const String& t, const char* power)
    : apvts (s), title (t), powerParam (power) { setRepaintsOnMouseActivity (true); }

StringArray Module::paramIds() const
{
    StringArray ids;
    for (auto& r : rows) if (r->getParamId().isNotEmpty()) ids.add (r->getParamId());
    return ids;
}

bool Module::isOn() const
{
    if (isOnFn) return isOnFn();
    if (powerParam != nullptr && apvts.getRawParameterValue (powerParam)->load() < 0.5f) return false;
    for (auto& id : levelIds) if (apvts.getRawParameterValue (id)->load() > 0.001f) return true;
    return levelIds.isEmpty();
}

void Module::mouseDown (const MouseEvent& e)
{
    auto press = [this] (int what) { pressed = what; pressedAt = Time::getMillisecondCounter(); repaint(); };
    if (onRandom && diceArea.contains (e.position)) { diceFace = 1 + Random::getSystemRandom().nextInt (6); press (1); onRandom(); repaint(); return; }
    if (onUndo && undoArea.contains (e.position)) { press (2); onUndo(); repaint(); return; }
    if ((powerParam != nullptr || setOnFn) && powerArea.contains (e.position))
    {
        press (3);
        const bool turnOn = ! isOn();
        if (setOnFn) setOnFn (turnOn);
        else if (powerParam != nullptr) { beginP (apvts, powerParam); setP (apvts, powerParam, turnOn ? 1.0f : 0.0f); endP (apvts, powerParam); }
        if (turnOn && ! levelIds.isEmpty())
        {
            bool any = false;
            for (auto& id : levelIds) any = any || apvts.getRawParameterValue (id)->load() > 0.001f;
            if (! any) { beginP (apvts, levelIds[0].toRawUTF8()); setP (apvts, levelIds[0].toRawUTF8(), levelOn); endP (apvts, levelIds[0].toRawUTF8()); }
        }
        repaint();
        return;
    }
    if (onDragFile && actionArea.contains (e.position)) { dragArmed = true; return; }
    if (onAction && actionArea.contains (e.position)) { onAction(); repaint(); return; }
    if (onGlyph && glyphArea.contains (e.position)) { glyphDrag = true; onGlyph ((e.position - glyphArea.getTopLeft()) / glyphK(), 0); repaint(); }
}

void Module::mouseDrag (const MouseEvent& e)
{
    // the last sixteen bars the mechanisms played, dragged out as a MIDI file into the host's tracks
    if (dragArmed && e.getDistanceFromDragStart() > 4)
    {
        dragArmed = false;
        const auto f = onDragFile();
        if (f.existsAsFile()) DragAndDropContainer::performExternalDragDropOfFiles ({ f.getFullPathName() }, false, this);
        return;
    }
    if (glyphDrag && onGlyph) { onGlyph ((e.position - glyphArea.getTopLeft()) / glyphK(), 1); repaint(); }
}

void Module::mouseUp (const MouseEvent& e)
{
    dragArmed = false;
    if (glyphDrag && onGlyph) onGlyph ((e.position - glyphArea.getTopLeft()) / glyphK(), 2);
    glyphDrag = false;
}

Row& Module::addRow (std::unique_ptr<Row> row)
{
    row->setStacked (true);
    row->setAccent (accent);
    addAndMakeVisible (*row);
    rows.push_back (std::move (row));
    return *rows.back();
}

void Module::resized()
{
    // every module the same: title band, a figure, then rows of one height
    auto r = getLocalBounds().reduced (12, 0);
    r.removeFromTop (30);
    const int rh = 22;
    glyphArea = r.removeFromTop (glyphFixed).toFloat();
    r.removeFromTop (8);
    if (segmented) { segmented->setBounds (r.removeFromTop (24)); r.removeFromTop (6); }
    for (auto& row : rows) row->setBounds (r.removeFromTop (rh));
    // a text field goes under the rows, so the rows start on the same line as in the other modules
    if (field)     { r.removeFromTop (8); field->setBounds (r.removeFromTop (28)); }
}

// a die showing one face, 1 to 6
static void drawDie (Graphics& g, Rectangle<float> d, int face, Colour pip)
{
    static const float spots[7][6][2] = {
        {}, { { .5f, .5f } }, { { .27f, .27f }, { .73f, .73f } }, { { .27f, .27f }, { .5f, .5f }, { .73f, .73f } },
        { { .27f, .27f }, { .73f, .27f }, { .27f, .73f }, { .73f, .73f } },
        { { .27f, .27f }, { .73f, .27f }, { .5f, .5f }, { .27f, .73f }, { .73f, .73f } },
        { { .27f, .25f }, { .73f, .25f }, { .27f, .5f }, { .73f, .5f }, { .27f, .75f }, { .73f, .75f } } };
    face = jlimit (1, 6, face);
    const float s = jmax (2.0f, d.getWidth() * 0.16f);
    g.setColour (pip);
    for (int k = 0; k < face; ++k) g.fillEllipse (d.getX() + d.getWidth() * spots[face][k][0] - s * 0.5f, d.getY() + d.getHeight() * spots[face][k][1] - s * 0.5f, s, s);
}

void Module::paint (Graphics& g)
{
    drawRaised (g, getLocalBounds().toFloat());
    const bool on = isOn();
    const bool recent = Time::getMillisecondCounter() - pressedAt < 220;
    const auto mp = isMouseOver() ? getMouseXYRelative().toFloat() : Point<float> (-1.0f, -1.0f);
    {
        // the module's switch: a square lit when on; while the module is acting on the sound it blinks with the tempo
        auto stud = Rectangle<float> (12.0f, 9.0f, 10.0f, 10.0f);
        const bool hot = powerArea.contains (mp);
        if (on)
        {
            const bool active = inUse ? inUse() : true;
            const float ph = beatPhase ? beatPhase() : 0.0f;
            const float lit = active ? (ph < 0.5f ? 1.0f : 0.35f) : 1.0f;
            g.setColour (accent.withMultipliedAlpha (lit)); g.fillRect (stud);
            g.setColour (col::text.withAlpha (0.5f)); g.drawRect (stud, 1.0f);
        }
        else
        {
            g.setColour (col::text.withAlpha (0.15f)); g.fillRect (stud);
            g.setColour (hot ? col::text : col::mid); g.drawRect (stud, 1.0f);
        }
        if (recent && pressed == 3) { g.setColour (col::text.withAlpha (0.25f)); g.fillRect (stud.expanded (2.0f)); }
    }
    label (g, title, { 28, 4, 200, 20 }, Justification::centredLeft, on ? col::text : col::mid, gothic (19.0f));
    for (auto& r : rows) r->setSectionOn (on);
    powerArea = Rectangle<float> (6.0f, 2.0f, 30.0f + gothic (19.0f).getStringWidthFloat (title), 26.0f);
    float right = (float) getWidth() - 12.0f;
    if (onRandom)
    {
        undoArea = Rectangle<float> (right - 20.0f, 4.0f, 20.0f, 20.0f); right -= 24.0f;
        diceArea = Rectangle<float> (right - 20.0f, 4.0f, 20.0f, 20.0f); right -= 26.0f;
        // the die: a key that sinks while pressed and shows the face it landed on
        const bool downD = recent && pressed == 1;
        auto d = diceArea.reduced (2.0f);
        if (downD) d = d.translated (0.0f, 1.0f);
        g.setColour (downD ? col::slot : col::raisedHi.brighter (0.2f)); g.fillRoundedRectangle (d, 2.5f);
        g.setColour (diceArea.contains (mp) ? col::mark : col::label); g.drawRoundedRectangle (d, 2.5f, 1.0f);
        drawDie (g, d, diceFace, diceArea.contains (mp) ? col::mark : col::label);
        const bool downU = recent && pressed == 2;
        if (downU) { g.setColour (col::slot); g.fillRoundedRectangle (undoArea.reduced (2.0f), 2.5f); }
        const auto u = undoArea.reduced (4.0f);
        Path arrow; arrow.addCentredArc (u.getCentreX(), u.getCentreY() + 1.0f, 5.0f, 5.0f, 0.0f, -2.4f, 1.6f, true);
        g.setColour (! canUndo ? col::faint : undoArea.contains (mp) ? col::mark : col::label); g.strokePath (arrow, PathStrokeType (1.3f));
        const Point<float> tip (u.getCentreX() + 5.0f * std::sin (-2.4f), u.getCentreY() + 1.0f - 5.0f * std::cos (-2.4f));
        Path head; head.addTriangle (tip.x - 3.0f, tip.y - 2.0f, tip.x + 2.0f, tip.y - 3.0f, tip.x, tip.y + 2.5f);
        g.fillPath (head);
    }
    if (actionText.isNotEmpty())
    {
        actionArea = Rectangle<float> (right - 60.0f, 7.0f, 56.0f, 16.0f);
        label (g, actionText, actionArea, Justification::centredRight, actionArea.contains (mp) ? col::mark : col::label, sans (10.0f));
    }
    glassOver (g, glyphArea, on ? accent.withAlpha (0.2f) : Colours::transparentBlack);
    if (drawGlyph)
    {
        accentNow = accent.interpolatedWith (Colours::white, 0.35f);
        onColour = true;
        Graphics::ScopedSaveState s (g);
        g.reduceClipRegion (glyphArea.toNearestInt());
        g.setOrigin (glyphArea.getTopLeft().toInt());
        const float k = glyphK();
        g.addTransform (AffineTransform::scale (k));
        drawGlyph (g, Rectangle<float> (0.0f, 0.0f, glyphArea.getWidth() / k, glyphArea.getHeight() / k));
        accentNow = col::ink;
        onColour = false;
    }
}

// a module that is off is darkened below its title band, so on and off read at a glance
void Module::paintOverChildren (Graphics& g)
{
    if (isOn()) return;
    g.setColour (Colours::black.withAlpha (0.32f));
    g.fillRect (getLocalBounds().toFloat().withTrimmedTop (28.0f).reduced (1.0f, 0.0f).withTrimmedBottom (1.0f));
}

//==============================================================================
HeaderBar::HeaderBar (HyaloProcessor& p) : proc (p)
{
    setRepaintsOnMouseActivity (true);
    proc.apvts.addParameterListener ("temper", this);
    proc.apvts.addParameterListener ("homekey", this);
    proc.apvts.addParameterListener ("droneon", this);
}

HeaderBar::~HeaderBar()
{
    Desktop::getInstance().removeGlobalMouseListener (&clickAway);
    proc.apvts.removeParameterListener ("temper", this);
    proc.apvts.removeParameterListener ("homekey", this);
    proc.apvts.removeParameterListener ("droneon", this);
}

void HeaderBar::startNaming (bool search)
{
    searching = search;
    nameField = std::make_unique<TextEditor>();
    nameField->setFont (sans (12.0f));
    nameField->setColour (TextEditor::backgroundColourId, col::inset);
    nameField->setColour (TextEditor::textColourId, col::text);
    nameField->setColour (TextEditor::outlineColourId, col::label);
    nameField->setColour (TextEditor::focusedOutlineColourId, col::text);
    nameField->setColour (CaretComponent::caretColourId, col::text);
    nameField->setTextToShowWhenEmpty (search ? "Find, then Return" : "Name, then Return", col::mid);
    nameField->setText (search ? String() : proc.thrown > 0 ? proc.latinName() : proc.currentDisplayName(), false);
    nameField->setReturnKeyStartsNewLine (false);
    nameField->onReturnKey = [this] { endNaming (true); };
    nameField->onEscapeKey = [this] { endNaming (false); };
    nameField->onFocusLost = [this] { endNaming (false); };
    addAndMakeVisible (*nameField);
    nameField->setBounds (presetBox.reduced (2));
    nameField->setWantsKeyboardFocus (true);
    nameField->grabKeyboardFocus();
    nameField->selectAll();
    // a click anywhere else closes the field without saving or searching
    clickAway.keep = nameField.get();
    clickAway.onAway = [this] { endNaming (false); };
    Desktop::getInstance().addGlobalMouseListener (&clickAway);
}

void HeaderBar::endNaming (bool save)
{
    if (nameField == nullptr) return;
    Desktop::getInstance().removeGlobalMouseListener (&clickAway);
    const auto text = nameField->getText();
    // remove the field after this callback returns; the keyboard goes back to the host (musical typing)
    MessageManager::callAsync ([sp = SafePointer<HeaderBar> (this), save, text]
    {
        if (! sp || sp->nameField == nullptr) return;
        sp->nameField->setWantsKeyboardFocus (false);
        sp->nameField.reset();
        if (save && sp->searching) sp->showFound (text);
        else if (save) sp->proc.saveUserPreset (text);
        sp->repaint();
    });
}

// Scala files: the scale, then (if asked) its keyboard map
void HeaderBar::chooseScala (bool withMap)
{
    chooser = std::make_unique<FileChooser> ("Scala scale", File(), "*.scl");
    chooser->launchAsync (FileBrowserComponent::openMode | FileBrowserComponent::canSelectFiles,
        [sp = SafePointer<HeaderBar> (this), withMap] (const FileChooser& fc)
        {
            if (! sp || fc.getResult() == File()) return;
            const auto scl = fc.getResult().loadFileAsString();
            auto finish = [sp, scl] (const String& kbm)
            {
                if (! sp) return;
                String err;
                if (! sp->proc.loadScala (scl, kbm, err))
                    AlertWindow::showMessageBoxAsync (MessageBoxIconType::WarningIcon, "Scala", err);
                sp->repaint();
            };
            if (! withMap) { finish ({}); return; }
            sp->chooser = std::make_unique<FileChooser> ("Keyboard map", fc.getResult().getParentDirectory(), "*.kbm");
            sp->chooser->launchAsync (FileBrowserComponent::openMode | FileBrowserComponent::canSelectFiles,
                [finish] (const FileChooser& f2) { if (f2.getResult() != File()) finish (f2.getResult().loadFileAsString()); });
        });
}

// the presets whose name or folder holds every word of the query
void HeaderBar::showFound (const String& query)
{
    const auto words = StringArray::fromTokens (query.trim(), " ", "");
    PopupMenu m;
    for (int i = 0; i < proc.getNumPrograms(); ++i)
    {
        const auto text = HyaloProcessor::getProgramFolder (i) + " " + proc.getProgramName (i);
        bool all = true;
        for (auto& w : words) if (! text.containsIgnoreCase (w)) all = false;
        if (all) m.addItem (i + 1, HyaloProcessor::getProgramFolder (i) + " / " + proc.getProgramName (i), true, i == proc.getCurrentProgram());
    }
    if (m.getNumItems() == 0) m.addItem (-1, "None found", false);
    m.showMenuAsync (PopupMenu::Options().withTargetScreenArea (localAreaToGlobal (presetBox)),
                     [sp = SafePointer<HeaderBar> (this)] (int r) { if (sp && r > 0) { sp->proc.setCurrentProgram (r - 1); sp->repaint(); } });
}

void HeaderBar::parameterChanged (const String&, float)
{
    MessageManager::callAsync ([sp = SafePointer<HeaderBar> (this)] { if (sp) sp->repaint(); });
}

void HeaderBar::resized()
{
    // the header keys sit on the modules' grid: five columns of 240 with 12 between, each column split
    // into halves (114) and quarters (51) with the same 12 between them
    const int y = 10, h = 28, gap = 12, colW = 240, half = (colW - gap) / 2, quarter = (half - gap) / 2;
    auto col = [&] (int i) { return 16 + i * (colW + gap); };
    meterBox  = { col (0) + half + gap, y, half, h };
    pageBox   = { col (1), y, colW, h };
    presetBox = { col (2), y, colW, h };
    prevArrow = presetBox.withWidth (24);
    nextArrow = presetBox.withLeft (presetBox.getRight() - 24);
    starBox   = nextArrow.translated (-24, 0);
    saveBox   = { col (3), y, quarter, h };
    throwBox  = { col (3) + quarter + gap, y, quarter, h };
    tuningBox = { col (3) + half + gap, y, half, h };
    abBox     = { col (4), y, half, h };
    aBox      = abBox.withWidth (22);
    bBox      = abBox.withLeft (abBox.getRight() - 22);
    blendBox  = abBox.withTrimmedLeft (24).withTrimmedRight (24);
    widthBox  = { col (4) + half + gap, y, half, h };
    depthBox  = {};
    if (nameField != nullptr) nameField->setBounds (presetBox.reduced (2));
}

void HeaderBar::setMaster (int x)
{
    const float u = jlimit (0.0f, 1.0f, (float) (x - meterBox.getX() - 5) / (float) (meterBox.getWidth() - 10));
    if (auto* p = proc.apvts.getParameter ("master")) p->setValueNotifyingHost (p->convertTo0to1 (-48.0f + 54.0f * u));
    repaint();
}

void HeaderBar::dragMini (const char* id, Rectangle<int> box, int x)
{
    // Width and Depth: a small scale of 0 to 10 in steps of 0.5
    const float u = std::round (20.0f * jlimit (0.0f, 1.0f, (float) (x - box.getX() - 4) / (float) (box.getWidth() - 8))) / 20.0f;
    if (auto* p = proc.apvts.getParameter (id)) p->setValueNotifyingHost (u);
    repaint();
}

void HeaderBar::mouseDrag (const MouseEvent& e)
{
    const auto down = e.getMouseDownPosition();
    if (meterBox.contains (down)) setMaster (e.getPosition().x);
    if (widthBox.contains (down)) dragMini ("mwidth", widthBox, e.x);
    if (depthBox.contains (down)) dragMini ("mdepth", depthBox, e.x);
    if (blendBox.contains (down))
    {
        proc.morphAB (jlimit (0.0f, 1.0f, (float) (e.x - blendBox.getX() - 4) / (float) (blendBox.getWidth() - 8)));
        repaint();
    }
}

void HeaderBar::mouseUp (const MouseEvent& e)
{
    for (auto* id : { "mwidth", "mdepth", "master" })
        if ((juce::String (id) == "mwidth" && widthBox.contains (e.getMouseDownPosition())) || (juce::String (id) == "mdepth" && depthBox.contains (e.getMouseDownPosition()))
            || (juce::String (id) == "master" && meterBox.contains (e.getMouseDownPosition())))
            if (auto* p = proc.apvts.getParameter (id)) p->endChangeGesture();
    repaint();
}

void HeaderBar::mouseDoubleClick (const MouseEvent&) {}

static void drawDieFace (Graphics& g, Rectangle<float> d, int face, Colour pip)
{
    static const float spots[7][6][2] = {
        {}, { { .5f, .5f } }, { { .27f, .27f }, { .73f, .73f } }, { { .27f, .27f }, { .5f, .5f }, { .73f, .73f } },
        { { .27f, .27f }, { .73f, .27f }, { .27f, .73f }, { .73f, .73f } },
        { { .27f, .27f }, { .73f, .27f }, { .5f, .5f }, { .27f, .73f }, { .73f, .73f } },
        { { .27f, .25f }, { .73f, .25f }, { .27f, .5f }, { .73f, .5f }, { .27f, .75f }, { .73f, .75f } } };
    face = jlimit (1, 6, face);
    g.setColour (pip);
    for (int k = 0; k < face; ++k) g.fillEllipse (d.getX() + d.getWidth() * spots[face][k][0] - 1.6f, d.getY() + d.getHeight() * spots[face][k][1] - 1.6f, 3.2f, 3.2f);
}

void HeaderBar::paint (Graphics& g)
{
    g.setColour (col::edge); g.drawHorizontalLine (getHeight() - 1, 0, (float) getWidth());
    label (g, "Tympanum", { 16, 8, 114, 32 }, Justification::centredLeft, col::raisedLo, gothic (30.0f));
    const auto mp = isMouseOver() ? getMouseXYRelative() : Point<int> (-1, -1);
    const bool recent = Time::getMillisecondCounter() - pressedAt < 220;
    auto sunk = [&] (Rectangle<int> b) { return recent && pressedBox == b; };

    {
        drawInset (g, pageBox.toFloat());
        static const char* pages[2] = { "Instrument", "Effects" };
        const float pw = (float) (pageBox.getWidth() - 4) / 2.0f;
        for (int i = 0; i < 2; ++i)
        {
            auto b = Rectangle<float> ((float) pageBox.getX() + 2.0f + pw * (float) i, (float) pageBox.getY() + 2.0f, pw - 2.0f, (float) pageBox.getHeight() - 4.0f);
            if (i == page) drawSelected (g, b);
            label (g, pages[i], b, Justification::centred, i == page ? col::text : b.contains (mp.toFloat()) ? col::label : col::mid, sans (11.0f));
        }
    }
    drawInset (g, presetBox.toFloat());
    for (int side = 0; side < 2; ++side)
    {
        const auto b = (side == 0 ? prevArrow : nextArrow);
        if (sunk (b)) { g.setColour (col::text.withAlpha (0.15f)); g.fillRect (b.reduced (2)); }
        const auto c = b.toFloat().getCentre();
        const float d = side == 0 ? -1.0f : 1.0f;
        Path chev; chev.startNewSubPath (c.x - 2.0f * d, c.y - 4.5f); chev.lineTo (c.x + 2.5f * d, c.y); chev.lineTo (c.x - 2.0f * d, c.y + 4.5f);
        g.setColour (b.contains (mp) ? col::mark : col::text); g.strokePath (chev, PathStrokeType (1.6f));
    }
    const int prog = proc.getCurrentProgram();
    label (g, proc.thrown > 0 ? String ("--") : String (prog + 1).paddedLeft ('0', 2), presetBox.toFloat().withTrimmedLeft (28).withWidth (24), Justification::centredLeft, col::mid, mono (11.0f));
    label (g, proc.currentDisplayName(), presetBox.toFloat().withTrimmedLeft (56).withTrimmedRight (52), Justification::centredLeft, col::text, sans (12.0f));
    {
        const bool fav = proc.thrown == 0 && proc.isFavourite (prog);
        const auto c = starBox.toFloat().getCentre();
        Path star; star.addStar (c, 5, 2.8f, 6.5f, 0.0f);
        const bool hot = starBox.contains (mp);
        if (fav) { g.setColour (col::index); g.fillPath (star); }
        else     { g.setColour (proc.thrown > 0 ? col::faint : hot ? col::index : col::label); g.strokePath (star, PathStrokeType (1.1f)); }
    }

    auto key = [&] (Rectangle<int> b, const String& text)
    {
        auto f = b.toFloat();
        if (sunk (b)) { drawInset (g, f); f = f.translated (0.0f, 1.0f); }
        else drawRaised (g, f);
        label (g, text, f, Justification::centred, b.contains (mp) ? col::mark : col::text, sans (11.0f));
    };
    {
        // Save: a disk
        auto f = saveBox.toFloat();
        if (sunk (saveBox)) { drawInset (g, f); f = f.translated (0.0f, 1.0f); } else drawRaised (g, f);
        const auto d = Rectangle<float> (14.0f, 14.0f).withCentre (f.getCentre());
        g.setColour (saveBox.contains (mp) ? col::mark : col::text);
        Path disk;
        disk.startNewSubPath (d.getX(), d.getY()); disk.lineTo (d.getRight() - 3.0f, d.getY()); disk.lineTo (d.getRight(), d.getY() + 3.0f);
        disk.lineTo (d.getRight(), d.getBottom()); disk.lineTo (d.getX(), d.getBottom()); disk.closeSubPath();
        g.strokePath (disk, PathStrokeType (1.2f));
        g.fillRect (Rectangle<float> (d.getX() + 3.0f, d.getY(), d.getWidth() - 7.0f, 4.0f));
        g.drawRect (Rectangle<float> (d.getX() + 3.0f, d.getCentreY() + 1.0f, d.getWidth() - 6.0f, d.getHeight() * 0.5f - 1.0f), 1.0f);
    }
    {
        auto f = throwBox.toFloat();
        if (sunk (throwBox)) { drawInset (g, f); f = f.translated (0.0f, 1.0f); } else drawRaised (g, f);
        const auto d = Rectangle<float> (18.0f, 18.0f).withCentre (f.getCentre());
        const bool hot = throwBox.contains (mp);
        g.setColour (col::raisedHi.brighter (0.2f)); g.fillRoundedRectangle (d, 3.0f);
        g.setColour (hot ? col::mark : col::text); g.drawRoundedRectangle (d, 3.0f, 1.2f);
        drawDieFace (g, d, diceFace, hot ? col::mark : col::text);
    }
    drawInset (g, tuningBox.toFloat());
    static const char* keys[12] = { "C", "C#", "D", "Eb", "E", "F", "F#", "G", "Ab", "A", "Bb", "B" };
    static const char* temps[7] = { "Equal", "Kirnberger III", "Werckmeister III", "Meantone", "Vallotti", "Young", "Pythagorean" };
    const int t = roundToInt (proc.param ("temper")), k = roundToInt (proc.param ("homekey"));
    const auto scala = proc.scalaName();
    label (g, "Tuning", tuningBox.toFloat().reduced (5.0f, 2.0f).withHeight (13.0f), Justification::centredLeft, col::label, sans (9.5f));
    label (g, scala.isNotEmpty() ? scala : String (temps[jlimit (0, 6, t)]) + (t == 0 ? String() : ", " + String (keys[jlimit (0, 11, k)])),
           tuningBox.toFloat().reduced (5.0f, 2.0f).withTrimmedTop (12.0f), Justification::centredLeft, tuningBox.contains (mp) ? col::mark : col::text, sans (10.5f));

    // A and B: two sounds to compare; dragging the bar between them blends every setting from A to B
    drawInset (g, abBox.toFloat());
    for (int i = 0; i < 2; ++i)
    {
        const auto b = (i == 0 ? aBox : bBox).toFloat().reduced (2.0f);
        const bool sel = proc.morphPos < 0.0f && i == proc.abSlot;
        if (sel) drawSelected (g, b);
        label (g, i == 0 ? "A" : "B", b, Justification::centred, sel ? col::text : (i == 0 ? aBox : bBox).contains (mp) ? col::mark : col::mid, sans (11.0f, sel));
    }
    {
        const auto bl = blendBox.toFloat();
        const float x0 = bl.getX() + 4.0f, x1 = bl.getRight() - 4.0f, cy = bl.getCentreY() + 4.0f;
        const float pos = proc.morphPos >= 0.0f ? proc.morphPos : (float) proc.abSlot;
        g.setColour (col::slot); g.fillRect (Rectangle<float> (x0, cy - 1.0f, x1 - x0, 2.0f));
        g.setColour (blendBox.contains (mp) ? col::mark : col::index); g.fillRect (Rectangle<float> (x0 + (x1 - x0) * pos - 1.5f, cy - 5.0f, 3.0f, 10.0f));
        label (g, String (roundToInt (pos * 100.0f)) + "%",
               bl.withHeight (14.0f).translated (0.0f, 1.0f), Justification::centred, col::mid, sans (8.5f));
    }

    // Width and Depth of the whole instrument: small scales of 0 to 10
    for (int i = 0; i < 1; ++i)
    {
        const auto b = widthBox;
        const char* id = "mwidth";
        drawInset (g, b.toFloat());
        const float v = std::round (proc.apvts.getParameter (id)->getValue() * 20.0f) / 2.0f;
        label (g, i == 0 ? "Width" : "Depth", b.toFloat().reduced (5.0f, 2.0f).withHeight (13.0f), Justification::centredLeft, col::label, sans (9.5f));
        label (g, String (v, std::fmod (v, 1.0f) == 0.0f ? 0 : 1), b.toFloat().reduced (5.0f, 2.0f).withHeight (13.0f), Justification::centredRight, col::text, sans (9.5f));
        const float x0 = (float) b.getX() + 4.0f, x1 = (float) b.getRight() - 4.0f, cy = (float) b.getBottom() - 7.0f;
        g.setColour (col::slot); g.fillRect (Rectangle<float> (x0, cy - 1.0f, x1 - x0, 2.0f));
        g.setColour (col::accent); g.fillRect (Rectangle<float> (x0, cy - 1.0f, (x1 - x0) * v / 10.0f, 2.0f));
        g.setColour (b.contains (mp) ? col::mark : col::index); g.fillRect (Rectangle<float> (x0 + (x1 - x0) * v / 10.0f - 1.5f, cy - 4.0f, 3.0f, 8.0f));
    }

    // master volume and meter: the volume and loudness above, the two channels' level below, the volume's index across both
    {
        drawInset (g, meterBox.toFloat());
        const auto b = meterBox.toFloat().reduced (5.0f, 2.0f);
        const float mv = proc.param ("master"), lufs = proc.uiLufs.load();
        label (g, (mv > 0 ? "+" : "") + String (mv, 1) + " dB", b.withHeight (13.0f), Justification::centredLeft, col::text, sans (9.5f));
        label (g, (lufs > -69.0f ? String (roundToInt (lufs)) : String ("-inf")) + " LUFS", b.withHeight (13.0f), Justification::centredRight, col::label, sans (9.5f));
        const float pl = jlimit (0.0f, 1.0f, proc.uiPeakL.load()), pr = jlimit (0.0f, 1.0f, proc.uiPeakR.load());
        auto toW = [] (float pk) { return jlimit (0.0f, 1.0f, (Decibels::gainToDecibels (pk, -60.0f) + 60.0f) / 60.0f); };
        for (int i = 0; i < 2; ++i)
        {
            auto bar = Rectangle<float> (b.getX(), b.getBottom() - 9.0f + 4.0f * (float) i, b.getWidth(), 3.0f);
            g.setColour (col::slot); g.fillRect (bar);
            g.setColour (col::accent); g.fillRect (bar.withWidth (bar.getWidth() * toW (i ? pr : pl)));
        }
        const float ux = b.getX() + b.getWidth() * (mv + 48.0f) / 54.0f;
        g.setColour (meterBox.contains (mp) ? col::mark : col::index); g.fillRect (Rectangle<float> (ux - 1.5f, b.getBottom() - 11.0f, 3.0f, 11.0f));
    }
}

void HeaderBar::mouseDown (const MouseEvent& e)
{
    const auto pos = e.getPosition();
    const int n = proc.getNumPrograms();
    auto gesture = [this] (const char* id) { if (auto* p = proc.apvts.getParameter (id)) p->beginChangeGesture(); };
    if (pos.x < pageBox.getX() - 8)
    {
        // the player's own settings: colours, voices, MPE, oversampling, the dice throw, compact view
        PopupMenu m, colours, voicesMenu;
        for (int i = 0; i < schemeCount(); ++i) colours.addItem (i + 1, schemeName (i));
        static const int vn[5] = { 4, 6, 8, 12, 16 };
        const int vNow = roundToInt (proc.param ("voices"));
        for (int i = 0; i < 5; ++i) voicesMenu.addItem (101 + i, String (vn[i]), true, i == vNow);
        m.addSubMenu ("Themes", colours);
        m.addSubMenu ("Voices", voicesMenu);
        m.addItem (301, "Oversampling 2" + String (CharPointer_UTF8 ("\xc3\x97")), true, proc.param ("oversample") > 0.5f);
        m.addItem (601, "Compact", true, compact);
        m.addSeparator();
        m.addItem (-1, "Tympanum " + String (JucePlugin_VersionString), false);
        m.showMenuAsync (PopupMenu::Options().withTargetScreenArea (localAreaToGlobal (Rectangle<int> (16, 10, 120, 28))),
            [sp = SafePointer<HeaderBar> (this)] (int r)
            {
                if (! sp || r <= 0) return;
                auto toggle = [sp] (const char* id) { if (auto* p = sp->proc.apvts.getParameter (id)) { p->beginChangeGesture(); p->setValueNotifyingHost (p->getValue() > 0.5f ? 0.0f : 1.0f); p->endChangeGesture(); } };
                if (r >= 101 && r <= 105) { if (auto* p = sp->proc.apvts.getParameter ("voices")) { p->beginChangeGesture(); p->setValueNotifyingHost (p->convertTo0to1 ((float) (r - 101))); p->endChangeGesture(); } return; }
                if (r >= 701 && r <= 705) { if (auto* p = sp->proc.apvts.getParameter ("searchdist")) p->setValueNotifyingHost ((float) (r - 701) / 4.0f); return; }
                if (r == 711) { toggle ("keeproom"); return; }
                if (r == 712) { toggle ("keepstops"); return; }
                if (r == 713) { toggle ("keeptuning"); return; }
                if (r == 201) { toggle ("mpe"); return; }
                if (r == 301) { toggle ("oversample"); return; }
                if (r == 401) { toggle ("seedlock"); return; }
                if (r >= 500 && r <= 506) { sp->proc.throwFolder = r - 500; return; }
                if (r == 601) { sp->compact = ! sp->compact; if (sp->onCompact) sp->onCompact (sp->compact); return; }
                if (r < 1 || r > schemeCount()) return;
                // the theme is applied after the menu has closed, so no part of the menu is left on screen
                const int theme = r - 1;
                MessageManager::callAsync ([sp, theme]
                {
                    if (! sp) return;
                    applyScheme (theme);
                    if (HyaloProcessor::userPresetDir().createDirectory())
                        HyaloProcessor::userPresetDir().getChildFile ("Scheme.txt").replaceWithText (String (theme));
                    if (auto* ed = sp->findParentComponentOfClass<HyaloEditor>()) { ed->applySectionColours(); ed->repaint(); }
                });
            });
        return;
    }
    if (throwBox.contains (pos)) { press (throwBox); diceFace = 1 + Random::getSystemRandom().nextInt (6); proc.throwState(); repaint(); }
    else if (saveBox.contains (pos)) { press (saveBox); startNaming(); }
    else if (starBox.contains (pos)) { if (proc.thrown == 0) proc.toggleFavourite (proc.getCurrentProgram()); repaint(); }
    else if (pageBox.contains (pos))
    {
        page = jlimit (0, 1, (pos.x - pageBox.getX()) * 2 / pageBox.getWidth());
        if (onPage) onPage (page);
        repaint();
    }
    else if (prevArrow.contains (pos)) { press (prevArrow); proc.setCurrentProgram ((proc.getCurrentProgram() + n - 1) % n); repaint(); }
    else if (nextArrow.contains (pos)) { press (nextArrow); proc.setCurrentProgram ((proc.getCurrentProgram() + 1) % n); repaint(); }
    else if (presetBox.contains (pos))
    {
        PopupMenu m, sub, favs;
        m.addItem (900001, "Find");
        m.addItem (900002, "Undo", canUndo && canUndo());
        m.addItem (900003, "Redo", canRedo && canRedo());
        m.addSeparator();
        for (int i = 0; i < n; ++i)
            if (proc.isFavourite (i)) favs.addItem (i + 1, proc.getProgramName (i), true, i == proc.getCurrentProgram());
        m.addSubMenu ("Favourites", favs, favs.getNumItems() > 0);
        m.addSeparator();
        String folder;
        for (int i = 0; i < n; ++i)
        {
            const auto f = HyaloProcessor::getProgramFolder (i);
            if (f != folder)
            {
                if (folder.isNotEmpty()) m.addSubMenu (folder, sub);
                sub = PopupMenu(); folder = f;
            }
            sub.addItem (i + 1, proc.getProgramName (i), true, i == proc.getCurrentProgram());
        }
        if (folder.isNotEmpty()) m.addSubMenu (folder, sub);
        m.showMenuAsync (PopupMenu::Options().withTargetScreenArea (localAreaToGlobal (presetBox)),
                         [sp = SafePointer<HeaderBar> (this)] (int r)
                         {
                             if (! sp || r <= 0) return;
                             if (r == 900001) sp->startNaming (true);
                             else if (r == 900002) { if (sp->onUndo) sp->onUndo(); }
                             else if (r == 900003) { if (sp->onRedo) sp->onRedo(); }
                             else sp->proc.setCurrentProgram (r - 1);
                             sp->repaint();
                         });
    }
    else if (tuningBox.contains (pos))
    {
        PopupMenu m, keys;
        static const char* temps[7] = { "Equal temperament", "Kirnberger III", "Werckmeister III", "Quarter-comma meantone", "Vallotti", "Young", "Pythagorean" };
        static const char* kn[12] = { "C", "C#", "D", "Eb", "E", "F", "F#", "G", "Ab", "A", "Bb", "B" };
        const int t = roundToInt (proc.param ("temper")), k = roundToInt (proc.param ("homekey"));
        const bool scala = proc.scalaName().isNotEmpty();
        m.addSectionHeader ("Tuning");
        for (int i = 0; i < 7; ++i) m.addItem (1 + i, temps[i], true, ! scala && i == t);
        for (int i = 0; i < 12; ++i) keys.addItem (100 + i, kn[i], true, i == k);
        m.addSeparator();
        m.addSubMenu ("Tuned from key", keys, ! scala && t != 0);
        m.addSeparator();
        m.addItem (200, "Load Scala scale (.scl)");
        m.addItem (201, "Load Scala scale and keyboard map (.scl, .kbm)");
        m.addItem (202, "Clear Scala tuning", scala);
        m.showMenuAsync (PopupMenu::Options().withTargetScreenArea (localAreaToGlobal (tuningBox)),
            [sp = SafePointer<HeaderBar> (this)] (int r)
            {
                if (! sp || r <= 0) return;
                auto set = [&] (const char* id, float v) { if (auto* p = sp->proc.apvts.getParameter (id)) p->setValueNotifyingHost (p->convertTo0to1 (v)); };
                if (r == 200 || r == 201) { sp->chooseScala (r == 201); return; }
                if (r == 202) { sp->proc.clearScala(); sp->repaint(); return; }
                if (r >= 100) set ("homekey", (float) (r - 100));
                else { sp->proc.clearScala(); set ("temper", (float) (r - 1)); }
                sp->repaint();
            });
    }
    else if (meterBox.contains (pos))
    {
        if (e.mods.isAltDown()) { if (auto* p = proc.apvts.getParameter ("master")) { p->beginChangeGesture(); p->setValueNotifyingHost (p->convertTo0to1 (0.0f)); p->endChangeGesture(); repaint(); } }
        else { gesture ("master"); setMaster (pos.x); }
    }
    else if (widthBox.contains (pos) || depthBox.contains (pos))
    {
        const char* id = widthBox.contains (pos) ? "mwidth" : "mdepth";
        if (e.mods.isAltDown()) { if (auto* p = proc.apvts.getParameter (id)) { p->beginChangeGesture(); p->setValueNotifyingHost (p->getDefaultValue()); p->endChangeGesture(); } repaint(); }
        else { gesture (id); dragMini (id, widthBox.contains (pos) ? widthBox : depthBox, pos.x); }
    }
    else if (aBox.contains (pos) || bBox.contains (pos))
    {
        press (aBox.contains (pos) ? aBox : bBox);
        proc.selectSlot (aBox.contains (pos) ? 0 : 1);
        repaint();
    }
    else if (blendBox.contains (pos))
    {
        proc.morphAB (jlimit (0.0f, 1.0f, (float) (pos.x - blendBox.getX() - 4) / (float) (blendBox.getWidth() - 8)));
        repaint();
    }
}

//==============================================================================
HyaloEditor::HyaloEditor (HyaloProcessor& p)
    : AudioProcessorEditor (&p), proc (p), header (p), glass (p), body (p),
      rail (p.apvts, "Glass", "railon"), spindle (p.apvts, "Spindle", "spinon"), barrels (p.apvts, "Barrels", "barrels"),
      ark (p.apvts, "Ark", "arkon"), casing (p.apvts, "Body", "caseon"),
      jacks (p.apvts, "Plectrum", "jackon"), comb (p.apvts, "Tines", "combon"), pipes (p.apvts, "Panharmonicon", "panon"),
      noise (p.apvts, "Action", "acton"), room (p.apvts, "Room", "roomon"),
      sand (p.apvts, "Grains", "sandon"), pendulum (p.apvts, "Pendulum", "pendon"), orrery (p.apvts, "Orrery", "orron"),
      search (p.apvts, "W" + String (CharPointer_UTF8 ("\xc3\xbc")) + "rfelspiel", nullptr), drone (p.apvts, "Drone", "droneon")
{
    addAndMakeVisible (content);
    content.onPaint = [this] (Graphics& g) { paintContent (g); };
    for (Component* c : allModules())
        content.addAndMakeVisible (c);
    content.addAndMakeVisible (header);
    content.addAndMakeVisible (body);

    {
        File f = HyaloProcessor::userPresetDir().getChildFile ("Scheme.txt");
        applyScheme (f.loadFileAsString().getIntValue());
    }
    applySectionColours();

    header.onPage = [this] (int pg) { showPage (pg); };
    content.addAndMakeVisible (glass);

    auto& apvts = p.apvts;
    using RowSpec = std::pair<const char*, const char*>;
    auto fill = [&apvts] (Module& m, std::initializer_list<RowSpec> specs)
    {
        for (auto [id, l] : specs) m.addRow (std::make_unique<Row> (apvts, id, l));
    };
    fill (rail,    { { "pressure", "Pressure" }, { "moisture", "Moisture" }, { "grit", "Grit" }, { "bowspeed", "Bow speed" },
                     { "attack", "Attack" }, { "release", "Release" }, { "lift", "Lift noise" }, { "warmup", "Warm-up drift" } });
    fill (spindle, { { "resonance", "Resonance" }, { "drift", "Drift" }, { "driftrate", "Drift rate" }, { "overlvl", "Overtone level" }, { "swell", "Overtone" },
                     { "third", "Difference tone" }, { "treadle", "Treadle pulse" }, { "bellows", "Wind sag" }, { "irreg", "Key variation" } });
    fill (casing,  { { "level", "Output level" }, { "glasslvl", "Glass level" }, { "case", "Body resonance" }, { "bray", "Buzz" },
                     { "sympathy", "Sympathetic resonance" }, { "keyspread", "Key panning" }, { "eqloud", "Equal loudness" }, { "excite", "Side-chain excite" } });
    fill (jacks,   { { "jacklvl", "Level" }, { "choirs", "Strings per key" }, { "pluckpos", "Pluck position" }, { "quill", "Quill hardness" }, { "buff", "Felt mute" }, { "lute", "Lute stop" } });
    fill (comb,    { { "comblvl", "Level" }, { "combstyle", "Bell level" }, { "tinehard", "Hardness" }, { "tinedecay", "Decay" } });
    fill (pipes,   { { "pipelvl", "Level" }, { "pipereg", "Register" }, { "pipeflue", "Pipe openness" }, { "chiff", "Chiff" }, { "pipespeech", "Pipe attack" },
                     { "pedal", "Bass pipe" }, { "trumpet", "Reed level" }, { "reedstop", "Reed type" } });
    fill (noise,   { { "actlvl", "Level" }, { "acttype", "Mechanism" }, { "actvar", "Variation" }, { "pedalnoise", "Pedal noise" },
                     { "bglvl", "Running noise" }, { "idle", "Noise between notes" },
                     { "janissary", "Percussion level" }, { "janinst", "Percussion type" }, { "janmode", "Percussion trigger" } });
    fill (room,    { { "revmix", "Level" }, { "space", "Room type" }, { "revdecay", "Reverb decay" }, { "echo", "Echo level" }, { "echotype", "Echo type" },
                     { "echotime", "Echo time" }, { "echodiv", "Echo sync" }, { "echowarp", "Echo pitch bend" }, { "roomtone", "Room tone" } });
    fill (sand,    { { "sand", "Level" }, { "grainms", "Grain length" }, { "grainsync", "Grain length sync" }, { "density", "Grain rate" }, { "scatter", "Spray" },
                     { "gpitch", "Grain pitch" }, { "freeze", "Freeze" } });
    fill (pendulum, { { "pendamt", "Level" }, { "pendrate", "Rate" }, { "pendsync", "Rate sync" }, { "pendlen", "Chaos" }, { "pendswing", "Swing" } });
    fill (orrery,  { { "orramt", "Level" }, { "orrmoves", "Target" }, { "orryear", "Cycle length" }, { "orrsync", "Cycle sync" } });
    fill (drone,   { { "dronelvl", "Level" }, { "dronenote", "Note" }, { "droneoct", "Octave" }, { "dronefollow", "Follow keys" }, { "dronefifth", "Add fifth" },
                     { "dronewidth", "Stereo width" }, { "dronedepth", "Distance" } });
    fill (search,  { { "dicebias", "Dice weight" }, { "latch", "Latch" } });

    // the dice (new values for this module's settings) and the undo arrow on each module
    auto snapshot = [this] (Module& m)
    {
        auto ids = m.paramIds(); ids.addArray (m.extraIds);
        m.undoValues.clear();
        for (auto& id : ids) m.undoValues.push_back ({ id, proc.param (id.toRawUTF8()) });
        if (m.powerParam != nullptr) m.undoValues.push_back ({ m.powerParam, proc.param (m.powerParam) });
        return ids;
    };
    auto refresh = [this] { for (auto* c : allModules()) c->repaint(); header.repaint(); };
    auto wire = [this, snapshot, refresh] (Module& m, StringArray extra)
    {
        m.extraIds = extra;
        m.onRandom = [this, &m, snapshot, refresh]
        {
            auto ids = snapshot (m);
            proc.randomiseSection (ids, m.powerParam);
            m.canUndo = true; refresh();
        };
        m.onUndo = [this, &m, refresh]
        {
            if (! m.canUndo) return;
            for (auto& [id, v] : m.undoValues)
                if (auto* prm = proc.apvts.getParameter (id)) prm->setValueNotifyingHost (prm->convertTo0to1 (v));
            m.canUndo = false; refresh();
        };
    };
    for (Module* m : allModules()) wire (*m, {});
    casing.extraIds = { "thickness", "chladni", "chexp" };

    // Barrels and the Wuerfelspiel share the barrel mechanism: Barrels steps through the pins in turn or by
    // dice, the Wuerfelspiel plays Simrock's waltz table. Switching one on switches the other off.
    auto setP1 = [this] (const char* id, float v) { beginP (proc.apvts, id); setP (proc.apvts, id, v); endP (proc.apvts, id); };
    barrels.isOnFn = [this] { return proc.param ("barrels") > 0.5f && roundToInt (proc.param ("seqmode")) < 2; };
    barrels.setOnFn = [this, setP1] (bool on) { if (on && roundToInt (proc.param ("seqmode")) == 2) setP1 ("seqmode", 0.0f); setP1 ("barrels", on ? 1.0f : 0.0f); };
    search.isOnFn = [this] { return proc.param ("barrels") > 0.5f && roundToInt (proc.param ("seqmode")) == 2; };
    search.setOnFn = [this, setP1] (bool on) { if (on) { setP1 ("seqmode", 2.0f); setP1 ("barrels", 1.0f); } else setP1 ("barrels", 0.0f); };
    search.actionText = "Drag MIDI";
    search.onDragFile = [this] { return proc.writeCapturedMidi (16.0); };
    room.glyphH = 112;
    room.actualSize = true;

    // the levels that make each module audible
    drone.levelIds = { "dronelvl" };
    jacks.levelIds = { "jacklvl" };
    comb.levelIds = { "comblvl", "combstyle" };
    pipes.levelIds = { "pipelvl", "trumpet" };
    noise.levelIds = { "actlvl", "bglvl", "janissary" };
    room.levelIds = { "revmix", "echo" };   room.levelOn = 0.3f;
    sand.levelIds = { "sand" };
    orrery.levelIds = { "orramt" };
    pendulum.levelIds = { "pendamt" };
    ark.levelIds = { "arkdepth", "sing" };

    // what each module does, for the help line when the pointer is on its name
    rail.help     = "Glass: the wet finger rubbing the glass rim. Shapes the attack, brightness and roughness of every glass note.";
    drone.help    = "Drone: a held note under everything you play, at the pitch set here or following your lowest key.";
    jacks.help    = "Plectrum: a plucked harpsichord layer, played by the same keys as the glasses.";
    comb.help     = "Tines: a music-box layer of struck steel tines and small bells, played by the same keys.";
    pipes.help    = "Panharmonicon: organ flue pipes and reed pipes, played by the same keys.";
    spindle.help  = "Spindle: how the glasses turn and ring: sustain, slow wobble, a boosted overtone and the difference tone.";
    casing.help   = "Body: the wooden case and the output: body resonance, buzz, levels, panning, loudness and side-chain input.";
    noise.help    = "Action: key clicks and mechanism noise of a historical instrument, and the drum, cymbal and triangle stop, sounding with the notes.";
    room.help     = "Room: reverb and echo on the whole instrument.";
    sand.help     = "Grains: a granular effect that cuts the instrument's own sound into short grains and replays them.";
    orrery.help   = "Orrery: four planets on regular orbits slowly move the tone, Glass or Material settings. Switch off to hold them still.";
    pendulum.help = "Pendulum: a double pendulum moves the Glass and Material settings in a chaotic swing that never repeats.";
    barrels.help  = "Barrels: pinned barrels step through settings in time with the project, and can arpeggiate held keys.";
    ark.help      = "Ark: the text shapes the tone one syllable at a time, and can sing a melody from it while you hold keys.";
    search.help   = "W" + String (CharPointer_UTF8 ("\xc3\xbc")) + "rfelspiel: dice compose a 16-bar waltz from Simrock's 176 measures while you hold keys. It uses the barrels, so Barrels switches off.";

    // in use: on and acting on the sound now; the module's square then blinks every two beats of the project tempo
    auto sounding = [this] { for (size_t i = 0; i < HyaloProcessor::numVoices; ++i) if (proc.uiNote[i].load() >= 0 && proc.uiLevel[i].load() > 0.001f) return true; return false; };
    auto above = [this] (const char* id) { return proc.param (id) > 0.001f; };
    rail.inUse     = [=] { return sounding() && above ("glasslvl"); };
    spindle.inUse  = [=] { return sounding() && above ("glasslvl"); };
    casing.inUse   = [=] { return sounding(); };
    drone.inUse    = [=] { return above ("dronelvl"); };
    jacks.inUse    = [=] { return sounding() && above ("jacklvl"); };
    comb.inUse     = [=] { return sounding() && (above ("comblvl") || above ("combstyle")); };
    pipes.inUse    = [=] { return sounding() && (above ("pipelvl") || above ("trumpet")); };
    noise.inUse    = [=] { return (sounding() && (above ("actlvl") || above ("janissary"))) || above ("bglvl"); };
    room.inUse     = [=] { return sounding() && (above ("revmix") || above ("echo")); };
    sand.inUse     = [=] { return sounding() && above ("sand"); };
    orrery.inUse   = [=] { return above ("orramt"); };
    pendulum.inUse = [=] { return above ("pendamt"); };
    barrels.inUse  = [=] { return true; };
    ark.inUse      = [=] { return above ("arkdepth") || (proc.param ("sing") > 0.5f && proc.keysActiveUi()); };
    search.inUse   = [=] { return proc.keysActiveUi(); };
    // the square blinks once every two beats at the project tempo, on the editor's own clock, so it blinks
    // whether or not Logic is playing
    for (Module* m : allModules()) m->beatPhase = [this]
    {
        const double beats = Time::getMillisecondCounterHiRes() / 1000.0 * jlimit (20.0, 400.0, proc.uiBpm.load()) / 60.0;
        return (float) std::fmod (beats, 2.0) * 0.5f;
    };

    fill (barrels, { { "bdepth", "Level" }, { "every", "Step length" } });
    barrels.addRow (std::make_unique<Row> (apvts, "seqmode", "Step order")).limitSteps (2);
    fill (barrels, { { "chance", "Jump chance" }, { "gradus", "Overtone range" }, { "tpm", "Free rotation" }, { "shift", "Step knock" },
                     { "figures", "Arpeggiator" }, { "latch", "Latch" } });
    barrels.actionText = "Drag MIDI";
    barrels.onDragFile = [this] { return proc.writeCapturedMidi (16.0); };

    ark.field = std::make_unique<ArkField>();
    ark.field->setText (p.getArkText(), false);
    ark.field->applyColourToAllText (col::text, true);
    ark.field->setFont (sans (12.0f));
    ark.field->applyFontToAllText (sans (12.0f), true);
    ark.field->applyFontToAllText (sans (11.0f));
    ark.field->setColour (TextEditor::backgroundColourId, col::inset);
    ark.field->setColour (TextEditor::textColourId, col::text);
    ark.field->setColour (TextEditor::outlineColourId, col::faint);
    ark.field->setColour (TextEditor::focusedOutlineColourId, col::mid);
    ark.field->setColour (TextEditor::highlightColourId, col::faint);
    ark.field->setColour (CaretComponent::caretColourId, col::text);
    ark.field->setIndents (8, 7);
    ark.field->onTextChange = [this] { proc.setArkText (ark.field->getText()); ark.repaint(); };
    ark.field->onCommit = [this] { proc.setArkText (ark.field->getText()); };
    ark.addAndMakeVisible (*ark.field);
    fill (ark, { { "arkdepth", "Level" }, { "sing", "Singing" }, { "arktable", "Melody source" }, { "florid", "Melody style" }, { "syllable", "Note value" }, { "strict", "Text rule" } });

    // glyphs (220 x 136 wells)
    rail.drawGlyph = [this] (Graphics& g, Rectangle<float> r)
    {
        const float moist = proc.param ("moisture"), vb = 0.12f + 0.55f * proc.param ("bowspeed"), grit = proc.param ("grit");
        const float cx = r.getCentreX(), cy = r.getCentreY() - 6.0f, sx = r.getWidth() * 0.44f, sy = 40.0f;
        g.setColour (gk::faint ());
        g.drawHorizontalLine ((int) cy, 10, r.getRight() - 10);
        g.drawVerticalLine ((int) cx, 10, r.getBottom() - 10);
        auto curve = [&] (float k)
        {
            Path p;
            for (int i = 0; i <= 160; ++i)
            {
                const float x = -0.5f + (float) i / 160.0f, y = x * k * std::exp (0.5f - 0.5f * k * k * x * x);
                const Point<float> q (cx + sx * 2.0f * x, cy - sy * y);
                if (i == 0) p.startNewSubPath (q); else p.lineTo (q);
            }
            return p;
        };
        const float kDry = 2.8f / vb, k = (1.6f + 1.2f * (1.0f - moist)) / vb;
        Path dashed; const float dl[] = { 2.0f, 3.0f };
        PathStrokeType (1.0f).createDashedStroke (dashed, curve (kDry), dl, 2);
        g.setColour (gk::mid ().withAlpha (0.7f)); g.fillPath (dashed);
        g.setColour (gk::ink ()); g.strokePath (curve (k), PathStrokeType (1.5f));
        const float xo = 1.3f / k;
        g.fillPath (circle ({ cx + sx * 2.0f * xo, cy - sy * xo * k * std::exp (0.5f - 0.5f * 1.69f) }, 3.2f));
        Random rnd (3);
        g.setColour (gk::mid ());
        const int n = 4 + (int) (40.0f * grit);
        for (int i = 0; i < n; ++i)
        {
            const float x = 12.0f + rnd.nextFloat() * (r.getWidth() - 24.0f), h = 2.0f + rnd.nextFloat() * 5.0f;
            g.drawVerticalLine ((int) x, r.getBottom() - 10.0f - h, r.getBottom() - 10.0f);
        }
        // the friction law the model uses, phi(x) = x k e^(1/2 - (kx)^2 / 2), k set by moisture and speed:
        // its peak is the static limit where the wet finger lets go of the glass
        label (g, "Slip speed", { r.getRight() - 90.0f, r.getBottom() - 34.0f, 80.0f, 10.0f }, Justification::centredRight, gk::mid (), sans (8.5f));
        label (g, "Grip", { r.getCentreX() + 4.0f, 8.0f, 80.0f, 10.0f }, Justification::centredLeft, gk::mid (), sans (8.5f));
    };

    spindle.drawGlyph = [this] (Graphics& g, Rectangle<float> r)
    {
        // Franklin's arrangement in elevation: graduated bowls nested on an iron spindle, turned by the
        // flywheel at the left. The flywheel's spokes turn at the bowing speed; the bowls' rims lean with
        // drift; the bowl at the overtone's position is marked.
        const float drift = proc.param ("drift"), speed = proc.param ("bowspeed"), tr = proc.param ("treadle");
        const int ot = jlimit (2, 16, roundToInt (proc.param ("swell")));
        const float cy = 64.0f, x0 = 62.0f, x1 = r.getRight() - 12.0f;
        // spindle
        g.setColour (gk::mid ()); g.fillRect (Rectangle<float> (x0 - 34.0f, cy - 1.0f, x1 - x0 + 34.0f, 2.0f));
        // flywheel with six spokes
        const Point<float> fc (x0 - 30.0f, cy);
        spinAngle += 0.05f + 0.25f * speed * (1.0f + 0.5f * tr * std::sin (time * 5.3f));
        g.setColour (gk::ink ()); g.strokePath (circle (fc, 22.0f), PathStrokeType (1.4f));
        for (int k = 0; k < 6; ++k)
        {
            const float a2 = spinAngle + (float) k * MathConstants<float>::pi / 3.0f;
            g.drawLine (fc.x, fc.y, fc.x + 22.0f * std::cos (a2), fc.y + 22.0f * std::sin (a2), 1.0f);
        }
        // nested bowls, largest at the left, each a half-ellipse opening to the right
        const int n = 9;
        for (int k = 0; k < n; ++k)
        {
            const float bx = x0 + (x1 - x0 - 10.0f) * (float) k / (float) (n - 1);
            const float hgt = 46.0f - 3.6f * (float) k;
            const float lean = drift * 3.0f * std::sin (time * 0.8f + (float) k);
            Path bowl;
            bowl.startNewSubPath (bx + 8.0f + lean, cy - hgt);
            bowl.quadraticTo (bx - 6.0f, cy - hgt, bx - 6.0f, cy);
            bowl.quadraticTo (bx - 6.0f, cy + hgt, bx + 8.0f - lean, cy + hgt);
            const bool mark = (k + 2) == ot;
            g.setColour (mark ? acc() : gk::ink ().withAlpha (0.75f));
            g.strokePath (bowl, PathStrokeType (mark ? 1.8f : 1.1f));
        }
        label (g, "Harmonic " + String (ot) + " boosted", { x0 - 54.0f, 116.0f, 120.0f, 12.0f }, Justification::centredLeft, gk::mid (), sans (8.5f));
    };
    // Barrels, unrolled into one long strip, read left to right like a barrel turning:
    // top, the figure the barrels play on your held keys (Play keys on), sixteen steps, with the playhead;
    // below, the pins: sixteen columns (barrel A variations 1-8, then B 1-8), eight rows of what a pin
    // lifts. The column playing is lit. Click a square to set or pull a pin.
    static constexpr float pinTop = 62.0f, pinCell = 6.0f, pinX = 14.0f;
    barrels.drawGlyph = [this] (Graphics& g, Rectangle<float> r)
    {
        const bool on = barrels.isOn(), playing = proc.param ("figures") > 0.5f, dice = proc.param ("seqmode") > 0.5f;
        const int state = on ? proc.uiState.load() : 0;
        const float x0 = pinX, x1 = r.getRight() - 14.0f, w = x1 - x0;
        if (false)
        {
            // Walzer: the sixteen bars of this piece, each the measure the dice chose from the table
            const float sw = w / 16.0f, fy = 12.0f, fh = 36.0f;
            const int now = proc.uiWurfelBar.load();
            for (int b = 0; b < 16; ++b)
            {
                const auto cell = Rectangle<float> (x0 + sw * (float) b, fy, sw, fh);
                if (b == now && playing) { g.setColour (acc().withAlpha (0.25f)); g.fillRect (cell); }
                g.setColour (gk::faint ()); g.drawRect (cell, 0.5f);
                const int meas = proc.uiWurfel[(size_t) b].load();
                if (meas > 0)
                    label (g, String (meas), cell.withTrimmedTop (fh * 0.5f - 6.0f).withHeight (12.0f), Justification::centred,
                           b == now && playing ? gk::text () : gk::mid (), sans (8.0f));
            }
            label (g, playing ? "Walzer: measure " + String (proc.uiMeasure.load()) + " of 176, dice " + String (proc.uiDice.load()) : String ("Walzer, keys off"),
                   { x0, 0.0f, w, 11.0f }, Justification::centredLeft, gk::mid (), sans (8.5f));
            return;
        }
        // figure strip
        const juce::String fig (HyaloProcessor::figureForState (state));
        const float sw = w / 16.0f, fy = 12.0f, fh = 36.0f;
        g.setColour (gk::faint ());
        for (int k = 0; k <= 16; ++k) g.drawVerticalLine ((int) (x0 + sw * (float) k), fy, fy + fh);
        g.drawHorizontalLine ((int) (fy + fh), x0, x1);
        const int step = (int) (std::floor (proc.uiPpq.load() * 4.0)) % 16;
        for (int k = 0; k < 16; ++k)
        {
            const auto c = fig[k];
            int tone = -1, oct = 0;
            if (c >= '0' && c <= '3') tone = c - '0';
            else if (c >= 'a' && c <= 'd') { tone = c - 'a'; oct = 1; }
            else if (c >= 'A' && c <= 'D') { tone = c - 'A'; oct = -1; }
            const float x = x0 + sw * (float) k;
            if (c == '-') { g.setColour (acc().withAlpha (0.5f)); g.drawHorizontalLine ((int) (fy + fh - 6.0f), x, x + sw); }
            if (tone >= 0)
            {
                const float y = fy + fh - 6.0f - (float) tone * 6.0f - (float) oct * 8.0f + 8.0f;
                g.setColour (k == step && playing ? gk::text () : acc());
                g.fillRect (x + 1.5f, jlimit (fy, fy + fh - 3.0f, y - 3.0f), sw - 3.0f, 3.0f);
            }
        }
        if (playing) { g.setColour (gk::text ().withAlpha (0.25f)); g.fillRect (x0 + sw * (float) step, fy, sw, fh); }
        label (g, playing ? "Arpeggiator on: playing the held keys" : "Arpeggiator off", { x0, 0.0f, w, 11.0f }, Justification::centredLeft, gk::mid (), sans (8.5f));
        // pins: sixteen columns, eight rows
        const auto pins = proc.getPins();
        const float cw = w / 16.0f;
        for (int col16 = 0; col16 < 16; ++col16)
        {
            const bool lit = on && state == col16;
            if (lit) { g.setColour (acc().withAlpha (0.18f)); g.fillRect (x0 + cw * (float) col16, pinTop - 2.0f, cw, pinCell * 8.0f + 4.0f); }
            for (int row = 0; row < mech::numRows; ++row)
            {
                const bool pinned = (pins[(size_t) col16] >> row) & 1;
                const float cx = x0 + cw * ((float) col16 + 0.5f), cy = pinTop + pinCell * ((float) row + 0.5f);
                if (pinned) { g.setColour (lit ? gk::text () : acc()); g.fillRect (cx - 2.0f, cy - 2.0f, 4.0f, 4.0f); }
                else { g.setColour (gk::faint ()); g.fillRect (cx - 0.5f, cy - 0.5f, 1.0f, 1.0f); }
            }
        }
        g.setColour (gk::mid ()); g.drawVerticalLine ((int) (x0 + cw * 8.0f), pinTop - 4.0f, pinTop + pinCell * 8.0f + 4.0f);
        label (g, dice ? ("Dice " + String (proc.uiDice.load())) : String ("Steps 1 to 8"), { x0, pinTop + pinCell * 8.0f + 4.0f, 80.0f, 11.0f }, Justification::centredLeft, gk::mid (), sans (8.5f));
        label (g, "Steps 9 to 16", { x0 + cw * 8.0f + 4.0f, pinTop + pinCell * 8.0f + 4.0f, 60.0f, 11.0f }, Justification::centredLeft, gk::mid (), sans (8.5f));
        if (dice)
        {
            // two dice: the chance of each sum 2 to 12 is (6 - |s - 7|) / 36, the Wuerfelspiel's table
            // read most often at its middle column; the last throw is lit
            const float bx1 = x1, bx0 = x1 - 66.0f, by = pinTop + pinCell * 8.0f + 15.0f;
            for (int sum = 2; sum <= 12; ++sum)
            {
                const float hgt = 12.0f * (float) (6 - std::abs (sum - 7)) / 6.0f, x = bx0 + (bx1 - bx0) * (float) (sum - 2) / 10.0f;
                g.setColour (sum == proc.uiDice.load() ? acc() : gk::ink ().withAlpha (0.6f));
                g.fillRect (Rectangle<float> (x - 1.5f, by - hgt, 3.0f, hgt));
            }
        }
        if (on) label (g, "Step " + String (state + 1) + " of 16, harmonic " + String (proc.uiSwell.load()),
                       { x1 - 120.0f, 0.0f, 120.0f, 11.0f }, Justification::centredRight, gk::mid (), sans (8.5f));
    };
    barrels.onGlyph = [this] (Point<float> q, int phase)
    {
        if (phase != 0) return;
        const float w = 220.0f - 14.0f - pinX, cw = w / 16.0f;
        const int c16 = (int) std::floor ((q.x - pinX) / cw), row = (int) std::floor ((q.y - pinTop) / pinCell);
        if (c16 >= 0 && c16 < 16 && row >= 0 && row < mech::numRows) proc.togglePin (c16, row);
    };

    // Ark: the text scanned into long and short syllables; the one sounding is drawn in ink
    ark.drawGlyph = [this] (Graphics& g, Rectangle<float> r)
    {
        const auto syl = mech::scan (ark.field->getText(), proc.param ("strict") > 0.5f);
        if (syl.empty()) { label (g, "Type a line of verse below", r, Justification::centred, gk::mid (), sans (11.0f)); return; }
        const int cur = proc.uiSyllable.load();
        const int first = cur < 0 ? 0 : jmax (0, jmin ((int) syl.size() - 6, cur - 2));
        if (proc.param ("arktable") > 0.5f && cur >= 0 && cur < (int) syl.size())
        {
            auto tabled = syl;
            Random tr ((int64) ark.field->getText().hashCode64());
            mech::setFromTables (tabled, tr);
            const auto& s = tabled[(size_t) cur];
            if (s.pinax >= 0)
                label (g, "Kircher table " + String (s.pinax == 0 ? "I" : "II") + ", " + String (s.column) + "-syllable line; scale steps "
                          + String (s.degree[0]) + ", " + String (s.degree[1]) + ", " + String (s.degree[2]) + ", " + String (s.degree[3]),
                       { 10.0f, 2.0f, r.getWidth() - 20.0f, 12.0f }, Justification::centredLeft, gk::mid (), sans (8.5f));
        }
        const float w = (r.getWidth() - 20.0f) / 6.0f;
        for (int k = 0; k < 6 && first + k < (int) syl.size(); ++k)
        {
            const auto& sy = syl[(size_t) (first + k)];
            const bool now = first + k == cur;
            const float mx = 10.0f + w * (float) k + w / 2.0f;
            label (g, sy.text, { mx - w / 2, 50, w, 16 }, Justification::centred, now ? gk::text () : gk::mid (), sans (13.0f, now));
            g.setColour (now ? gk::text () : gk::ink ().withAlpha (0.7f));
            if (sy.longQ) g.drawLine (mx - 7, 36, mx + 7, 36, 1.5f);
            else { Path br; br.startNewSubPath (mx - 6, 32); br.quadraticTo (mx, 41, mx + 6, 32); g.strokePath (br, PathStrokeType (1.4f)); }
            if (now) g.fillRect (mx - 9.0f, 70.0f, 18.0f, 2.0f);
        }
        // the rhythm of the whole line, long = two units
        float total = 0.0f;
        for (auto& sy : syl) total += sy.longQ ? 2.0f : 1.0f;
        const float u = (r.getWidth() - 28.0f) / jmax (8.0f, total);
        float rx = 14.0f;
        for (size_t i = 0; i < syl.size(); ++i)
        {
            const float len = (syl[i].longQ ? 2.0f : 1.0f) * u;
            g.setColour ((int) i == cur ? gk::text () : (syl[i].longQ ? gk::ink ().withAlpha (0.75f) : gk::mid ()));
            g.fillRect (rx, 92.0f, jmax (1.0f, len - 2.0f), 4.0f);
            rx += len;
        }
        g.setColour (gk::faint ()); g.drawHorizontalLine (104, 14, r.getRight() - 14);
    };

    casing.drawGlyph = [this] (Graphics& g, Rectangle<float> r)
    {
        static const float cf[8] = { 190, 320, 480, 730, 1060, 1540, 2290, 3420 };
        const float thick = proc.param ("thickness"), amt = proc.param ("case"), bray = proc.param ("bray");
        auto xf = [&] (float hz) { return 10.0f + (r.getWidth() - 20.0f) * std::log (hz / 100.0f) / std::log (60.0f); };
        const float base = r.getBottom() - 30.0f;
        Path p;
        for (int i = 0; i <= 200; ++i)
        {
            const float hz = 100.0f * std::pow (60.0f, (float) i / 200.0f);
            float m = 0;
            for (int j = 0; j < 8; ++j) { const float fc = cf[j] * (0.85f + 0.3f * thick), q = 5.0f + (float) j, x = hz / fc - fc / hz; m += 1.0f / std::sqrt (1.0f + q * q * x * x); }
            const Point<float> pt (xf (hz), base - (6.0f + 20.0f * amt) * m);
            if (i == 0) p.startNewSubPath (pt); else p.lineTo (pt);
        }
        g.setColour (gk::faint ()); g.drawHorizontalLine ((int) base, 10, r.getRight() - 10);
        Path dashed; const float dl[] = { 2.0f, 3.0f };
        Path v; v.startNewSubPath (xf (1200), 14); v.lineTo (xf (1200), base);
        PathStrokeType (1.0f).createDashedStroke (dashed, v, dl, 2);
        g.setColour (gk::mid ().withAlpha (0.4f + 0.6f * bray)); g.fillPath (dashed);
        label (g, "Buzz", { xf (1200) + 4, 12, 40, 12 }, Justification::centredLeft, gk::mid (), sans (8.5f));
        g.setColour (gk::ink ()); g.strokePath (p, PathStrokeType (1.4f));
        label (g, "100", { 10, base + 6, 40, 12 }, Justification::centredLeft, gk::mid (), sans (8.5f));
        label (g, "1k", { xf (1000) - 20, base + 6, 40, 12 }, Justification::centred, gk::mid (), sans (8.5f));
        label (g, "6k", { r.getRight() - 50, base + 6, 40, 12 }, Justification::centredRight, gk::mid (), sans (8.5f));
    };

    // ---- Stops page drawings ----
    jacks.drawGlyph = [this] (Graphics& g, Rectangle<float> r)
    {
        // Above: the strings for one key (Strings per key), each a line from nut to bridge, with a mark where
        // it is plucked (Pluck position) and, with Felt mute up, a felt pad by the bridge.
        // Below: the harmonics the pluck gives. Plucking at a fraction p of the length silences every harmonic
        // n with n p whole and weakens the rest by |sin (n pi p)| / n; a harder quill keeps more of the high ones.
        const float pos = proc.param ("pluckpos"), quillH = proc.param ("quill"), buff = proc.param ("buff");
        const bool lute = proc.param ("lute") > 0.5f;
        const int choirs = jlimit (0, 3, roundToInt (proc.param ("choirs")));
        const int nStr = choirs == 0 ? 1 : choirs == 3 ? 3 : 2;
        const float x0 = 16.0f, x1 = r.getRight() - 16.0f;
        const float p = lute ? 0.04f : pos, px = x0 + (x1 - x0) * p;
        g.setColour (gk::mid ()); g.fillRect (x0 - 3.0f, 8.0f, 2.0f, 8.0f * (float) nStr + 6.0f); g.fillRect (x1 + 1.0f, 8.0f, 2.0f, 8.0f * (float) nStr + 6.0f);
        for (int s2 = 0; s2 < nStr; ++s2)
        {
            const float y = 14.0f + 8.0f * (float) s2;
            g.setColour (gk::ink ()); g.fillRect (Rectangle<float> (x0, y - 0.5f, x1 - x0, 1.0f));
            g.setColour (acc()); g.fillRect (Rectangle<float> (px - 1.5f, y - 3.0f, 3.0f, 6.0f));
        }
        if (buff > 0.01f) { g.setColour (gk::mid ().withAlpha (0.3f + 0.6f * buff)); g.fillRect (Rectangle<float> (x0 + 6.0f, 9.0f, 10.0f, 8.0f * (float) nStr + 4.0f)); }
        label (g, "Nut", { x0, 2.0f, 40.0f, 8.0f }, Justification::centredLeft, gk::mid (), sans (7.5f));
        label (g, "Bridge", { x1 - 40.0f, 2.0f, 40.0f, 8.0f }, Justification::centredRight, gk::mid (), sans (7.5f));
        const float base = r.getBottom() - 12.0f, top = 18.0f + 8.0f * (float) nStr, hMax = base - top;
        const int nh = 16;
        const float bw = (x1 - x0) / (float) nh;
        for (int n = 1; n <= nh; ++n)
        {
            const float amp = std::abs (std::sin ((float) n * MathConstants<float>::pi * p)) / std::pow ((float) n, 1.6f - 0.8f * quillH) * (1.0f - 0.7f * buff * (float) (n - 1) / (float) nh);
            const float h = hMax * jlimit (0.0f, 1.0f, amp * 1.6f);
            g.setColour (acc().withAlpha (0.85f));
            g.fillRect (Rectangle<float> (x0 + bw * (float) (n - 1) + 1.0f, base - h, bw - 2.0f, h));
        }
        g.setColour (gk::faint ()); g.fillRect (Rectangle<float> (x0, base, x1 - x0, 1.0f));
        label (g, "Harmonics 1 to 16", { x0, base + 1.0f, 100.0f, 10.0f }, Justification::centredLeft, gk::mid (), sans (7.5f));
    };
    comb.drawGlyph = [this] (Graphics& g, Rectangle<float> r)
    {
        // The comb as a maker cuts it: a steel tine's pitch goes as 1 / length^2 (a clamped-free bar),
        // so each tine of a chromatic comb from C4 is the C4 tine's length times 2^(-k/24). Tines now
        // sounding are lit. Below, the tine's partials 1 : 6.27 : 17.55 : 34.39 on a log scale.
        const float x0 = 14.0f, x1 = r.getRight() - 14.0f, top = 12.0f, maxL = 78.0f;
        const int n = 25;
        g.setColour (gk::text ()); g.fillRect (Rectangle<float> (x0 - 4.0f, top - 6.0f, x1 - x0 + 8.0f, 6.0f));   // the bed
        bool lit[25] = {};
        float lev[25] = {};
        for (size_t i = 0; i < HyaloProcessor::numVoices; ++i)
        {
            const int nn = proc.uiNote[i].load() - 60;
            if (nn >= 0 && nn < n) { lit[nn] = true; lev[nn] = jmax (lev[nn], proc.uiLevel[i].load()); }
        }
        const float live = (proc.param ("comblvl") + proc.param ("combstyle")) > 0.01f ? 1.0f : 0.0f;
        for (int k = 0; k < n; ++k)
        {
            const float x = x0 + (x1 - x0) * (float) k / (float) (n - 1);
            const float len = maxL * std::pow (2.0f, -(float) k / 24.0f);
            // a sounding tine swings, its tip moving most (the clamped-free bar's first mode)
            const float tip = live * (lit[k] ? 3.5f * jlimit (0.0f, 1.0f, lev[k] * 6.0f) * std::sin (time * (14.0f + (float) k)) : 0.0f);
            Path tine;
            tine.startNewSubPath (x, top);
            tine.quadraticTo (x, top + len * 0.6f, x + tip, top + len);
            g.setColour (lit[k] ? acc() : gk::ink ().withAlpha (0.8f));
            g.strokePath (tine, PathStrokeType (3.0f, PathStrokeType::mitered, PathStrokeType::butt));
        }
        static const float ratio[4] = { 1.0f, 6.267f, 17.547f, 34.386f };
        const float base = 124.0f;
        g.setColour (gk::faint ()); g.fillRect (Rectangle<float> (x0, base, x1 - x0, 1.0f));
        label (g, "Tine overtones, in multiples of the note", { x0, base - 12.0f, 200.0f, 10.0f }, Justification::centredLeft, gk::mid (), sans (7.5f));
        for (int m = 0; m < 4; ++m)
        {
            const float x = x0 + (x1 - x0) * std::log (ratio[m]) / std::log (40.0f);
            const float h = 18.0f / std::sqrt ((float) (m + 1)) * (m == 0 ? 1.0f : 0.4f + 0.6f * proc.param ("tinehard"));
            g.setColour (gk::ink ()); g.fillRect (Rectangle<float> (x - 1.0f, base - h, 2.0f, h));
            label (g, String (ratio[m], m == 0 ? 0 : 1), { x - 20.0f, base + 2.0f, 40.0f, 10.0f }, Justification::centred, gk::mid (), sans (8.5f));
        }
    };
    pipes.drawGlyph = [this] (Graphics& g, Rectangle<float> r)
    {
        // 16, 8 and 4 foot pipes, lengths 4:2:1; a cap marks stopped pipes; weight shows the register
        const float reg = proc.param ("pipereg"), flue = proc.param ("pipeflue"), lvl = proc.param ("pipelvl"), ped = proc.param ("pedal");
        static const char* feet[3] = { "16", "8", "4" };
        for (int i = 0; i < 3; ++i)
        {
            float wt = jmax (0.0f, 1.0f - std::abs (reg - (float) i));
            if (i == 0) wt = jmax (wt, ped);
            const float len = 96.0f / std::pow (2.0f, (float) i) * 0.95f + 8.0f, pw = 16.0f - 3.0f * (float) i;
            const float x = 30.0f + 62.0f * (float) i, base = 118.0f, top = base - len;
            g.setColour (gk::ink ().withAlpha (0.2f + 0.8f * wt * jmax (lvl, ped)));
            g.drawRect (Rectangle<float> (x, top, pw, len - 12.0f), 1.2f);
            Path foot; foot.startNewSubPath (x, base - 12.0f); foot.lineTo (x + pw * 0.5f, base); foot.lineTo (x + pw, base - 12.0f);
            g.strokePath (foot, PathStrokeType (1.2f));
            g.drawLine (x, base - 22.0f, x + pw, base - 22.0f, 1.0f);   // the mouth
            if (flue < 0.5f) g.fillRect (x - 2.0f, top - 4.0f, pw + 4.0f, 4.0f);
            label (g, feet[i], { x + pw + 4.0f, base - 12.0f, 20.0f, 12.0f }, Justification::centredLeft, gk::mid (), sans (8.5f));
        }
    };
    noise.drawGlyph = [this] (Graphics& g, Rectangle<float> r)
    {
        // The mechanism's own sounds as you play. Up: pitch, 100 Hz to 8 kHz on a log scale. Across: the
        // last two seconds, now at the right. Each key leaves the knocks of its action at their pitches:
        // filled when the key goes down, open when it comes up, wider when louder, scattered in pitch
        // by Variation exactly as the model scatters them. The column at the right is one key's set.
        struct Ev { float ms, hz, lvl, spread; bool up; };
        static const std::vector<Ev> acts[5] = {
            { { 0, 4800, .25f, .3f, false }, { 4, 1150, .35f, .25f, false }, { 20, 210, .5f, .2f, false }, { 15, 420, .45f, .25f, true } },
            { { 0, 760, .4f, .3f, false }, { 6, 640, .3f, .3f, false }, { 12, 115, .6f, .15f, false }, { 0, 260, .5f, .2f, true }, { 10, 1900, .15f, .3f, true } },
            { { 0, 5200, .2f, .35f, false }, { 0, 7300, .12f, .3f, false }, { 9, 2300, .18f, .3f, false }, { 0, 6100, .1f, .3f, true } },
            { { 0, 1200, .25f, .3f, false }, { 320, 2600, .25f, 0, false }, { 0, 85, .4f, .2f, true } },
            { { 0, 2400, .3f, .3f, false }, { 7, 3100, .15f, .25f, false }, { 14, 3100, .15f, .25f, false }, { 21, 3100, .15f, .25f, false },
              { 0, 1700, .35f, .3f, true }, { 12, 240, .3f, .2f, true } } };
        static const char* names[5] = { "Harpsichord action", "Organ action", "Music box movement", "Glass harmonica spindle", "Componium barrels" };
        const int t = jlimit (0, 4, roundToInt (proc.param ("acttype")));
        const float lvl = proc.eff ("actlvl"), var = proc.param ("actvar");
        const float x0 = 30.0f, legendW = 54.0f, x1 = r.getRight() - 10.0f - legendW, y0 = 10.0f, y1 = r.getBottom() - 30.0f;
        auto Y = [&] (float hz) { return y1 - (y1 - y0) * std::log (jlimit (100.0f, 8000.0f, hz) / 100.0f) / std::log (80.0f); };
        const double now = proc.uiClock.load(), window = 2.0;
        auto X = [&] (double tt) { return x1 - (x1 - x0) * (float) ((now - tt) / window); };
        for (float hz : { 100.0f, 1000.0f, 5000.0f })
        {
            g.setColour (gk::faint ()); g.fillRect (Rectangle<float> (x0, std::round (Y (hz)), x1 - x0, 1.0f));
            label (g, hz >= 1000.0f ? String ((int) hz / 1000) + "k" : String ((int) hz), { 2.0f, Y (hz) - 6.0f, 24.0f, 12.0f }, Justification::centredRight, gk::mid (), sans (8.5f));
        }
        g.setColour (gk::faint ()); g.fillRect (Rectangle<float> (x1 + 6.0f, y0, 1.0f, y1 - y0));
        // the played keys
        auto mark = [&] (float x, float hz, float w, bool up, Colour c)
        {
            const auto m = Rectangle<float> (w, up ? 4.0f : 3.0f).withCentre ({ x, Y (hz) });
            g.setColour (c);
            if (up) g.drawRect (m, 1.0f); else g.fillRect (m);
        };
        for (int k = 0; k < HyaloProcessor::keyRing; ++k)
        {
            const auto e = proc.keyEvent (k);
            if (e.note < 0 || now - e.t > window) break;
            const float fade = 1.0f - (float) ((now - e.t) / window);
            Random jr ((int64) (e.t * 48000.0) + e.note);   // each key its own scatter, held while it is drawn
            const float vel = e.up ? 0.7f : jmax (0.3f, e.vel);
            for (const auto& ev : acts[t])
            {
                if (ev.up != e.up) continue;
                const float hz = ev.hz * (1.0f + var * ev.spread * (2.0f * jr.nextFloat() - 1.0f));
                const double tt = e.t + ev.ms * 0.001;
                if (tt > now) continue;
                mark (X (tt), hz, 3.0f + 14.0f * ev.lvl * vel * jmax (0.15f, lvl), e.up, (lvl > 0.001f ? acc() : gk::mid ()).withAlpha (0.25f + 0.75f * fade));
            }
        }
        // one key's set: down and up
        label (g, "Down", { x1 + 8.0f, y1 + 2.0f, 26.0f, 11.0f }, Justification::centred, gk::mid (), sans (8.5f));
        label (g, "Up", { x1 + 36.0f, y1 + 2.0f, 22.0f, 11.0f }, Justification::centred, gk::mid (), sans (8.5f));
        for (const auto& ev : acts[t])
            mark (x1 + (ev.up ? 47.0f : 21.0f), ev.hz, 4.0f + 10.0f * ev.lvl, ev.up, gk::ink ());
        label (g, "2 s", { x0, y1 + 2.0f, 30.0f, 11.0f }, Justification::centredLeft, gk::mid (), sans (8.5f));
        label (g, "Now", { x1 - 30.0f, y1 + 2.0f, 30.0f, 11.0f }, Justification::centredRight, gk::mid (), sans (8.5f));
        label (g, names[t], { x0, r.getBottom() - 15.0f, r.getWidth() - x0 - 10.0f, 12.0f }, Justification::centredLeft, gk::mid (), sans (8.5f));
    };
    room.drawGlyph = [this] (Graphics& g, Rectangle<float> r)
    {
        // What one note leaves in the room over 4 seconds: the reverb as a fading area (as tall as Reverb mix,
        // as long as Reverb decay), the echo's repeats as bars. A line runs from the last key played.
        static const float t60s[6] = { 3.5f, 1.4f, 0.7f, 2.2f, 3.0f, 7.0f };
        static const float eT[4] = { 1.0f, 0.31f, 0.17f, 0.26f }, eFb[4] = { 0.38f, 0.62f, 0.86f, 0.66f };
        const int sp = jlimit (0, 5, roundToInt (proc.param ("space"))), et = jlimit (0, 3, roundToInt (proc.param ("echotype")));
        const float mix = proc.eff ("revmix"), decay = proc.param ("revdecay"), echo = proc.eff ("echo"), etime = proc.param ("echotime");
        const float t60 = sp == 0 ? decay : t60s[sp] * decay / 3.5f, span = 4000.0f;
        float age = 1.0e9f;
        for (int k = 0; k < HyaloProcessor::keyRing; ++k)
        {
            const auto e = proc.keyEvent (k);
            if (e.note < 0) break;
            if (! e.up) { age = (float) ((proc.uiClock.load() - e.t) * 1000.0); break; }
        }
        const float x0 = 12.0f, x1 = r.getRight() - 12.0f, base = r.getBottom() - 15.0f, hMax = base - 20.0f;
        auto X = [&] (float tms) { return x0 + (x1 - x0) * jlimit (0.0f, 1.0f, tms / span); };
        g.setColour (gk::faint ()); g.fillRect (Rectangle<float> (x0, base, x1 - x0, 1.0f));
        if (mix > 0.001f)
        {
            Path area; area.startNewSubPath (x0, base);
            for (int i = 0; i <= 120; ++i)
            {
                const float tms = span * (float) i / 120.0f;
                area.lineTo (X (tms), base - hMax * mix * std::pow (10.0f, -3.0f * tms / (t60 * 1000.0f)));
            }
            area.lineTo (x1, base); area.closeSubPath();
            g.setColour (acc().withAlpha (0.35f)); g.fillPath (area);
        }
        const float period = et == 0 ? etime : eT[et] * 1000.0f * etime / 380.0f;
        for (int k = 1; k <= 40 && echo > 0.01f; ++k)
        {
            const float tms = period * (float) k, a = hMax * echo * std::pow (eFb[et], (float) (k - 1));
            if (tms > span || a < 1.0f) break;
            g.setColour (gk::text ()); g.fillRect (Rectangle<float> (X (tms) - 1.0f, base - a, 2.0f, a));
        }
        if (age < span) { g.setColour (gk::mid ()); g.fillRect (Rectangle<float> (X (age) - 0.5f, base - hMax, 1.0f, hMax)); }
        for (int s = 0; s <= 4; ++s)
            label (g, String (s) + (s == 4 ? " s" : ""), { X ((float) s * 1000.0f) - (s == 0 ? 0.0f : s == 4 ? 30.0f : 15.0f), base + 2.0f, 30.0f, 11.0f },
                   s == 0 ? Justification::centredLeft : s == 4 ? Justification::centredRight : Justification::centred, gk::mid (), sans (8.5f));
        label (g, mix > 0.001f ? "Reverb fades out in " + String (t60, 1) + " s" : String ("Reverb off"), { x0, 3.0f, 160.0f, 11.0f }, Justification::centredLeft, gk::text (), sans (8.5f));
        label (g, echo <= 0.01f ? String ("Echo off") : proc.param ("echodiv") > 0.5f ? "Echo every " + stepName ("echodiv", roundToInt (proc.param ("echodiv")))
                                                  : "Echo every " + String (period / 1000.0f, 1) + " s", { x1 - 120.0f, 3.0f, 120.0f, 11.0f }, Justification::centredRight, gk::text (), sans (8.5f));
    };
    sand.drawGlyph = [this] (Graphics& g, Rectangle<float> r)
    {
        // A chart of the grains. Across: where in the last 1.5 s each grain is taken from (now at the
        // right). Up: its transposition, on lines at the octaves, fifths and unison. Each grain is
        // drawn as long as it lasts.
        const float amt = proc.param ("sand"), gms = proc.param ("grainms"), dens = proc.param ("density"), sc = proc.param ("scatter");
        const float gp = proc.param ("gpitch"), frz = proc.param ("freeze");
        const float x0 = 30.0f, x1 = r.getRight() - 10.0f, y0 = 12.0f, y1 = r.getBottom() - 20.0f;
        auto Y = [&] (float st) { return (y0 + y1) * 0.5f - st / 24.0f * (y1 - y0); };
        for (int st : { -12, -7, 0, 7, 12 })
        {
            g.setColour (st == 0 ? gk::mid () : gk::faint ()); g.fillRect (Rectangle<float> (x0, std::round (Y ((float) st)), x1 - x0, 1.0f));
            label (g, (st > 0 ? "+" : "") + String (st), { 4.0f, Y ((float) st) - 6.0f, 22.0f, 12.0f }, Justification::centredRight, gk::mid (), sans (8.5f));
        }
        for (int k = 0; k <= 3; ++k)
        {
            const float tx = std::round (x0 + (x1 - x0) * (float) k / 3.0f);
            g.setColour (gk::faint ()); g.fillRect (Rectangle<float> (tx, y1 + 2.0f, 1.0f, 3.0f));
            label (g, String (1.5f - 0.5f * (float) k, 1) + " s", { tx - 18.0f - (k == 3 ? 14.0f : 0.0f), y1 + 5.0f, 36.0f, 11.0f }, k == 3 ? Justification::centredRight : Justification::centred, gk::mid (), sans (8.5f));
        }
        Random rr ((int64) (time * jmax (1.0f, dens) * 0.5f));
        const int n = jlimit (1, 40, roundToInt (dens * 0.6f));
        const float wpx = jmax (2.0f, (x1 - x0) * gms / 1500.0f);
        static const int steps[5] = { 0, 12, -12, 7, -7 };
        for (int k = 0; k < n; ++k)
        {
            const float back = sc * rr.nextFloat();
            const float pos = x1 - wpx - (x1 - x0 - wpx) * back;
            const int st = steps[rr.nextInt (5)];
            const float stv = std::abs ((float) st) <= gp + 0.01f ? (float) st : 0.0f;
            auto grain = Rectangle<float> (pos, Y (stv) - 3.0f, wpx, 6.0f);
            g.setColour (acc().withAlpha (0.35f + 0.6f * amt)); g.fillRect (grain);
        }
        label (g, frz > 0.5f ? "Frozen: replaying the held sound" : "The last 1.5 s of sound", { x0, y0 - 10.0f, 100.0f, 11.0f }, Justification::centredLeft, gk::mid (), ital (8.5f));
    };
    pendulum.drawGlyph = [this] (Graphics& g, Rectangle<float> r)
    {
        // Winkel's double pendulum (Amsterdam, 1814, the principle of the metronome): two arms and two
        // bobs from one pivot, read against a divided arc in degrees.
        const float t1 = proc.uiPend[0].load(), t2 = proc.uiPend[1].load(), l2 = proc.param ("pendlen");
        const Point<float> pivot (r.getCentreX(), 16.0f);
        const float scale = (r.getHeight() - 56.0f) / (1.0f + l2);
        const float arcR = scale * (1.0f + l2) + 4.0f;
        g.setColour (gk::faint ());
        Path arc; arc.addCentredArc (pivot.x, pivot.y, arcR, arcR, 0.0f, MathConstants<float>::pi - 1.05f, MathConstants<float>::pi + 1.05f, true);
        g.strokePath (arc, PathStrokeType (1.0f));
        for (int d = -60; d <= 60; d += 10)
        {
            const float a = (float) d * MathConstants<float>::pi / 180.0f, len = d % 30 == 0 ? 6.0f : 3.0f;
            const Point<float> u (std::sin (a), std::cos (a));
            g.drawLine (pivot.x + u.x * arcR, pivot.y + u.y * arcR, pivot.x + u.x * (arcR - len), pivot.y + u.y * (arcR - len), 1.0f);
            if (d % 30 == 0)
                label (g, String (std::abs (d)), { pivot.x + u.x * (arcR + 9.0f) - 10.0f, pivot.y + u.y * (arcR + 9.0f) - 6.0f, 20.0f, 12.0f },
                       Justification::centred, gk::mid (), sans (8.5f));
        }
        const Point<float> b1 (pivot.x + scale * std::sin (t1), pivot.y + scale * std::cos (t1));
        const Point<float> b2 (b1.x + scale * l2 * std::sin (t2), b1.y + scale * l2 * std::cos (t2));
        g.setColour (gk::text ()); g.drawLine ({ pivot, b1 }, 1.5f); g.drawLine ({ b1, b2 }, 1.5f);
        g.fillPath (circle (b1, 4.0f)); g.setColour (acc()); g.fillPath (circle (b2, 5.0f));
        g.setColour (gk::text ()); g.fillRect (pivot.x - 16.0f, pivot.y - 4.0f, 32.0f, 2.0f); g.fillPath (circle (pivot, 2.0f));
        const auto deg = [] (float a) { return String (roundToInt (std::remainder (a, MathConstants<float>::twoPi) * 180.0f / MathConstants<float>::pi)) + String (CharPointer_UTF8 ("\xc2\xb0")); };
        label (g, "Arms at " + deg (t1) + " and " + deg (t2), { 8.0f, 6.0f, 160.0f, 12.0f }, Justification::centredLeft, gk::mid (), ital (8.5f));
    };
    orrery.drawGlyph = [this] (Graphics& g, Rectangle<float> r)
    {
        // Sun, Mercury, Venus, Earth, Mars on their orbits (radii by the cube root of their periods squared, compressed)
        static const float rad[4] = { 52.0f * 0.387f / 1.524f, 52.0f * 0.723f / 1.524f, 52.0f * 1.0f / 1.524f, 52.0f };   // Kepler: a = T^(2/3), in AU
        static const char* targets[3][4] = { { "Mercury: bowl modes", "Venus: vowel", "Earth: resonance", "Mars: overtone" },
                                             { "Mercury: pressure", "Venus: moisture", "Earth: bow speed", "Mars: buzz" },
                                             { "Mercury: material", "Venus: grit", "Earth: bowl modes", "Mars: vowel" } };
        const auto* nm = targets[jlimit (0, 2, roundToInt (proc.param ("orrmoves")))];
        const Point<float> c (r.getX() + 62.0f, r.getCentreY());
        g.setColour (gk::text ()); g.fillPath (circle (c, 4.0f));
        for (int i = 0; i < 4; ++i)
        {
            g.setColour (gk::faint ()); g.strokePath (circle (c, rad[i]), PathStrokeType (0.8f));
            const float a = proc.uiOrbit[i].load() * MathConstants<float>::twoPi - MathConstants<float>::halfPi;
            g.setColour (acc()); g.fillPath (circle ({ c.x + rad[i] * std::cos (a), c.y + rad[i] * std::sin (a) }, i == 2 ? 3.2f : 2.6f));
            label (g, nm[i], { 128.0f, 30.0f + 18.0f * (float) i, r.getWidth() - 132.0f, 12.0f }, Justification::centredLeft, gk::mid (), sans (8.5f));
        }
    };
    drone.drawGlyph = [this] (Graphics& g, Rectangle<float> r)
    {
        // the drone's harmonic series on a log scale; the chosen overtone drawn tall
        static const char* k[12] = { "C", "C#", "D", "Eb", "E", "F", "F#", "G", "Ab", "A", "Bb", "B" };
        const float lvl = proc.param ("dronelvl"), ot = proc.param ("swell"), otl = proc.param ("overlvl");
        const int nn = roundToInt (proc.param ("dronenote")), oc = roundToInt (proc.param ("droneoct"));
        const bool fifth = proc.param ("dronefifth") > 0.5f;
        const float x0 = 14.0f, x1 = r.getRight() - 14.0f, base = 104.0f;
        auto X = [&] (float h) { return x0 + (x1 - x0) * std::log2 (h) / 4.0f; };
        g.setColour (gk::faint ()); g.drawHorizontalLine ((int) base, x0, x1);
        for (int h = 1; h <= 16; ++h)
        {
            const float tall = (std::abs ((float) h - ot) < 0.5f ? 0.5f + 0.5f * otl / 4.0f : 0.25f / std::sqrt ((float) h)) * 80.0f * (0.3f + 0.7f * lvl);
            g.setColour (std::abs ((float) h - ot) < 0.5f ? acc() : gk::ink ().withAlpha (0.5f));
            g.drawLine (X ((float) h), base, X ((float) h), base - tall, 1.4f);
            if (fifth) { g.setColour (gk::mid ().withAlpha (0.6f)); g.drawLine (X ((float) h * 1.5f), base, X ((float) h * 1.5f), base - tall * 0.5f, 1.0f); }
        }
        label (g, String (k[jlimit (0, 11, nn)]) + String (oc) + (fifth ? " and " + String (k[(nn + 7) % 12]) : String()), { x0, 6.0f, 120.0f, 16.0f }, Justification::centredLeft, gk::text (), sans (12.0f));
        // the series named as intervals above the bourdon: the ratios of harmonics 2 to 8 to their octave
        static const char* iv[8] = { "1/1", "2/1", "3/2", "2/1", "5/4", "3/2", "7/4", "2/1" };
        for (int h = 1; h <= 4; ++h)
            label (g, iv[h - 1], { X ((float) h) - 14.0f, base + 3.0f, 28.0f, 10.0f }, Justification::centred, h == 1 ? gk::text () : gk::mid (), sans (8.0f));
    };
    search.drawGlyph = [this] (Graphics& g, Rectangle<float> r)
    {
        // Simrock's Wuerfelspiel (Bonn, 1792): sixteen bars of a waltz, each chosen by two dice from the
        // table of 176 measures. The bars of this piece, the one playing lit; below, how often each sum falls.
        const bool on = search.isOn(), playing = on && proc.keysActiveUi();
        const float x0 = 12.0f, x1 = r.getRight() - 12.0f, w = x1 - x0, sw = w / 8.0f;
        const int now = proc.uiWurfelBar.load();
        for (int b = 0; b < 16; ++b)
        {
            const auto cell = Rectangle<float> (x0 + sw * (float) (b % 8), 16.0f + 26.0f * (float) (b / 8), sw, 22.0f).reduced (1.5f);
            if (b == now && playing) { g.setColour (acc().withAlpha (0.35f)); g.fillRect (cell); }
            g.setColour (gk::faint ()); g.drawRect (cell, 0.8f);
            const int meas = proc.uiWurfel[(size_t) b].load();
            label (g, meas > 0 ? String (meas) : String ("-"), cell, Justification::centred, b == now && playing ? gk::text () : gk::mid (), sans (9.0f));
        }
        label (g, playing ? "Bar " + String (now + 1) + " of 16: measure " + String (proc.uiMeasure.load()) + " of 176" : String ("Hold keys to play; the lowest key sets the key"),
               { x0, 2.0f, w, 12.0f }, Justification::centredLeft, gk::mid (), sans (8.5f));
        // the two dice: the chance of each sum 2 to 12 is (6 - |s - 7|) / 36; the last throw lit
        const float by = r.getBottom() - 16.0f;
        for (int sum = 2; sum <= 12; ++sum)
        {
            const float hgt = 26.0f * (float) (6 - std::abs (sum - 7)) / 6.0f, x = x0 + 6.0f + (w - 12.0f) * (float) (sum - 2) / 10.0f;
            g.setColour (sum == proc.uiDice.load() && playing ? acc() : gk::ink ().withAlpha (0.45f));
            g.fillRect (Rectangle<float> (x - 3.0f, by - hgt, 6.0f, hgt));
            label (g, String (sum), { x - 8.0f, by + 2.0f, 16.0f, 10.0f }, Justification::centred, gk::mid (), sans (7.5f));
        }
    };

    // drawings respond to dragging
    auto xy = [this] (const char* xId, const char* yId, float x0, float x1, Rectangle<float> area)
    {
        return [this, xId, yId, x0, x1, area] (Point<float> q, int phase)
        {
            if (phase == 0) { beginP (proc.apvts, xId); beginP (proc.apvts, yId); }
            const float u = jlimit (0.0f, 1.0f, (q.x - area.getX()) / area.getWidth()), v = jlimit (0.0f, 1.0f, 1.0f - (q.y - area.getY()) / area.getHeight());
            auto* py = proc.apvts.getParameter (yId);
            setP (proc.apvts, xId, jmap (u, x0, x1));
            if (py != nullptr) py->setValueNotifyingHost (v);
            if (phase == 2) { endP (proc.apvts, xId); endP (proc.apvts, yId); }
        };
    };
    const Rectangle<float> glyphBox (10.0f, 10.0f, 200.0f, 116.0f);
    rail.onGlyph    = xy ("moisture", "pressure", 0.0f, 1.0f, glyphBox);
    spindle.onGlyph = xy ("driftrate", "drift", 0.02f, 4.0f, glyphBox);
    casing.onGlyph  = xy ("thickness", "case", 0.0f, 1.0f, glyphBox);
    jacks.onGlyph   = xy ("pluckpos", "quill", 0.04f, 0.5f, glyphBox);
    comb.onGlyph    = xy ("tinehard", "comblvl", 0.0f, 1.0f, glyphBox);
    pipes.onGlyph   = xy ("pipereg", "pipeflue", 0.0f, 2.0f, glyphBox);
    noise.onGlyph   = xy ("actvar", "actlvl", 0.0f, 1.0f, glyphBox);
    room.onGlyph    = xy ("echotime", "echo", 40.0f, 1500.0f, { 10.0f, 6.0f, 200.0f, 70.0f });
    sand.onGlyph    = xy ("scatter", "sand", 0.0f, 1.0f, glyphBox);
    pendulum.onGlyph = xy ("pendrate", "pendamt", 0.1f, 4.0f, glyphBox);
    orrery.onGlyph  = xy ("orryear", "orramt", 2.0f, 240.0f, glyphBox);
    drone.onGlyph   = xy ("dronenote", "dronelvl", 0.0f, 11.0f, glyphBox);

    setWantsKeyboardFocus (false);
    std::vector<Component*> focusless { &content, &header, &glass, &body };
    for (auto* m : allModules()) focusless.push_back (m);
    for (Component* c : focusless)
    {
        c->setWantsKeyboardFocus (false);
        c->setMouseClickGrabsKeyboardFocus (false);
    }
    lastStrict = p.param ("strict") > 0.5f;

    setResizable (true, true);
    setResizeLimits (baseW * 3 / 4, baseH * 3 / 4, baseW * 2, baseH * 2);
    if (auto* c = getConstrainer()) c->setFixedAspectRatio ((double) baseW / baseH);
    setSize (baseW, baseH);
    helpLine.setFont (sans (10.5f));
    helpLine.setColour (Label::textColourId, col::raisedLo);
    helpLine.setJustificationType (Justification::centredLeft);
    helpLine.setInterceptsMouseClicks (false, false);
    content.addAndMakeVisible (helpLine);
    // Compact view: the header and the Armonica alone
    header.onCompact = [this] (bool c)
    {
        const int h = c ? 408 : baseH;
        setResizeLimits (baseW * 3 / 4, h * 3 / 4, baseW * 2, h * 2);
        if (auto* k = getConstrainer()) k->setFixedAspectRatio ((double) baseW / h);
        setSize (getWidth(), getWidth() * h / baseW);
    };
    header.onUndo = [this] { undo(); };
    header.onRedo = [this] { redo(); };
    header.canUndo = [this] { return histPos > 0; };
    header.canRedo = [this] { return histPos + 1 < (int) history.size(); };
    history.push_back (settingsNow());
    histPos = 0;
    addMouseListener (this, true);   // every click anywhere marks a possible change to record
    startTimerHz (30);
}

void HyaloEditor::mouseDown (const MouseEvent&) { touched = true; touchedAt = time; }

std::vector<float> HyaloEditor::settingsNow() const
{
    std::vector<float> v;
    for (auto* p : proc.getParameters()) v.push_back (p->getValue());
    return v;
}

void HyaloEditor::recordIfChanged()
{
    auto now = settingsNow();
    const auto& last = history[(size_t) histPos];
    bool differs = now.size() != last.size();
    for (size_t i = 0; ! differs && i < now.size(); ++i) differs = std::abs (now[i] - last[i]) > 1.0e-5f;
    if (differs)
    {
        history.resize ((size_t) histPos + 1);
        history.push_back (std::move (now));
        if (history.size() > 200) history.erase (history.begin());
        histPos = (int) history.size() - 1;
        touched = false;
    }
    else if (time - touchedAt > 10.0f) touched = false;   // a click that changed nothing
}

void HyaloEditor::restoreSettings (const std::vector<float>& v)
{
    auto params = proc.getParameters();
    for (size_t i = 0; i < v.size() && i < (size_t) params.size(); ++i)
        if (std::abs (params[(int) i]->getValue() - v[i]) > 1.0e-6f)
        {
            params[(int) i]->beginChangeGesture();
            params[(int) i]->setValueNotifyingHost (v[i]);
            params[(int) i]->endChangeGesture();
        }
    touched = false;
}

HyaloEditor::~HyaloEditor() { stopTimer(); }

void HyaloEditor::paint (Graphics& g) { g.fillAll (col::bg); }

void HyaloEditor::paintContent (Graphics& g)
{
    const auto r = content.getLocalBounds().toFloat();
    // the case: lighter where the light falls, near the top centre, darker toward the corners
    g.setGradientFill (ColourGradient (col::bg.brighter (0.12f), r.getCentreX(), r.getY() + r.getHeight() * 0.25f, col::bg.darker (0.25f), r.getX(), r.getBottom(), true));
    g.fillRect (r);
    for (auto* ch : content.getChildren())
        if (ch->isVisible() && ch != &header && ch != &helpLine) castShadow (g, ch->getBounds().toFloat());
}

void HyaloEditor::applySectionColours()
{
    Module* rowsOf[3][5] = { { &rail, &drone, &jacks, &comb, &pipes }, { &spindle, &casing, &noise, &room, &sand }, { &orrery, &pendulum, &barrels, &ark, &search } };
    for (int rw = 0; rw < 3; ++rw) for (int c = 0; c < 5; ++c) { auto* m = rowsOf[rw][c]; m->accent = schemeSection (c, rw == 2); for (auto& r : m->rows) r->setAccent (m->accent); }
    for (auto* c : allModules()) c->repaint();
    header.repaint(); glass.repaint(); body.repaint(); repaint();
}

void HyaloEditor::resized()
{
    content.setBounds (0, 0, baseW, baseH);
    content.setTransform (AffineTransform::scale ((float) getWidth() / (float) baseW));

    auto r = Rectangle<int> (0, 0, baseW, baseH);
    header.setBounds (r.removeFromTop (48));
    r = r.reduced (16, 0).withTrimmedBottom (24);
    r.removeFromTop (12);
    auto place = [] (Rectangle<int> area, std::initializer_list<Module*> row)
    {
        const int n = (int) row.size(), w = (area.getWidth() - 12 * (n - 1)) / n;
        for (Module* m : row) { m->setBounds (area.removeFromLeft (w)); area.removeFromLeft (12); }
    };
    // page 1, the instrument: the glasses and their body above, the sound sources below
    {
        auto p1 = r;
        const int h = (p1.getHeight() - 12) / 2, colW = (p1.getWidth() - 4 * 12) / 5;
        auto top = p1.removeFromTop (h);
        glass.setBounds (top.removeFromLeft (3 * colW + 2 * 12));
        top.removeFromLeft (12);
        body.setBounds (top);
        p1.removeFromTop (12);
        place (p1, { &rail, &drone, &jacks, &comb, &pipes });
    }
    // one figure height for every module, so the settings start on one line across a row:
    // the module's height less its title band (30), the gap under the figure (8), nine rows of 22 and the foot (12)
    for (Module* m : allModules()) { m->glyphFixed = jmax (40, m->getHeight() - 30 - 8 - 9 * 22 - 12); m->resized(); }
    // page 2: the effects on one row, the mechanisms that move in time on the other
    {
        auto p2 = r;
        const int h = (p2.getHeight() - 12) / 2;
        place (p2.removeFromTop (h), { &spindle, &casing, &noise, &room, &sand });
        p2.removeFromTop (12);
        place (p2, { &orrery, &pendulum, &barrels, &ark, &search });
    }
    helpLine.setBounds (16, baseH - 22, baseW - 32, 18);
    showPage (header.page);
}

std::vector<Module*> HyaloEditor::allModules()
{
    return { &rail, &drone, &jacks, &comb, &pipes, &spindle, &casing, &noise, &room, &sand, &orrery, &pendulum, &barrels, &ark, &search };
}

void HyaloEditor::showPage (int pg)
{
    glass.setVisible (pg == 0);
    body.setVisible (pg == 0);
    for (Module* m : { &rail, &drone, &jacks, &comb, &pipes }) m->setVisible (pg == 0);
    for (Module* m : { &spindle, &casing, &noise, &room, &sand, &orrery, &pendulum, &barrels, &ark, &search }) m->setVisible (pg == 1);
}

void HyaloEditor::timerCallback()
{
    time += 1.0f / 30.0f;
    {
        // the help line: the setting or module name under the pointer, what it does, and what is moving it
        String help;
        const auto& src = Desktop::getInstance().getMainMouseSource();
        for (auto* comp = src.getComponentUnderMouse(); comp != nullptr; comp = comp->getParentComponent())
        {
            if (auto* row = dynamic_cast<Row*> (comp))
            {
                help = helpFor (row->getParamId());
                if (help.isEmpty()) help = row->getLabel();
                if (row->inactiveText().isNotEmpty()) help += "  No effect now: " + row->inactiveText() + ".";
                if (row->movedByText().isNotEmpty()) help += "  " + row->movedByText();
                break;
            }
            if (auto* m = dynamic_cast<Module*> (comp))
            {
                const auto p = m->getLocalPoint (nullptr, src.getScreenPosition());
                if (m->overTitle (p)) help = m->help + "  Click the name to switch it " + String (m->isOn() ? "off." : "on.");
                break;
            }
        }
        if (help != helpLine.getText()) helpLine.setText (help, dontSendNotification);
    }
    if (touched && ! ModifierKeys::currentModifiers.isAnyMouseButtonDown() && time - touchedAt > 0.25f
        && std::fmod (time, 0.25f) < 1.0f / 30.0f)
        recordIfChanged();
    glass.time = time;
    if (glass.isVisible()) { glass.repaint(); body.repaint(); }
    for (Module* m : allModules())
        if (m->isVisible())
        {
            m->repaint();
            for (auto& r : m->rows) r->refreshActive();
        }
    for (auto& r : body.rows) r->refreshActive();
    const bool strict = proc.param ("strict") > 0.5f;
    if (strict != lastStrict) { lastStrict = strict; proc.setArkText (ark.field->getText()); }
    header.repaint();
}

