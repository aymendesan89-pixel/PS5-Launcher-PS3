#include "transform3d.h"
#include <math.h>
void mat4_identity(Mat4 *o){int i;if(!o)return;for(i=0;i<16;i++)o->m[i]=0.0f;o->m[0]=o->m[5]=o->m[10]=o->m[15]=1.0f;}
void mat4_multiply(Mat4 *o,const Mat4 *a,const Mat4 *b){
    Mat4 r;int row,col,k;if(!o||!a||!b)return;
    for(row=0;row<4;row++)for(col=0;col<4;col++){
        float s=0;for(k=0;k<4;k++)s+=a->m[k*4+row]*b->m[col*4+k];
        r.m[col*4+row]=s;
    }*o=r;
}
static Vec3 sub(Vec3 a,Vec3 b){Vec3 r={a.x-b.x,a.y-b.y,a.z-b.z};return r;}
static float dot(Vec3 a,Vec3 b){return a.x*b.x+a.y*b.y+a.z*b.z;}
static Vec3 cross(Vec3 a,Vec3 b){Vec3 r={a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x};return r;}
static int norm(Vec3 *v){float n=sqrtf(dot(*v,*v));if(n<1e-7f)return 0;v->x/=n;v->y/=n;v->z/=n;return 1;}
int mat4_perspective(Mat4 *o,float fov,float aspect,float nearz,float farz){
    float f;if(!o||!isfinite(fov)||!isfinite(aspect)||!isfinite(nearz)||!isfinite(farz)||
       fov<=0.01f||fov>=3.13f||aspect<=0.001f||nearz<=0.0f||farz<=nearz)return 0;
    f=1.0f/tanf(fov*0.5f);mat4_identity(o);o->m[0]=f/aspect;o->m[5]=f;
    o->m[10]=(farz+nearz)/(nearz-farz);o->m[11]=-1.0f;
    o->m[14]=(2.0f*farz*nearz)/(nearz-farz);o->m[15]=0.0f;return 1;
}
void mat4_look_at(Mat4 *o,Vec3 eye,Vec3 target,Vec3 up){
    Vec3 f=sub(target,eye),s,u;int i;if(!o)return;
    if(!norm(&f)){mat4_identity(o);return;}s=cross(f,up);
    if(!norm(&s)){mat4_identity(o);return;}u=cross(s,f);
    for(i=0;i<16;i++)o->m[i]=0;
    o->m[0]=s.x;o->m[4]=s.y;o->m[8]=s.z;o->m[12]=-dot(s,eye);
    o->m[1]=u.x;o->m[5]=u.y;o->m[9]=u.z;o->m[13]=-dot(u,eye);
    o->m[2]=-f.x;o->m[6]=-f.y;o->m[10]=-f.z;o->m[14]=dot(f,eye);o->m[15]=1;
}
void mat4_transform_point(const Mat4 *m,Vec3 v,float o[4]){
    if(!m||!o)return;
    o[0]=m->m[0]*v.x+m->m[4]*v.y+m->m[8]*v.z+m->m[12];
    o[1]=m->m[1]*v.x+m->m[5]*v.y+m->m[9]*v.z+m->m[13];
    o[2]=m->m[2]*v.x+m->m[6]*v.y+m->m[10]*v.z+m->m[14];
    o[3]=m->m[3]*v.x+m->m[7]*v.y+m->m[11]*v.z+m->m[15];
}
