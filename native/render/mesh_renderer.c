#include "mesh_renderer.h"
#include <stddef.h>
int mesh_renderer_submit(const void *bytes, uint32_t byte_count,
                         RenderMeshVertex *vertices, uint32_t vertex_capacity,
                         uint32_t *indices, uint32_t index_capacity,
                         const MeshRenderBackend *backend, void *user) {
    Srm1View view;
    uint32_t i;
    if (!backend || !backend->draw_indexed || !vertices || !indices) return -1;
    if (!srm1_open_memory(bytes, byte_count, &view)) return -2;
    if (vertex_capacity < view.vertex_count || index_capacity < view.index_count) return -3;
    for (i = 0; i < view.vertex_count; ++i) {
        Srm1Vertex v;
        if (!srm1_read_vertex(&view, i, &v)) return -4;
        vertices[i].position[0]=v.position[0];
        vertices[i].position[1]=v.position[1];
        vertices[i].position[2]=v.position[2];
        vertices[i].normal[0]=v.normal[0];
        vertices[i].normal[1]=v.normal[1];
        vertices[i].normal[2]=v.normal[2];
        vertices[i].uv[0]=v.uv[0];
        vertices[i].uv[1]=v.uv[1];
    }
    for (i = 0; i < view.index_count; ++i) {
        if (!srm1_read_index(&view, i, &indices[i])) return -5;
    }
    return backend->draw_indexed(user, vertices, view.vertex_count,
                                 indices, view.index_count);
}
