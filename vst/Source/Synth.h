#pragma once
#include <juce_dsp/juce_dsp.h>
#include <array>
#include <cmath>

// A small subtractive synth: two detuned saws per voice through a low-pass with
// an envelope on the cutoff, plus synthesised drums, a tempo-free delay and a reverb.
struct SynthVoice
{
    bool  active = false;
    int   note = 0, track = 0, residue = -1;
    double phase1 = 0.0, phase2 = 0.0, inc1 = 0.0, inc2 = 0.0;
    float env = 0.0f, level = 0.0f, pan = 0.0f;
    // the comparison below is a plain identity check, not arithmetic
    float lp1 = 0.0f, lp2 = 0.0f, cutoff = 0.25f, reso = 0.2f;
    float attack = 0.004f, decay = 0.9995f, sustain = 0.5f, release = 0.9992f;
    bool  held = false;
    // drums
    int   drum = 0;             // 0 none, 36 kick, 38 snare, 39 clap, 42/46 hats
    float noiseState = 0.0f;
    double drumPhase = 0.0, drumInc = 0.0;
    float drumEnv = 0.0f, drumDecay = 0.999f;
    juce::Random rnd;

    void start (int midiNote, float velocity, int trackIndex, int residueIndex, double sampleRate)
    {
        active = true; held = true; note = midiNote; track = trackIndex; residue = residueIndex;
        env = 0.0f; level = velocity; lp1 = lp2 = 0.0f;
        const double hz = 440.0 * std::pow (2.0, (midiNote - 69) / 12.0);

        if (track == 4)
        {
            drum = midiNote; drumEnv = 1.0f; drumPhase = 0.0;
            switch (midiNote)
            {
                case 36: drumInc = 110.0 / sampleRate; drumDecay = (float) std::pow (0.5, 1.0 / (0.09 * sampleRate)); break;
                case 38: drumInc = 190.0 / sampleRate; drumDecay = (float) std::pow (0.5, 1.0 / (0.07 * sampleRate)); break;
                case 39: drumInc = 0.0;                drumDecay = (float) std::pow (0.5, 1.0 / (0.05 * sampleRate)); break;
                case 46: drumInc = 0.0;                drumDecay = (float) std::pow (0.5, 1.0 / (0.22 * sampleRate)); break;
                default: drumInc = 0.0;                drumDecay = (float) std::pow (0.5, 1.0 / (0.025 * sampleRate)); break;
            }
            return;
        }

        drum = 0;
        float detune = 0.004f;
        switch (track)
        {
            case 0: cutoff = 0.30f; reso = 0.30f; detune = 0.005f; pan = 0.0f;
                    decay = (float) std::pow (0.5, 1.0 / (0.55 * sampleRate)); sustain = 0.35f;
                    release = (float) std::pow (0.5, 1.0 / (0.18 * sampleRate)); break;
            case 1: cutoff = 0.16f; reso = 0.12f; detune = 0.010f; pan = -0.25f;
                    decay = (float) std::pow (0.5, 1.0 / (1.60 * sampleRate)); sustain = 0.70f;
                    release = (float) std::pow (0.5, 1.0 / (0.45 * sampleRate)); break;
            case 2: cutoff = 0.11f; reso = 0.18f; detune = 0.002f; pan = 0.0f;
                    decay = (float) std::pow (0.5, 1.0 / (0.90 * sampleRate)); sustain = 0.55f;
                    release = (float) std::pow (0.5, 1.0 / (0.25 * sampleRate)); break;
            default: cutoff = 0.22f; reso = 0.15f; pan = 0.3f;
                    decay = (float) std::pow (0.5, 1.0 / (0.8 * sampleRate)); sustain = 0.5f;
                    release = (float) std::pow (0.5, 1.0 / (0.3 * sampleRate)); break;
        }
        inc1 = hz / sampleRate;
        inc2 = hz * (1.0 + detune) / sampleRate;
        attack = 1.0f / (float) std::max (1.0, 0.006 * sampleRate);
        phase1 = 0.0; phase2 = 0.37;
    }

    void stop() { held = false; }

    // returns the mono sample; the caller pans it
    float next() noexcept
    {
        if (! active) return 0.0f;

        if (drum != 0)
        {
            float s = 0.0f;
            const float noise = rnd.nextFloat() * 2.0f - 1.0f;
            if (drum == 36)
            {
                drumPhase += drumInc * (0.4 + 2.2 * drumEnv);
                if (drumPhase >= 1.0) drumPhase -= 1.0;
                s = std::sin ((float) drumPhase * juce::MathConstants<float>::twoPi) * drumEnv;
            }
            else if (drum == 38)
            {
                drumPhase += drumInc;
                if (drumPhase >= 1.0) drumPhase -= 1.0;
                s = (std::sin ((float) drumPhase * juce::MathConstants<float>::twoPi) * 0.4f + noise * 0.8f) * drumEnv;
            }
            else
            {
                noiseState = noiseState * 0.5f + noise * 0.5f;
                s = (noise - noiseState) * drumEnv;   // a cheap high pass for hats and claps
            }
            drumEnv *= drumDecay;
            if (drumEnv < 0.0005f) active = false;
            return s * level;
        }

        if (held) env = std::min (1.0f, env + attack);
        else      env *= release;
        if (! held && env < 0.0008f) { active = false; return 0.0f; }
        if (held && env >= 1.0f) env = std::max (sustain, env * decay);

        phase1 += inc1; if (phase1 >= 1.0) phase1 -= 1.0;
        phase2 += inc2; if (phase2 >= 1.0) phase2 -= 1.0;
        const float saw1 = (float) (phase1 * 2.0 - 1.0);
        const float saw2 = (float) (phase2 * 2.0 - 1.0);
        float s = (saw1 + saw2) * 0.5f;

        const float f = juce::jlimit (0.02f, 0.92f, cutoff * (0.35f + 0.9f * env));
        const float fb = reso * 3.2f;
        lp1 += f * (s - lp1 + fb * (lp1 - lp2));
        lp2 += f * (lp1 - lp2);
        return lp2 * env * level;
    }
};

