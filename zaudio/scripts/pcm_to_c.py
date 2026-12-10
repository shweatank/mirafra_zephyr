import argparse
import struct
import re
from pathlib import Path

parser = argparse.ArgumentParser()

parser.add_argument("input")
parser.add_argument("output")
parser.add_argument("symbol")

args = parser.parse_args()

if not re.fullmatch(r"[a-zA-Z_][a-zA-Z0-9_]*", args.symbol):
    raise ValueError("Invalid C symbol")

data = Path(args.input).read_bytes()

if not data or len(data) % 2 != 0:
    raise ValueError("Invalid PCM16 file size")

sample_count = len(data) // 2

samples = struct.unpack(f"<{sample_count}h", data)

output = Path(args.output)

output.parent.mkdir(parents=True, exist_ok=True)

with output.open("w") as file:

    file.write("#include <stdint.h>\n\n")

    file.write(
        f"const int16_t {args.symbol}[] =\n"
    )

    file.write("{\n")

    for i in range(0, sample_count, 12):

        values = ", ".join(
            str(sample) for sample in samples[i:i + 12]
        )

        file.write(f"    {values},\n")

    file.write("};\n\n")

    file.write(
        f"const uint32_t {args.symbol}_count = "
        f"sizeof({args.symbol}) / "
        f"sizeof({args.symbol}[0]);\n"
    )

print(f"Input bytes  : {len(data)}")
print(f"Samples      : {sample_count}")
print(f"Duration     : {sample_count / 48000:.2f} seconds")
print(f"Output file  : {output}")
print(f"C symbol     : {args.symbol}")