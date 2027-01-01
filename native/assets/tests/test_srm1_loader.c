#include "../srm1_loader.h"
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
static void put32(uint8_t *p,uint32_t v){p[0]=(uint8_t)v;p[1]=(uint8_t)(v>>8);p[2]=(uint8_t)(v>>16);p[3]=(uint8_t)(v>>24);}
static void putf(uint8_t *p,float f){uint32_t u;memcpy(&u,&f,4);put32(p,u);}
int main(void) {
    uint8_t data[16+3*32+3*4]={0};
    Srm1View view; Srm1Vertex vertex; uint32_t index;
    memcpy(data,"SRM1",4); put32(data+4,1);put32(data+8,3);put32(data+12,3);
    putf(data+16,1.25f);putf(data+20,2.0f);putf(data+24,3.0f);
    putf(data+28,0.0f);putf(data+32,1.0f);putf(data+36,0.0f);
    putf(data+40,0.5f);putf(data+44,0.75f);
    put32(data+16+3*32,0);put32(data+20+3*32,1);put32(data+24+3*32,2);
    assert(srm1_open_memory(data,sizeof(data),&view));
    assert(view.vertex_count==3 && view.index_count==3);
    assert(srm1_read_vertex(&view,0,&vertex));
    assert(vertex.position[0]==1.25f && vertex.uv[1]==0.75f);
    assert(srm1_read_index(&view,2,&index) && index==2);
    assert(!srm1_read_vertex(&view,3,&vertex));
    assert(!srm1_open_memory(data,sizeof(data)-1,&view));
    put32(data+20+3*32,3);
    assert(!srm1_open_memory(data,sizeof(data),&view));
    put32(data+20+3*32,1);
    put32(data+4,2);
    assert(!srm1_open_memory(data,sizeof(data),&view));
    puts("SRM1 loader tests: OK");
    return 0;
}
