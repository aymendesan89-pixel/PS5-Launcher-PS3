#include "frustum.h"
#include <math.h>
static int normalize_plane(Plane3 *p){
    float n=sqrtf(p->a*p->a+p->b*p->b+p->c*p->c);
    if(!isfinite(n)||n<1e-7f)return 0;
    p->a/=n;p->b/=n;p->c/=n;p->d/=n;return 1;
}
int frustum3_from_view_projection(Frustum3 *o,const Mat4 *m){
    int i;Plane3 p[6];
    if(!o||!m)return 0;
    for(i=0;i<4;i++)if(!isfinite(m->m[i]))return 0;
    /* Matrix is column-major; extract row 4 +/- rows 1, 2 and 3. */
    p[0]=(Plane3){m->m[3]+m->m[0],m->m[7]+m->m[4],m->m[11]+m->m[8],m->m[15]+m->m[12]};
    p[1]=(Plane3){m->m[3]-m->m[0],m->m[7]-m->m[4],m->m[11]-m->m[8],m->m[15]-m->m[12]};
    p[2]=(Plane3){m->m[3]+m->m[1],m->m[7]+m->m[5],m->m[11]+m->m[9],m->m[15]+m->m[13]};
    p[3]=(Plane3){m->m[3]-m->m[1],m->m[7]-m->m[5],m->m[11]-m->m[9],m->m[15]-m->m[13]};
    p[4]=(Plane3){m->m[3]+m->m[2],m->m[7]+m->m[6],m->m[11]+m->m[10],m->m[15]+m->m[14]};
    p[5]=(Plane3){m->m[3]-m->m[2],m->m[7]-m->m[6],m->m[11]-m->m[10],m->m[15]-m->m[14]};
    for(i=0;i<6;i++)if(!normalize_plane(&p[i]))return 0;
    for (i = 0; i < 6; ++i) {
        o->planes[i] = p[i];
    }
    return 1;
}
int frustum3_intersects_aabb(const Frustum3 *f,const Aabb3 *b){
    int i;if(!f||!b||b->min.x>b->max.x||b->min.y>b->max.y||b->min.z>b->max.z)return 0;
    for(i=0;i<6;i++){
        const Plane3 *p=&f->planes[i];
        Vec3 v={p->a>=0?b->max.x:b->min.x,p->b>=0?b->max.y:b->min.y,p->c>=0?b->max.z:b->min.z};
        if(p->a*v.x+p->b*v.y+p->c*v.z+p->d<0.0f)return 0;
    }return 1;
}