struct SynthEngine
{
    static constexpr int kVoices = 48;
    std::array<SynthVoice, kVoices> voices;
    double sampleRate = 44100.0;
    juce::Reverb reverb;
    juce::dsp::DelayLine<float> delayL { 192000 }, delayR { 192000 };
    float delaySamples = 11000.0f, feedback = 0.35f, delayMix = 0.25f;
    std::array<float, 5> trackGain { 0.80f, 0.55f, 0.50f, 0.50f, 0.55f };
    std::array<float, 5> trackSend { 0.60f, 0.70f, 0.10f, 0.40f, 0.12f };

    void prepare (double sr, int blockSize)
    {
        sampleRate = sr;
        juce::dsp::ProcessSpec spec { sr, (juce::uint32) blockSize, 1 };
        delayL.prepare (spec); delayR.prepare (spec);
        delayL.reset(); delayR.reset();
        juce::Reverb::Parameters rp;
        rp.roomSize = 0.78f; rp.damping = 0.35f; rp.wetLevel = 1.0f; rp.dryLevel = 0.0f; rp.width = 1.0f;
        reverb.setParameters (rp);
        reverb.setSampleRate (sr);
        reverb.reset();
        for (auto& v : voices) v.active = false;
    }

    void setDelayBeats (double beats, double bpm)
    {
        const double seconds = juce::jlimit (0.02, 3.5, beats * 60.0 / juce::jmax (20.0, bpm));
        delaySamples = juce::jlimit (16.0f, 190000.0f, (float) (seconds * sampleRate));
    }

    void noteOn (int note, float velocity, int track, int residue)
    {
        SynthVoice* pick = nullptr;
        for (auto& v : voices) if (! v.active) { pick = &v; break; }
        if (pick == nullptr)
        {
            float quietest = 1e9f;
            for (auto& v : voices) if (v.env * v.level < quietest) { quietest = v.env * v.level; pick = &v; }
        }
        if (pick != nullptr) pick->start (note, velocity, track, residue, sampleRate);
    }

    void noteOff (int note, int track)
    {
        for (auto& v : voices)
            if (v.active && v.held && v.note == note && v.track == track) v.stop();
    }

    void allNotesOff()
    {
        for (auto& v : voices) { v.held = false; if (v.drum == 0) v.env = std::min (v.env, 0.2f); }
    }

    void render (juce::AudioBuffer<float>& out, int startSample, int numSamples, float masterGain)
    {
        auto* L = out.getWritePointer (0, startSample);
        auto* R = out.getNumChannels() > 1 ? out.getWritePointer (1, startSample) : nullptr;

        for (int i = 0; i < numSamples; ++i)
        {
            float dryL = 0.0f, dryR = 0.0f, send = 0.0f;
            for (auto& v : voices)
            {
                if (! v.active) continue;
                const float s = v.next() * trackGain[(size_t) juce::jlimit (0, 4, v.track)];
                const float p = juce::jlimit (-1.0f, 1.0f, v.pan);
                dryL += s * (0.5f - 0.5f * p);
                dryR += s * (0.5f + 0.5f * p);
                send += s * trackSend[(size_t) juce::jlimit (0, 4, v.track)];
            }

            const float dl = delayL.popSample (0, delaySamples);
            const float dr = delayR.popSample (0, delaySamples);
            delayL.pushSample (0, send * 0.5f + dr * feedback);
            delayR.pushSample (0, send * 0.5f + dl * feedback);

            float wetL = dryL + dl * delayMix;
            float wetR = dryR + dr * delayMix;

            L[i] = wetL * masterGain;
            if (R != nullptr) R[i] = wetR * masterGain;
        }

        if (R != nullptr)
        {
            reverbScratch.setSize (2, numSamples, false, false, true);
            reverbScratch.copyFrom (0, 0, out, 0, startSample, numSamples);
            reverbScratch.copyFrom (1, 0, out, 1, startSample, numSamples);
            reverb.processStereo (reverbScratch.getWritePointer (0), reverbScratch.getWritePointer (1), numSamples);
            out.addFrom (0, startSample, reverbScratch, 0, 0, numSamples, 0.28f);
            out.addFrom (1, startSample, reverbScratch, 1, 0, numSamples, 0.28f);
        }
    }

    juce::AudioBuffer<float> reverbScratch;
};
