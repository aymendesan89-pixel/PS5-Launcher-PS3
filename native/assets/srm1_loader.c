#include "srm1_loader.h"
#include <string.h>
#include <math.h>
#define SRM1_HEADER_BYTES 16u
#define SRM1_VERTEX_BYTES 32u
static uint32_t read_u32le(const uint8_t *p) {
    return (uint32_t)p[0] | ((uint32_t)p[1]<<8) |
           ((uint32_t)p[2]<<16) | ((uint32_t)p[3]<<24);
}
static float read_f32le(const uint8_t *p) {
    uint32_t bits = read_u32le(p);
    float value;
    memcpy(&value, &bits, sizeof(value));
    return value;
}
int srm1_open_memory(const void *bytes, uint32_t size, Srm1View *out) {
    const uint8_t *p = (const uint8_t *)bytes;
    uint32_t version, vc, ic, vertex_bytes, index_bytes, expected, i;
    Srm1View v;
    if (!p || !out || size < SRM1_HEADER_BYTES) return 0;
    if (memcmp(p, "SRM1", 4) != 0) return 0;
    version = read_u32le(p+4); vc = read_u32le(p+8); ic = read_u32le(p+12);
    if (version != 1 || vc == 0 || ic == 0 || ic % 3u != 0) return 0;
    if (vc > (UINT32_MAX-SRM1_HEADER_BYTES)/SRM1_VERTEX_BYTES) return 0;
    vertex_bytes = vc * SRM1_VERTEX_BYTES;
    if (ic > (UINT32_MAX-SRM1_HEADER_BYTES-vertex_bytes)/4u) return 0;
    index_bytes = ic * 4u;
    expected = SRM1_HEADER_BYTES + vertex_bytes + index_bytes;
    if (expected != size) return 0;
    v.vertex_count = vc; v.index_count = ic;
    v.vertex_data = p + SRM1_HEADER_BYTES;
    v.index_data = v.vertex_data + vertex_bytes;
    for (i=0; i<vc; ++i) {
        uint32_t j;
        for (j=0; j<8; ++j) {
            if (!isfinite(read_f32le(v.vertex_data + i*SRM1_VERTEX_BYTES + j*4u))) return 0;
        }
    }
    for (i=0; i<ic; ++i) {
        if (read_u32le(v.index_data+i*4u) >= vc) return 0;
    }
    *out = v;
    return 1;
}
int srm1_read_vertex(const Srm1View *v, uint32_t i, Srm1Vertex *out) {
    const uint8_t *p;
    uint32_t j;
    if (!v || !out || !v->vertex_data || i >= v->vertex_count) return 0;
    p = v->vertex_data + i*SRM1_VERTEX_BYTES;
    for (j=0; j<3; ++j) out->position[j] = read_f32le(p+j*4u);
    for (j=0; j<3; ++j) out->normal[j] = read_f32le(p+12u+j*4u);
    for (j=0; j<2; ++j) out->uv[j] = read_f32le(p+24u+j*4u);
    return 1;
}
int srm1_read_index(const Srm1View *v, uint32_t i, uint32_t *out) {
    if (!v || !out || !v->index_data || i >= v->index_count) return 0;
    *out = read_u32le(v->index_data+i*4u);
    return *out < v->vertex_count;
}
