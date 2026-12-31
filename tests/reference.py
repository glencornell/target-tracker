#!/usr/bin/env python3
"""Offline fixed surveyed-site fixture generation, independent of PROJ.

Requires mpmath 1.3.0. Uses decimal-string fixture inputs and 80-digit
arithmetic. The reference is the geometric straight chord projected into
an ellipsoidal local ENU basis. No dynamic inputs, tracking or integration.
"""
import mpmath as mp

mp.mp.dps = 80
M = mp.mpf
A = M('6378137')
F = 1 / M('298.257223563')
E2 = F * (2 - F)
RAD = mp.pi / 180

CASES = [
    (('55', '5', '200'), ('53.80939444', '2.12955', '73')),
    (('10', '179.999', '10'), ('10', '-179.999', '20')),
    (('-34.5', '18.2', '150'), ('-34.6', '18.4', '50')),
    (('89.99', '10', '0'), ('89.99', '100', '0')),
]

# Evaluate the ellipsoid and ellipsoidal-height definition directly.
def ecef(record):
    lat, lon, height = map(M, record)
    phi, lam = lat * RAD, lon * RAD
    sin_phi, cos_phi = mp.sin(phi), mp.cos(phi)
    radius = A / mp.sqrt(1 - E2 * sin_phi**2)
    return mp.matrix([
        (radius + height) * cos_phi * mp.cos(lam),
        (radius + height) * cos_phi * mp.sin(lam),
        (radius * (1 - E2) + height) * sin_phi,
    ])

# Each fixture is static. Evaluate Cartesian difference and orthonormal
# projection; no geodesic surface approximations or PROJ-derived values.
for i, (origin, site) in enumerate(CASES, 1):
    phi, lam = [M(value) * RAD for value in origin[:2]]
    r = mp.matrix([
        [-mp.sin(lam), mp.cos(lam), 0],
        [-mp.sin(phi)*mp.cos(lam), -mp.sin(phi)*mp.sin(lam), mp.cos(phi)],
        [mp.cos(phi)*mp.cos(lam), mp.cos(phi)*mp.sin(lam), mp.sin(phi)],
    ])
    delta = ecef(site) - ecef(origin)
    east, north, up = r * delta
    horizontal = mp.sqrt(east**2 + north**2)
    az = mp.atan2(east, north) / RAD % 360
    el = mp.atan2(up, horizontal) / RAD
    slant = mp.norm(delta)
    assert abs(mp.norm(r * delta) - slant) < M('1e-60')
    print(f'Case {i}: {origin} -> {site}')
    for name, value in [('azimuth_deg',az),('elevation_deg',el),('slant_range_m',slant)]:
        print(f'  {name}: {mp.nstr(value, 42)}')
