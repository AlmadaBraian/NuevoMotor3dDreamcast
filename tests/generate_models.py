"""Genera ejemplos originales glTF 2.0 con la biblioteca estándar de Python."""
import base64
import json
import math
from pathlib import Path
import struct
import zlib

folder = Path(__file__).with_name("models")
folder.mkdir(exist_ok=True)


def chunk(tag, data):
    return struct.pack(">I", len(data)) + tag + data + struct.pack(">I", zlib.crc32(tag + data))


def png():
    def pixel(x, y):
        if x % 16 in (0, 15) or y % 16 in (0, 15):
            return bytes((19, 64, 92, 255))
        return bytes((46, 174, 185, 255) if (x//16+y//16)%2 else (76, 214, 214, 255))
    rows = b"".join(b"\0"+b"".join(pixel(x, y) for x in range(64)) for y in range(64))
    return (b"\x89PNG\r\n\x1a\n" + chunk(b"IHDR", struct.pack(">2I5B",64,64,8,6,0,0,0))
            + chunk(b"IDAT", zlib.compress(rows)) + chunk(b"IEND", b""))


def save(name, doc):
    (folder / (name+".gltf")).write_text(json.dumps(doc, indent=2), encoding="utf-8")


def uri(data, mime="application/octet-stream"):
    return "data:"+mime+";base64,"+base64.b64encode(data).decode()


blob = bytearray()
views, accessors = [], []


def view(data):
    blob.extend(bytes(-len(blob)%4))
    views.append(dict(buffer=0, byteOffset=len(blob), byteLength=len(data)))
    blob.extend(data)
    return len(views)-1


def accessor(rows, kind):
    fmt = "H" if kind=="SCALAR" else "f"
    values = [v for row in rows for v in row]
    index = view(struct.pack("<"+fmt*len(values), *values))
    a = dict(bufferView=index, count=len(rows), type=kind, componentType=5123 if fmt=="H" else 5126)
    if kind=="VEC3":
        a.update(min=list(map(min,zip(*rows))),max=list(map(max,zip(*rows))))
    accessors.append(a)
    return len(accessors)-1


def cube():
    pos, normals, uv, idx = [], [], [], []
    for axis in range(3):
        for side in [-1,1]:
            start = len(pos)
            for a,b in [(0,0),(1,0),(1,1),(0,1)]:
                p, n = [0]*3, [0]*3
                p[axis], n[axis] = side*.5, side
                p[(axis+1)%3],p[(axis+2)%3] = (a-.5)*side,b-.5
                pos.append(p)
                normals.append(n)
                uv.append((a,1-b))
            idx.extend([(start+i,) for i in (0,1,2,0,2,3)])
    return dict(attributes=dict(POSITION=accessor(pos,"VEC3"),NORMAL=accessor(normals,"VEC3"),
                                TEXCOORD_0=accessor(uv,"VEC2")),indices=accessor(idx,"SCALAR"))


box = cube()
simple = dict(asset=dict(version="2.0"), scene=0, scenes=[dict(nodes=[0])], nodes=[dict(mesh=0)],
              meshes=[dict(primitives=[box])], accessors=accessors, bufferViews=views,
              buffers=[dict(byteLength=len(blob),uri=uri(blob))])
save("Cubo", simple)
for name, change in [
        ("Extras",dict(nodes=[dict(mesh=0,extras=dict(catalog_uuid="11111111-1111-4111-8111-111111111111"))])),
        ("Mascara",dict(meshes=[dict(primitives=[dict(box,material=0)])],
                        materials=[dict(alphaMode="MASK",alphaCutoff=.5,doubleSided=True,
                                        pbrMetallicRoughness=dict(baseColorFactor=[1,1,1,.25]))])),
        ("Esqueleto",dict(skins=[dict(joints=[0])])),
        ("Morph",dict(meshes=[dict(primitives=[dict(box,targets=[dict(POSITION=0)])])])),
        ("Extension",dict(extensionsRequired=["EXT_ejemplo"],extensionsUsed=["EXT_ejemplo"])),
        ("Referencia",dict(nodes=[dict(mesh=9)])),
        ("SinBuffer",dict(buffers=[dict(uri="ausente.bin",byteLength=len(blob))]))]:
    save(name, dict(simple, **change))
(folder/"Invalido.gltf").write_text("{",encoding="ascii")

# Animación mínima válida de traslación. No se reproduce en esta etapa.
keys = struct.pack("<8f", 0,1, 0,0,0, 0,2,0)
save("Animacion",dict(simple,
    buffers=[dict(byteLength=len(blob)+len(keys),uri=uri(blob+keys))],
    bufferViews=views+[dict(buffer=0,byteOffset=len(blob),byteLength=8),
                       dict(buffer=0,byteOffset=len(blob)+8,byteLength=24)],
    accessors=accessors+[dict(bufferView=4,componentType=5126,type="SCALAR",count=2,min=[0],max=[1]),
                         dict(bufferView=5,componentType=5126,type="VEC3",count=2)],
    animations=[dict(channels=[dict(sampler=0,target=dict(node=0,path="translation"))],
                     samplers=[dict(input=4,output=5)])]))

# Faro modular. Los cuatro soportes comparten la misma malla.
def material(color, **options):
    return dict(pbrMetallicRoughness=dict(baseColorFactor=color,metallicFactor=0),**options)


materials = [material([1,1,1,1]),material([.065,.105,.22,1]),material([1,.38,.06,1]),
             material([.1,.8,1,.31],alphaMode="BLEND"),material([1,.86,.36,1])]
materials[0]["pbrMetallicRoughness"]["baseColorTexture"] = dict(index=0)
meshes = [dict(primitives=[dict(box, material=i)]) for i in range(5)]
roof = []
for a,b in [((-1,-1),(-1,1)),((-1,1),(1,1)),((1,1),(1,-1)),((1,-1),(-1,-1))]:
    roof.extend([(a[0],0,a[1]),(b[0],0,b[1]),(0,1,0)])
meshes.append(dict(primitives=[dict(attributes=dict(POSITION=accessor(roof[:6],"VEC3")),material=2),
                               dict(attributes=dict(POSITION=accessor(roof[6:],"VEC3")),material=2)]))
nodes = [dict(name="Faro",children=[1,2,3,4]),dict(mesh=1,translation=[0,.12,0],scale=[2,.24,2]),
         dict(mesh=0,translation=[0,1,0],scale=[1.32,1.6,1.32]),
         dict(mesh=2,translation=[0,1.84,0],scale=[1.8,.16,1.8]),
         dict(translation=[0,1.92,0],rotation=[0,math.sin(.15),0,math.cos(.15)],children=list(range(5,13))),
         dict(mesh=3,translation=[0,.49,0],scale=[1.28,.96,1.28]),
         dict(mesh=4,translation=[0,.49,0],scale=[.52,.68,.52]),
         dict(mesh=1,translation=[0,1,0],scale=[1.6,.12,1.6]),
         dict(mesh=5,translation=[0,1.06,0],scale=[.9,.72,.9])]
for x in [-.63,.63]:
    for z in [-.63,.63]:
        nodes.append(dict(mesh=1,translation=[x,.48,z],scale=[.11,1,.11]))
doc = dict(simple, nodes=nodes,meshes=meshes,materials=materials,textures=[dict(source=0)],
           images=[dict(uri="Mosaico.png")],buffers=[dict(byteLength=len(blob),uri="Faro.bin")])
(folder/"Faro.bin").write_bytes(blob)
(folder/"Mosaico.png").write_bytes(png())
save("Faro",doc)
save("SinTextura",dict(doc,images=[dict(uri="ausente.png")]))
save("FaroDatos",dict(doc,images=[dict(uri=uri(png(),"image/png"))],
                      buffers=[dict(byteLength=len(blob),uri=uri(blob))]))
doc["images"] = [dict(bufferView=view(png()),mimeType="image/png")]
doc["buffers"] = [dict(byteLength=len(blob))]
js = json.dumps(doc,separators=(",",":")).encode()
js += b" "*(-len(js)%4)
blob.extend(bytes(-len(blob)%4))
(folder/"Faro.glb").write_bytes(struct.pack("<4sIII4s",b"glTF",2,28+len(js)+len(blob),len(js),b"JSON")
                               +js+struct.pack("<I4s",len(blob),b"BIN\0")+blob)

