#ifndef SUNSET_VEHICLE_DAMAGE_H
#define SUNSET_VEHICLE_DAMAGE_H
#ifdef __cplusplus
extern "C" {
#endif
typedef struct {
    float body_health;       /* 0..1 */
    float engine_health;     /* 0..1 */
    float steering_health;   /* 0..1 */
    float accumulated_impact;
    int total_impacts;
} VehicleDamage;
typedef struct {
    float body_loss;
    float engine_loss;
    float steering_loss;
} VehicleDamageEvent;
void vehicle_damage_reset(VehicleDamage *damage);
void vehicle_damage_apply_impact(VehicleDamage *damage, float impact_speed_mps,
                                 float impact_exposure, VehicleDamageEvent *event);
#ifdef __cplusplus
}
#endif
#endif
