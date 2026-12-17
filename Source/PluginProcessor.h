#pragma once
#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_audio_basics/juce_audio_basics.h>
#include <array>
#include <atomic>
#include <vector>
#include "Presets.h"
#include "Biquad.h"
#include "Dynamics.h"

class AudiokingsVocalsProcessor : public juce::AudioProcessor
{
public:
    AudiokingsVocalsProcessor();
    ~AudiokingsVocalsProcessor() override = default;

    void prepareToPlay(double sampleRate, int samplesPerBlock) override;
    void releaseResources() override {}
    bool isBusesLayoutSupported(const BusesLayout& layouts) const override;
    void processBlock(juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }

    const juce::String getName() const override { return "Audiokings Vocals"; }
    bool acceptsMidi() const override { return false; }
    bool producesMidi() const override { return false; }
    bool isMidiEffect() const override { return false; }
    double getTailLengthSeconds() const override { return 5.0; }

    // Presets live inside the plug-in (not exposed as host "programs"), so Cubase / Reaper / FL / Live
    // can never re-apply a preset over the user's settings when a project is loaded.
    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram(int) override {}
    const juce::String getProgramName(int) override { return "Audiokings Vocals"; }
    void changeProgramName(int, const juce::String&) override {}

    int getCurrentPreset() const;                 // factory preset index, -1 when a user preset is active
    void loadFactoryPreset(int index);

    void getStateInformation(juce::MemoryBlock& destData) override;
    void setStateInformation(const void* data, int sizeInBytes) override;

    juce::AudioProcessorValueTreeState apvts;

    // ---- preset / snapshot helpers (message thread) ----
    ak::Values getValues() const;
    void setValues(const ak::Values& v);

    static juce::File getAppDataDir();          // Windows: %APPDATA%\Audiokings\Vocals   macOS: ~/Library/Application Support/Audiokings/Vocals
    static juce::File getUserPresetDir();
    juce::StringArray getUserPresetNames() const;
    bool saveUserPreset(const juce::String& name);
    bool loadUserPreset(const juce::String& name);
    bool deleteUserPreset(const juce::String& name);
    juce::String getCurrentUserPreset() const;     // empty when a factory preset is active

    int getABSlot() const;
    void toggleAB();
    void copyToOtherAB();

    // ---- meter data (written by the audio thread, read by the editor) ----
    std::atomic<float> meterInL { 0.f }, meterInR { 0.f };
    std::atomic<float> meterOutL { 0.f }, meterOutR { 0.f };
float getDynGrDb(int i) const { return i >= 0 && i < kDynNodes ? dynGrDb[i] : 0.f; }
    std::atomic<bool>  learnReady { false };
    std::atomic<float> learnSugInput { 0.f }, learnSugComp { 0.f }, learnSugDeEss { 0.f };
    std::atomic<float> learnSugAirHi { 0.f }, learnSugDecay { 0.f }, learnSugFx { 0.f };
    void applyLearnResults();   // called from editor on message thread
    std::atomic<float> meterGR1176 { 0.f }, meterGR670 { 0.f }, meterGRTotal { 0.f }, meterGRDeEss { 0.f };   // dB, positive
    std::atomic<float> meterDeEssEnv { 0.f };      // linear level of the de-esser detection band
    std::atomic<float> correlationIn { 1.f };
    std::atomic<float> hostBpm { 120.f };
    std::atomic<float> correlation { 1.f };

    static constexpr int scopeSize = 2048;
    void copyScope(float* destL, float* destR) const;       // output (after the whole chain)
    void copyScopeIn(float* destL, float* destR) const;     // input (before the chain)
    double getCurrentSampleRate() const { return sr; }

private:
    struct Ptrs
    {
        std::atomic<float> *sens, *noise, *compress, *w1176, *w670, *ratio, *tc;
        std::atomic<float> *pbass, *pbassatt, *pbassf, *ptreb, *ptrebatt, *ptrebf;
        std::atomic<float> *eqg[5], *eqf[5], *eqq[5], *lpon, *lpf;
        std::atomic<float> *airlow, *airhigh, *fx;
        std::atomic<float> *revtype, *revtone, *decay, *revmix;
        std::atomic<float> *dlydiv, *delay, *delaytone, *delaymix;
        std::atomic<float> *output, *hpf, *attack, *release, *deess, *deessf, *deessr, *deessq, *deessmode, *deesslisten, *deessglo, *deessguhi;
        std::atomic<float> *deessatk, *deessrel, *mk1176, *auto1176, *mk670, *auto670, *ptube, *ptrebbw, *airlf, *airhf;
        std::atomic<float> *fxsat, *fxpc, *fxch, *fxdist, *fxfl, *fxcham, *fxnocham, *revpre, *revwidth, *dlywidth, *dlyhp;
        std::atomic<float> *airboost, *autolearn, *specres, *specresf;
        std::atomic<float> *rev1176, *link670, *ac670, *revsc, *revschp, *dlysc, *dlyscht;
        std::atomic<float> *meq5on, *meqlm, *meqlmf, *mequm, *mequmf, *meqhm, *meqhmf;
        // dynamic EQ node params (low, lowmid, himid, pres, air)
        std::atomic<float> *dynOn[5], *dynThr[5], *dynRat[5], *dynAtk[5], *dynRel[5];
    } P {};

