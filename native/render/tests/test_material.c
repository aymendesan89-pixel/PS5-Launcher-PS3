#include "../material.h"
#include <assert.h>
#include <math.h>
#include <stdio.h>
int main(void){GameMaterial m={{0.8f,0.5f,0.25f,1},{0,0,0},0,0.5f,1};GameDirectionalLight l={{0.1f,0.1f,0.1f},{0,0,-1},{1,1,1},1};float n[3]={0,0,1},o[3];assert(game_material_valid(&m));assert(game_material_shade(&m,&l,n,o));assert(fabsf(o[0]-0.88f)<0.0001f);assert(fabsf(o[1]-0.55f)<0.0001f);assert(fabsf(o[2]-0.275f)<0.0001f);m.roughness=0;assert(!game_material_valid(&m));m.roughness=0.5f;n[0]=n[1]=n[2]=0;assert(!game_material_shade(&m,&l,n,o));puts("material tests: ok");return 0;}
