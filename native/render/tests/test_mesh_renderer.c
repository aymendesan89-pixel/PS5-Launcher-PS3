#include "../mesh_renderer.h"
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
static void put32(uint8_t*p,uint32_t v){p[0]=v;p[1]=v>>8;p[2]=v>>16;p[3]=v>>24;}
static void putf(uint8_t*p,float f){uint32_t u;memcpy(&u,&f,4);put32(p,u);}
static int draw_called;
static int draw(void*u,const RenderMeshVertex*v,uint32_t vc,const uint32_t*ix,uint32_t ic){
    (void)u; assert(vc==3 && ic==3); assert(v[1].position[0]==1.0f);
    assert(v[2].uv[1]==1.0f); assert(ix[0]==0 && ix[1]==1 && ix[2]==2);
    draw_called++; return 0;
}
int main(void){
    uint8_t b[16+3*32+3*4]={0};
    RenderMeshVertex v[3]; uint32_t ix[3];
    MeshRenderBackend backend={0,draw,0};
    unsigned i;
    memcpy(b,"SRM1",4);put32(b+4,1);put32(b+8,3);put32(b+12,3);
    for(i=0;i<3;i++){
        uint8_t*p=b+16+i*32;
        putf(p,(float)(i==1));putf(p+4,(float)(i==2));putf(p+8,0);
        putf(p+12,0);putf(p+16,0);putf(p+20,1);
        putf(p+24,(float)(i==1));putf(p+28,(float)(i==2));
    }
    put32(b+112,0);put32(b+116,1);put32(b+120,2);
    assert(mesh_renderer_submit(b,sizeof(b),v,3,ix,3,&backend,0)==0);
    assert(draw_called==1);
    assert(mesh_renderer_submit(b,sizeof(b),v,2,ix,3,&backend,0)==-3);
    assert(mesh_renderer_submit(b,sizeof(b)-1,v,3,ix,3,&backend,0)==-2);
    puts("Mesh renderer submission tests: OK");
    return 0;
}
