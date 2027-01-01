#include "../frustum.h"
#include <assert.h>
#include <stdio.h>
int main(void){
    Mat4 vp;Frustum3 f;Aabb3 inside={{-0.5f,-0.5f,-5.5f},{0.5f,0.5f,-4.5f}};
    Aabb3 outside={{100,100,-5},{101,101,-4}};
    Aabb3 behind={{-1,-1,1},{1,1,2}};
    Aabb3 bad={{2,0,0},{1,1,1}};
    assert(mat4_perspective(&vp,1.04719755f,1.7777778f,0.1f,100.0f));
    assert(frustum3_from_view_projection(&f,&vp));
    assert(frustum3_intersects_aabb(&f,&inside));
    assert(!frustum3_intersects_aabb(&f,&outside));
    assert(!frustum3_intersects_aabb(&f,&behind));
    assert(!frustum3_intersects_aabb(&f,&bad));
    puts("Frustum culling tests: OK");return 0;
}
