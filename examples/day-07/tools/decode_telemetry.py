#!/usr/bin/env python3
"""Decode the exact eight-byte little-endian Day7 BLE/MQTT payload."""
import argparse,struct,json
p=argparse.ArgumentParser(description=__doc__);p.add_argument('hex_bytes')
a=p.parse_args();data=bytes.fromhex(a.hex_bytes)
if len(data)!=8:p.error('payload must contain exactly eight bytes')
seq,temp=struct.unpack('<Ii',data)
print(json.dumps({'seq':seq,'temp_mC':temp,'temperature_C':temp/1000}))
