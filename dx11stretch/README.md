# Stretch tuning adjuster for the Yamaha DX11/TX81Z

This firmware lets you play with alternate tunings on the Yamaha DX11 and TX81Z. It rewrites the "full keyboard" micro tuning table via SysEx when you turn the knob.

There is a demo of an earlier version of this firmware here: https://www.youtube.com/watch?v=ZiyI2c-m0T8

On startup, the firmware sends an equal temperament tuning to the instrument. When you rotate the encoder clockwise, the firmware computes a new tuning table that stretches the octave more and more. The notes remain equally spaced like in equal temperament. When you rotate counter-clockwise, the octave becomes smaller. Each click grows or shrinks the octave by 4.7 cents (3/768 of a perfect octave).

In order for this to work you need to disable "memory protect" and set the MIDI receive channel to 1. There are two ways to hear micro tuning on these instruments. 

1. Create a performance, select a micro tuning table and enable micro tuning for one or more voices. 
2. Alternatively, select a sound in single mode, go into utility mode, edit micro tuning, and edit the full keyboard table. The synth lets you preview the micro tuning table while editing.

Incoming MIDI data is echoed to the MIDI out port, except while computing and sending a new tuning table.
