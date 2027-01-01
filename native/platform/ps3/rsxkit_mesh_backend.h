#ifndef SUNSET_PS3_RSXKIT_BACKEND_H
#define SUNSET_PS3_RSXKIT_BACKEND_H
#include <stdint.h>
#include "../../render/mesh_renderer.h"
#include "../../render/material.h"
typedef struct {
    void *mapped_memory;
    uint32_t rsx_offset, memory_bytes, max_triangles_per_frame;
    uint32_t width, height, vertex_cursor, vertex_capacity;
    float *position_scratch;
    RenderMeshVertex *mesh_vertices;
    uint32_t *mesh_indices;
    GameMaterial material;
    GameDirectionalLight light;
    float view_projection[16];
    int initialized;
} Ps3RsxkitBackend;
int ps3_rsxkit_backend_init(Ps3RsxkitBackend *backend, uint32_t width, uint32_t height, uint32_t max_triangles_per_frame);
void ps3_rsxkit_backend_set_view_projection(Ps3RsxkitBackend *backend, const float matrix[16]);
int ps3_rsxkit_backend_set_material(Ps3RsxkitBackend *backend,
                                    const GameMaterial *material,
                                    const GameDirectionalLight *light);
int ps3_rsxkit_backend_begin(Ps3RsxkitBackend *backend, uint32_t clear_rgb);
int ps3_rsxkit_backend_draw_indexed(Ps3RsxkitBackend *backend, const float *positions_xyz, const uint32_t *indices, uint32_t vertex_count, uint32_t index_count, uint32_t rgba);
void ps3_rsxkit_backend_end(Ps3RsxkitBackend *backend);
void ps3_rsxkit_backend_shutdown(Ps3RsxkitBackend *backend);
MeshRenderBackend ps3_rsxkit_mesh_render_callbacks(void);
int ps3_rsxkit_backend_submit_srm1(Ps3RsxkitBackend *backend,
                                    const void *srm1_bytes,
                                    uint32_t byte_count,
                                    uint32_t clear_rgb);
#endif
