/* SPDX-License-Identifier: MIT
 * Initial native PS3 RSX mesh submission using the public rsxkit v0.1 API.
 * Positions use a caller-supplied column-major view-projection matrix.
 */
#include "rsxkit_mesh_backend.h"
#include <math.h>
#include <malloc.h>
#include <string.h>
#include <rsxkit/rsxkit.h>
#define ALIGNMENT (1u << 20)
#define VERTEX_BYTES ((uint32_t)sizeof(rsxkit_vertex))

static void transform_point(const float m[16], const float p[3], float o[4])
{
    o[0]=m[0]*p[0]+m[4]*p[1]+m[8]*p[2]+m[12];
    o[1]=m[1]*p[0]+m[5]*p[1]+m[9]*p[2]+m[13];
    o[2]=m[2]*p[0]+m[6]*p[1]+m[10]*p[2]+m[14];
    o[3]=m[3]*p[0]+m[7]*p[1]+m[11]*p[2]+m[15];
}
int ps3_rsxkit_backend_init(Ps3RsxkitBackend *b,uint32_t w,uint32_t h,uint32_t triangles)
{
    uint64_t bytes;
    if(!b||!w||!h||!triangles)return -1;
    memset(b,0,sizeof(*b));
    if(rsxkit_init(NULL)!=RSXKIT_OK)return -2;
    bytes=(uint64_t)triangles*3u*VERTEX_BYTES;
    bytes=(bytes+ALIGNMENT-1u)&~((uint64_t)ALIGNMENT-1u);
    if(bytes>0xFFFFFFFFu){rsxkit_shutdown();return -3;}
    b->mapped_memory=memalign(ALIGNMENT,(size_t)bytes);
    if(!b->mapped_memory){rsxkit_shutdown();return -4;}
    b->memory_bytes=(uint32_t)bytes;
    b->vertex_capacity=triangles*3u;
    b->position_scratch=(float *)malloc((size_t)b->vertex_capacity*3u*sizeof(float));
    if(!b->position_scratch){free(b->mapped_memory);rsxkit_shutdown();memset(b,0,sizeof(*b));return -5;}
    b->mesh_vertices=(RenderMeshVertex *)malloc((size_t)b->vertex_capacity*sizeof(RenderMeshVertex));
    b->mesh_indices=(uint32_t *)malloc((size_t)b->vertex_capacity*sizeof(uint32_t));
    if(!b->mesh_vertices||!b->mesh_indices){free(b->mesh_vertices);free(b->mesh_indices);free(b->position_scratch);free(b->mapped_memory);rsxkit_shutdown();memset(b,0,sizeof(*b));return -7;}
    if(rsxkit_map_main(b->mapped_memory,b->memory_bytes,&b->rsx_offset)!=RSXKIT_OK){
        free(b->mesh_vertices);free(b->mesh_indices);free(b->position_scratch);free(b->mapped_memory);rsxkit_shutdown();memset(b,0,sizeof(*b));return -6;
    }
    b->width=w;b->height=h;b->max_triangles_per_frame=triangles;
    b->view_projection[0]=b->view_projection[5]=b->view_projection[10]=b->view_projection[15]=1.0f;
    b->material.base_color[0]=b->material.base_color[1]=b->material.base_color[2]=b->material.base_color[3]=1.0f;
    b->material.emissive[0]=b->material.emissive[1]=b->material.emissive[2]=0.0f;
    b->material.metallic=0.0f;b->material.roughness=0.7f;b->material.opacity=1.0f;
    b->light.ambient[0]=b->light.ambient[1]=b->light.ambient[2]=0.22f;
    b->light.direction[0]=0.3f;b->light.direction[1]=-1.0f;b->light.direction[2]=-0.25f;
    b->light.color[0]=b->light.color[1]=b->light.color[2]=1.0f;b->light.intensity=0.9f;
    b->initialized=1;return 0;
}
void ps3_rsxkit_backend_set_view_projection(Ps3RsxkitBackend *b,const float m[16])
{if(b&&b->initialized&&m)memcpy(b->view_projection,m,sizeof(b->view_projection));}
int ps3_rsxkit_backend_set_material(Ps3RsxkitBackend *b,const GameMaterial *m,const GameDirectionalLight *l)
{if(!b||!b->initialized||!game_material_valid(m)||!l)return -1;b->material=*m;b->light=*l;return 0;}
int ps3_rsxkit_backend_begin(Ps3RsxkitBackend *b,uint32_t clear_rgb)
{
    if(!b||!b->initialized)return -1;
    rsxkit_frame_begin(clear_rgb);
    b->vertex_cursor = 0;
    rsxkit_bind_frame((float)b->width,(float)b->height);
    rsxkit_clear(RSXKIT_CLEAR_COLOR|RSXKIT_CLEAR_DEPTH,clear_rgb,1.0f,NULL);
    return 0;
}
int ps3_rsxkit_backend_draw_indexed(Ps3RsxkitBackend *b,const float *positions,
 const uint32_t *indices,uint32_t vertex_count,uint32_t index_count,uint32_t rgba)
{
    rsxkit_vertex *dst;rsxkit_draw draw;uint32_t i,capacity;
    if(!b||!b->initialized||!positions||!indices)return -1;
    if(!index_count||index_count%3u)return -2;
    if((uint64_t)index_count/3u>b->max_triangles_per_frame)return -3;
    capacity=b->memory_bytes/VERTEX_BYTES;if(index_count>capacity-b->vertex_cursor)return -3;
    dst=(rsxkit_vertex *)b->mapped_memory+b->vertex_cursor;
    for(i=0;i<index_count;i++){
        uint32_t index=indices[i];float clip[4],iw,nx,ny,nz;
        if(index>=vertex_count)return -4;
        transform_point(b->view_projection,&positions[index*3u],clip);
        if(!isfinite(clip[0])||!isfinite(clip[1])||!isfinite(clip[2])||
           !isfinite(clip[3])||clip[3]<=0.000001f)return -5;
        iw=1.0f/clip[3];nx=clip[0]*iw;ny=clip[1]*iw;nz=clip[2]*iw;
        dst[i].pos[0]=(nx*0.5f+0.5f)*(float)b->width*clip[3];
        dst[i].pos[1]=(0.5f-ny*0.5f)*(float)b->height*clip[3];
        dst[i].pos[2]=(nz*0.5f+0.5f)*clip[3];dst[i].pos[3]=clip[3];
        dst[i].st[0]=dst[i].st[1]=0.0f;
        dst[i].rgba[0]=(uint8_t)(rgba>>24);dst[i].rgba[1]=(uint8_t)(rgba>>16);
        dst[i].rgba[2]=(uint8_t)(rgba>>8);dst[i].rgba[3]=(uint8_t)rgba;dst[i].pad=0;
    }
    __sync_synchronize();
    rsxkit_vertices(b->rsx_offset+b->vertex_cursor*VERTEX_BYTES,RSXKIT_MEM_MAIN);
    b->vertex_cursor+=index_count;
    memset(&draw,0,sizeof(draw));draw.blend=RSXKIT_BLEND_OFF;
    draw.cull=RSXKIT_CULL_BACK;draw.depth=RSXKIT_DEPTH_TEST|RSXKIT_DEPTH_WRITE;
    draw.scissor[0]=draw.scissor[1]=0.0f;
    draw.scissor[2]=(float)b->width;draw.scissor[3]=(float)b->height;
    for(i=0;i<4;i++)draw.k[RSXKIT_K_ONE][1][i]=1.0f;
    rsxkit_draw_triangles(&draw,0,index_count);return 0;
}
void ps3_rsxkit_backend_end(Ps3RsxkitBackend *b)
{if(b&&b->initialized)rsxkit_frame_end();}
void ps3_rsxkit_backend_shutdown(Ps3RsxkitBackend *b)
{
    if(!b||!b->initialized)return;
    rsxkit_finish();rsxkit_unmap_main(b->mapped_memory);free(b->mapped_memory);free(b->position_scratch);free(b->mesh_vertices);free(b->mesh_indices);rsxkit_shutdown();memset(b,0,sizeof(*b));
}

