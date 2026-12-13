#include "synth.hpp"
#include "midi.hpp"
#include "controls.hpp"

/**
 * The main entry point of the synth engine.
 */
int main(void)
{
    // Initialize pod
    pod.Init();
    pod.SetAudioBlockSize(4);
    pod.SetAudioSampleRate(SaiHandle::Config::SampleRate::SAI_48KHZ);
    pod.StartAdc();

    // Initialize the synth
    InitSynth(pod.AudioSampleRate());

    // Start the audio callback
    pod.StartAudio(AudioCallback);

    if (debug) {
        pod.seed.StartLog(false);
    }

    MidiUartHandler::Config midi_config;
    pod.midi.Init(midi_config);
    pod.midi.StartReceive();

    // Main loop
       uint32_t lastPrint = 0;

    // Main loop
    while(true)
    {
        // Listen to MIDI
        pod.midi.Listen();

        while(pod.midi.HasEvents())
        {
            HandleMidi(pod.midi.PopEvent());
        }

        // Handle controls
        pod.ProcessAllControls();
        HandleControls();

        // Print pressure values every 500 ms
        if(debug && System::GetNow() - lastPrint > 500)
        {
            lastPrint = System::GetNow();
            pod.seed.PrintLine("p0: " FLT_FMT3 "  p1: " FLT_FMT3 "  p2: " FLT_FMT3 "  mode: %s",
                               FLT_VAR3(pressure[0]),
                               FLT_VAR3(pressure[1]),
                               FLT_VAR3(pressure[2]),
                               knobMode ? "KNOB (red)" : "SENSOR (green)");
        }
    }

}