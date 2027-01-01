import json
import os
import struct
import tempfile
import unittest
from tools.glb_to_srm import convert

class ConverterTests(unittest.TestCase):
    def make_glb(self, path):
        # Three positions, three normals, three UVs, and 3 uint16 indices.
        blob = bytearray()
        def add(data):
            while len(blob) % 4:
                blob.append(0)
            offset = len(blob)
            blob.extend(data)
            return offset, len(data)
        pos = add(struct.pack("<9f", 0,0,0, 1,0,0, 0,0,1))
        nor = add(struct.pack("<9f", 0,1,0, 0,1,0, 0,1,0))
        uv = add(struct.pack("<6f", 0,0, 1,0, 0,1))
        ind = add(struct.pack("<3H", 0,1,2))
        views = [{"buffer":0,"byteOffset":o,"byteLength":n} for o,n in (pos,nor,uv,ind)]
        doc = {
            "asset":{"version":"2.0"},
            "buffers":[{"byteLength":len(blob)}],
            "bufferViews":views,
            "accessors":[
                {"bufferView":0,"componentType":5126,"count":3,"type":"VEC3"},
                {"bufferView":1,"componentType":5126,"count":3,"type":"VEC3"},
                {"bufferView":2,"componentType":5126,"count":3,"type":"VEC2"},
                {"bufferView":3,"componentType":5123,"count":3,"type":"SCALAR"}],
            "meshes":[{"primitives":[{"attributes":{"POSITION":0,"NORMAL":1,"TEXCOORD_0":2},"indices":3}]}]
        }
        js = json.dumps(doc,separators=(",",":")).encode()
        js += b" " * ((4-len(js)%4)%4)
        binary = bytes(blob) + b"\0" * ((4-len(blob)%4)%4)
        total = 12 + 8 + len(js) + 8 + len(binary)
        with open(path,"wb") as f:
            f.write(struct.pack("<III",0x46546C67,2,total))
            f.write(struct.pack("<II",len(js),0x4E4F534A)); f.write(js)
            f.write(struct.pack("<II",len(binary),0x004E4942)); f.write(binary)

    def test_triangle_conversion(self):
        with tempfile.TemporaryDirectory() as td:
            src = os.path.join(td,"tri.glb")
            out = os.path.join(td,"out")
            self.make_glb(src)
            paths = convert(src,out)
            self.assertEqual(len(paths),1)
            raw = open(paths[0],"rb").read()
            self.assertEqual(raw[:4],b"SRM1")
            magic,version,vc,ic = struct.unpack_from("<4sIII",raw)
            self.assertEqual((version,vc,ic),(1,3,3))
            self.assertEqual(len(raw),16+3*32+3*4)
            self.assertEqual(struct.unpack_from("<3I",raw,16+3*32),(0,1,2))

if __name__ == "__main__":
    unittest.main()
