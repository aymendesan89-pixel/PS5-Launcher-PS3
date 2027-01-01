#ifndef SUNSET_SRM1_LOADER_H
#define SUNSET_SRM1_LOADER_H
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif
typedef struct {
    float position[3];
    float normal[3];
    float uv[2];
} Srm1Vertex;
typedef struct {
    uint32_t vertex_count;
    uint32_t index_count;
    const uint8_t *vertex_data;
    const uint8_t *index_data;
} Srm1View;
/* Validates an SRM1 v1 memory buffer. Returned data pointers refer into input bytes. */
int srm1_open_memory(const void *bytes, uint32_t byte_count, Srm1View *out_view);
int srm1_read_vertex(const Srm1View *view, uint32_t index, Srm1Vertex *out_vertex);
int srm1_read_index(const Srm1View *view, uint32_t index, uint32_t *out_index);
#ifdef __cplusplus
}
#endif
#endif
