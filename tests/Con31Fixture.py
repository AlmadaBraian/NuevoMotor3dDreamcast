"""Generate a separate textured demonstration GLB in an empty staging directory."""
import json
from pathlib import Path
import struct
import sys

original = Path(__file__).resolve().parents[1] / "assets/demo/Vigia.glb"
source = original.read_bytes()
end = 20 + struct.unpack_from("<I", source, 12)[0]
doc = json.loads(source[20:end])
data = bytearray(source[end+8:])


def append_view(content):
    index = len(doc["bufferViews"])
    doc["bufferViews"].append(dict(buffer=0, byteOffset=len(data), byteLength=len(content)))
    data.extend(content)
    data.extend(bytes(-len(data) % 4))
    return index


for part in doc["meshes"][0]["primitives"]:
    position = doc["accessors"][part["attributes"]["POSITION"]]
    view = doc["bufferViews"][position["bufferView"]]
    assert position["componentType"] == 5126 and position["type"] == "VEC3"
    uv = bytearray()
    for i in range(position["count"]):
        x, y, z = struct.unpack_from("<fff", data, view["byteOffset"] + i * 12)
        uv.extend(struct.pack("<ff", 0.5 + x + z * 0.1, 1.0 - y / 1.8))
    part["attributes"]["TEXCOORD_0"] = len(doc["accessors"])
    doc["accessors"].append(dict(bufferView=append_view(uv), componentType=5126,
                                 count=position["count"], type="VEC2"))
doc["images"] = [dict(bufferView=append_view(Path(sys.argv[1]).read_bytes()), mimeType="image/png")]
doc["textures"] = [dict(source=0)]
doc["materials"][0]["pbrMetallicRoughness"]["baseColorTexture"] = dict(index=0)
doc["buffers"][0]["byteLength"] = len(data)
header = json.dumps(doc, separators=(",", ":")).encode()
header += b" " * (-len(header) % 4)
with Path(sys.argv[2]).open("xb") as f:
    f.write(struct.pack("<4sIII4s", b"glTF", 2, 28+len(header)+len(data), len(header), b"JSON"))
    f.write(header)
    f.write(struct.pack("<II", len(data), 0x004E4942))
    f.write(data)