    void updateFilters(const ak::EqParams& e, const ak::PultecParams& p);
    void updateAirLow(float lf, float amt);
    void updateAirHigh(float hf, float amt);

    // filters
    ak::Biquad hpf[2], eq[5][2], lp1[2], lp2[2];
    ak::Biquad pBassB[2], pBassA[2], pTrebB[2], pTrebA[2];
    ak::Biquad meqLm[2], meqUm[2], meqHm[2];        // MEQ-5
    ak::Biquad deessGlo[2], deessGuHi[2];            // de-esser guard filters
    ak::Biquad revScHp[2], dlyScHp[2];               // sidechain high-pass
    float lastRevScHp = -1.f;
    float scEnvRev = 0.f;
    // dynamic EQ: per-node envelope followers and momentary gain
    static constexpr int kDynNodes = 5;
    float dynEnv[kDynNodes][2] {};                   // per-channel envelope
    float dynGrDb[kDynNodes] {};                     // current gain reduction (read by editor)
    // spectral resonance: up to 8 auto-detected notch filters
    static constexpr int kResNodes = 8;
    ak::Biquad resNotch[kResNodes][2];
    bool resActive[kResNodes] {};
    float resFreq[kResNodes] {};
    float resGainDb[kResNodes] {};
    ak::Biquad deessBp[2];                                      // de-esser detector / split band
    // Air exciter: the harmonics are generated from a band that does NOT overlap the output band,
    // so the added signal can never cancel the original voice
    ak::Biquad aLoSrc[2], aLoLp[4][2], aLoOut[2], aLoOut2[2], aLoPeak[2];     // low
    ak::Biquad aHiSrc[2], aHiLp[4][2], aHiOut[2], aHiOut2[2];
    ak::Biquad aHiShelf[2], aHiShelf2[2], aHiShelf3[2];   // Maag-style 3-shelf Air High bank
    ak::Biquad maagHp[2];                                  // sub-sonic guard for the Maag bank
    float aLoEnv[2] { 0.f, 0.f }, aHiEnv[2] { 0.f, 0.f };
    ak::Biquad revHp[2], wetHs[2];                              // reverb input / wet tone

    // dynamics state
    float gateDb = 0.f, gateEnv = 0.f;
    float gr1176 = 0.f, gr1176F = 0.f, mk1176 = 0.f;
    ak::Biquad detHp[2], lfLp[2];                               // 670 side-chain high-pass / core saturation low band
    float dlyHp[2] { 0.f, 0.f };
    float gr670F = 0.f, gr670S = 0.f, mk670 = 0.f;
    float deessEnv = 0.f, pcGr = 0.f;
    float lastInGain = 1.f, lastOutGain = 1.f;

    // FX (chorus / flanger / distortion lowpass)
    std::vector<float> chBuf[2], flBuf[2];
    int chWp = 0, flWp = 0;
    float chPh = 0.f, flPh = 0.f, distLp[2] { 0.f, 0.f };

    // delay + reverb pre-delay
    std::vector<float> dlyBuf[2], preBuf[2];
    int dlyWp = 0, preWp = 0;
    float dlyLp[2] { 0.f, 0.f };

    juce::Reverb reverb, chamber;
    juce::AudioBuffer<float> reverbBuf, dlyOut, chamBuf;

    double sr = 44100.0;
    bool filtersValid = false;
    // ---- auto-chain analyser ----
    float alRmsAcc = 0.f, alPeakAcc = 0.f, alHfAcc = 0.f, alLfAcc = 0.f;
    float alDynAcc = 0.f, alCrAcc = 0.f;
    int alFrames = 0;
    bool wasLearning = false;             // edge-detects the LEARN button release (audio thread only)
    ak::Biquad alLpf[2], alHfDet[2];         // analysis filters
    std::array<float, 18> lastEq {};
    float lastDeF = -1.f, lastDeQ = -1.f, lastDeGlo = -1.f, lastDeGuHi = -1.f, lastAirLo = -1.f, lastAirHi = -1.f, lastAirLF = -1.f, lastAirHF = -1.f;
    std::array<float, 7> lastPultec {};
    std::array<float, 6> lastMeq5 {};
    float lastRevTone = -1.f;

    std::array<float, scopeSize> scopeL {}, scopeR {}, scopeInL {}, scopeInR {};
    std::atomic<int> scopePos { 0 };

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(AudiokingsVocalsProcessor)
};
