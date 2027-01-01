#ifndef SUNSET_TRANSFORM3D_H
#define SUNSET_TRANSFORM3D_H
#ifdef __cplusplus
extern "C" {
#endif
typedef struct { float m[16]; } Mat4;
typedef struct { float x,y,z; } Vec3;
void mat4_identity(Mat4 *out);
void mat4_multiply(Mat4 *out,const Mat4 *a,const Mat4 *b);
int mat4_perspective(Mat4 *out,float vertical_fov_radians,float aspect,float near_z,float far_z);
void mat4_look_at(Mat4 *out,Vec3 eye,Vec3 target,Vec3 up);
void mat4_transform_point(const Mat4 *m,Vec3 in,float out_xyzw[4]);
#ifdef __cplusplus
}
#endif
#endif
