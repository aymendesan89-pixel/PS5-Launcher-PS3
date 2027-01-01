# Material and lighting reference

Defines linear base color/alpha, emissive color, metallic, roughness and opacity. Validation rejects non-finite and out-of-range values. The CPU reference computes ambient + one directional Lambert term + emissive for deterministic tests and future shader parity checks.

Limitations: this is not a physically based BRDF. It has no textures, normal maps, shadows, tone mapping, gamma conversion or GPU upload. Roughness is reserved for a future shader and does not affect this reference. An RSX shader must reproduce or intentionally replace this contract.