static int mesh_begin_callback(void *user,uint32_t clear_rgb)
{return ps3_rsxkit_backend_begin((Ps3RsxkitBackend *)user,clear_rgb);}
static int mesh_draw_callback(void *user,const RenderMeshVertex *vertices,
 uint32_t vertex_count,const uint32_t *indices,uint32_t index_count)
{
    Ps3RsxkitBackend *b=(Ps3RsxkitBackend *)user;
    uint32_t i;float normal[3]={0,0,0},rgb[3];uint32_t rgba;
    if(!b||!b->initialized||!vertices||vertex_count>b->vertex_capacity)return -1;
    for(i=0;i<vertex_count;i++){
        normal[0]+=vertices[i].normal[0];normal[1]+=vertices[i].normal[1];normal[2]+=vertices[i].normal[2];
        b->position_scratch[i*3u]=vertices[i].position[0];
        b->position_scratch[i*3u+1u]=vertices[i].position[1];
        b->position_scratch[i*3u+2u]=vertices[i].position[2];
    }
    if(!game_material_shade(&b->material,&b->light,normal,rgb))return -2;
    rgba=((uint32_t)(rgb[0]*255.0f)<<24)|((uint32_t)(rgb[1]*255.0f)<<16)|((uint32_t)(rgb[2]*255.0f)<<8)|255u;
    return ps3_rsxkit_backend_draw_indexed(b,b->position_scratch,indices,
                                            vertex_count,index_count,rgba);
}
static int mesh_end_callback(void *user)
{ps3_rsxkit_backend_end((Ps3RsxkitBackend *)user);return 0;}
MeshRenderBackend ps3_rsxkit_mesh_render_callbacks(void)
{
    MeshRenderBackend callbacks;
    callbacks.begin_frame=mesh_begin_callback;
    callbacks.draw_indexed=mesh_draw_callback;
    callbacks.end_frame=mesh_end_callback;
    return callbacks;
}

int ps3_rsxkit_backend_submit_srm1(Ps3RsxkitBackend *b,const void *bytes,
                                    uint32_t byte_count,uint32_t clear_rgb)
{
    MeshRenderBackend callbacks;
    int result;
    if(!b||!b->initialized||!bytes)return -1;
    callbacks=ps3_rsxkit_mesh_render_callbacks();
    result=ps3_rsxkit_backend_begin(b,clear_rgb);
    if(result!=0)return result;
    result=mesh_renderer_submit(bytes,byte_count,b->mesh_vertices,b->vertex_capacity,
                                b->mesh_indices,b->vertex_capacity,&callbacks,b);
    ps3_rsxkit_backend_end(b);
    return result;
}
