#ifndef GAME_MATERIAL_H
#define GAME_MATERIAL_H
#ifdef __cplusplus
extern "C" {
#endif
typedef struct { float base_color[4]; float emissive[3]; float metallic; float roughness; float opacity; } GameMaterial;
typedef struct { float ambient[3]; float direction[3]; float color[3]; float intensity; } GameDirectionalLight;
int game_material_valid(const GameMaterial *material);
int game_material_shade(const GameMaterial *material,const GameDirectionalLight *light,const float normal[3],float out_rgb[3]);
#ifdef __cplusplus
}
#endif
#endif
