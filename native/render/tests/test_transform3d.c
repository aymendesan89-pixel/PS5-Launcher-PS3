#include "../transform3d.h"
#include <assert.h>
#include <math.h>
#include <stdio.h>
int main(void){
    Mat4 id,p,view,combined;float q[4];Vec3 eye={0,0,5},target={0,0,0},up={0,1,0},origin={0,0,0};
    mat4_identity(&id);mat4_transform_point(&id,origin,q);
    assert(q[0]==0&&q[1]==0&&q[2]==0&&q[3]==1);
    assert(mat4_perspective(&p,1.04719755f,16.0f/9.0f,0.1f,1000.0f));
    assert(p.m[0]>0&&p.m[5]>0&&p.m[11]==-1.0f);
    assert(!mat4_perspective(&p,1.0f,0.0f,0.1f,10.0f));
    mat4_look_at(&view,eye,target,up);
    mat4_multiply(&combined,&p,&view);
    mat4_transform_point(&view,origin,q);
    assert(fabsf(q[2]+5.0f)<0.0001f);
    assert(fabsf(q[3]-1.0f)<0.0001f);
    mat4_transform_point(&combined,origin,q);
    assert(q[3]>0.0f);
    puts("3D transform tests: OK");return 0;
}
