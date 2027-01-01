#ifndef SUNSET_MESH_RENDERER_H
#define SUNSET_MESH_RENDERER_H
#include "../assets/srm1_loader.h"
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif
typedef struct {
    float position[3];
    float normal[3];
    float uv[2];
} RenderMeshVertex;
typedef struct {
    int (*begin_frame)(void *user, uint32_t clear_rgb);
    int (*draw_indexed)(void *user, const RenderMeshVertex *vertices,
                        uint32_t vertex_count, const uint32_t *indices,
                        uint32_t index_count);
    int (*end_frame)(void *user);
} MeshRenderBackend;
/* Validates the SRM1 data, converts it to the renderer's stable vertex ABI,
   then submits one indexed triangle mesh. Caller owns source and scratch memory. */
int mesh_renderer_submit(const void *srm1_bytes, uint32_t byte_count,
                         RenderMeshVertex *vertex_scratch, uint32_t vertex_capacity,
                         uint32_t *index_scratch, uint32_t index_capacity,
                         const MeshRenderBackend *backend, void *user);
#ifdef __cplusplus
}
#endif
#endif
