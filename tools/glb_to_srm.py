#!/usr/bin/env python3
"""Convert a limited, static GLB triangle mesh to Sunset Racing SRM1."""
import argparse
import json
import os
import struct
import sys

GLB_MAGIC = 0x46546C67
SRM_HEADER = struct.Struct("<4sIII")


def read_glb(path):
    data = open(path, "rb").read()
    if len(data) < 20:
        raise ValueError("GLB is too short")
    magic, version, total = struct.unpack_from("<III", data, 0)
    if magic != GLB_MAGIC or version != 2 or total != len(data):
        raise ValueError("expected a valid GLB version 2 file")
    offset = 12
    document = None
    binary = None
    while offset < total:
        if offset + 8 > total:
            raise ValueError("truncated GLB chunk header")
        length, kind = struct.unpack_from("<II", data, offset)
        offset += 8
        end = offset + length
        if end > total:
            raise ValueError("truncated GLB chunk")
        chunk = data[offset:end]
        if kind == 0x4E4F534A:
            document = json.loads(chunk.rstrip(b" \t\r\n\0").decode("utf-8"))
        elif kind == 0x004E4942:
            binary = chunk
        offset = end
    if document is None or binary is None:
        raise ValueError("GLB must contain JSON and BIN chunks")
    return document, binary


def read_accessor(doc, binary, index, expected_type):
    accessor = doc["accessors"][index]
    if accessor.get("type") != expected_type:
        raise ValueError("accessor %d must be %s" % (index, expected_type))
    if "sparse" in accessor:
        raise ValueError("sparse accessors are not supported")
    view = doc["bufferViews"][accessor["bufferView"]]
    component = accessor["componentType"]
    formats = {5126: ("f", 4), 5121: ("B", 1), 5123: ("H", 2), 5125: ("I", 4)}
    if component not in formats:
        raise ValueError("unsupported accessor component type %s" % component)
    fmt, width = formats[component]
    components = {"SCALAR": 1, "VEC2": 2, "VEC3": 3}
    count_per = components[expected_type]
    element_size = width * count_per
    stride = view.get("byteStride", element_size)
    start = view.get("byteOffset", 0) + accessor.get("byteOffset", 0)
    count = accessor["count"]
    if stride < element_size:
        raise ValueError("invalid byteStride")
    result = []
    for i in range(count):
        pos = start + i * stride
        if pos + element_size > len(binary):
            raise ValueError("accessor reads beyond BIN chunk")
        values = struct.unpack_from("<" + fmt * count_per, binary, pos)
        result.append(values)
    return result, component


def convert_primitive(doc, binary, primitive, output_path):
    if primitive.get("mode", 4) != 4:
        raise ValueError("only TRIANGLES primitives are supported")
    attrs = primitive["attributes"]
    if "POSITION" not in attrs:
        raise ValueError("primitive has no POSITION attribute")
    positions, ptype = read_accessor(doc, binary, attrs["POSITION"], "VEC3")
    if ptype != 5126:
        raise ValueError("POSITION must use float32")
    count = len(positions)
    normals = [(0.0, 1.0, 0.0)] * count
    uvs = [(0.0, 0.0)] * count
    if "NORMAL" in attrs:
        normals, ntype = read_accessor(doc, binary, attrs["NORMAL"], "VEC3")
        if ntype != 5126 or len(normals) != count:
            raise ValueError("NORMAL must be matching float32 VEC3")
    if "TEXCOORD_0" in attrs:
        uvs, utype = read_accessor(doc, binary, attrs["TEXCOORD_0"], "VEC2")
        if utype != 5126 or len(uvs) != count:
            raise ValueError("TEXCOORD_0 must be matching float32 VEC2")
    if "indices" in primitive:
        indices, itype = read_accessor(doc, binary, primitive["indices"], "SCALAR")
        if itype not in (5121, 5123, 5125):
            raise ValueError("indices must be unsigned integers")
        indices = [int(v[0]) for v in indices]
    else:
        indices = list(range(count))
    if len(indices) % 3:
        raise ValueError("triangle index count must be divisible by three")
    if any(i < 0 or i >= count for i in indices):
        raise ValueError("index is outside vertex range")
    with open(output_path, "wb") as out:
        out.write(SRM_HEADER.pack(b"SRM1", 1, count, len(indices)))
        for p, n, uv in zip(positions, normals, uvs):
            out.write(struct.pack("<8f", *(p + n + uv)))
        for i in indices:
            out.write(struct.pack("<I", i))


def convert(input_path, output_dir):
    doc, binary = read_glb(input_path)
    os.makedirs(output_dir, exist_ok=True)
    written = []
    for mi, mesh in enumerate(doc.get("meshes", [])):
        for pi, primitive in enumerate(mesh.get("primitives", [])):
            name = "%s_mesh%03d_prim%03d.srm" % (
                os.path.splitext(os.path.basename(input_path))[0], mi, pi)
            target = os.path.join(output_dir, name)
            convert_primitive(doc, binary, primitive, target)
            written.append(target)
    if not written:
        raise ValueError("GLB contains no mesh primitives")
    return written


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("input_glb")
    parser.add_argument("output_directory")
    args = parser.parse_args()
    try:
        for path in convert(args.input_glb, args.output_directory):
            print(path)
    except (OSError, ValueError, KeyError, IndexError, json.JSONDecodeError) as exc:
        print("glb_to_srm: " + str(exc), file=sys.stderr)
        return 1
    return 0


if __name__ == "__main__":
    sys.exit(main())
