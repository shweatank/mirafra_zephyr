import math
import wave
import struct

SAMPLE_RATE = 48000
NOTE_DURATION = 0.25
AMPLITUDE = 0.6

notes = [
    261.63, 329.63, 392.00, 523.25,
    392.00, 329.63, 293.66, 349.23,
    440.00, 587.33, 440.00, 349.23,
    329.63, 293.66, 261.63, 0
]

samples = []

for frequency in notes:
    count = int(SAMPLE_RATE * NOTE_DURATION)

    for i in range(count):
        t = i / SAMPLE_RATE

        envelope = min(
            1.0,
            t / 0.01,
            (NOTE_DURATION - t) / 0.03
        )

        signal = (
            0.75 * math.sin(2 * math.pi * frequency * t)
            + 0.25 * math.sin(4 * math.pi * frequency * t)
        )

        sample = int(
            signal * envelope * AMPLITUDE * 32767
        )

        samples.append(sample)

with wave.open("assets/music.wav", "wb") as file:
    file.setnchannels(1)
    file.setsampwidth(2)
    file.setframerate(SAMPLE_RATE)

    file.writeframes(
        struct.pack(f"<{len(samples)}h", *samples)
    )

print("Music generated successfully")