"""Pack structures.json into a compact binary the plugin embeds.
Layout: "PFM1", uint32 count, then per protein:
  uint16 len + bytes, for id, name, org, cls, note
  uint16 n, n bytes sequence, n bytes pLDDT, 3n int16 CA (x10), 3n int16 CB (x10)
All little-endian."""
import json, os, struct, sys

HERE = os.path.dirname(os.path.abspath(__file__))
src = os.path.join(HERE, "..", "..", "structures.json")
out = os.path.join(HERE, "..", "Resources", "proteins.bin")
P = json.load(open(src))
buf = bytearray(b"PFM1" + struct.pack("<I", len(P)))
def s(t):
    b = t.encode("utf-8")[:60000]; buf.extend(struct.pack("<H", len(b))); buf.extend(b)
for p in P:
    for k in ("id", "name", "org", "cls", "note"): s(p.get(k, ""))
    n = len(p["seq"]); buf.extend(struct.pack("<H", n))
    buf.extend(p["seq"].encode("ascii"))
    buf.extend(bytes(max(0, min(100, int(round(v)))) for v in p["plddt"]))
    for key in ("ca", "cb"):
        v = p[key]
        assert len(v) == 3 * n, (p["id"], key, len(v), n)
        buf.extend(struct.pack("<%dh" % len(v), *(max(-32768, min(32767, int(round(x)))) for x in v)))
open(out, "wb").write(bytes(buf))
print("wrote", out, len(buf), "bytes,", len(P), "proteins")
