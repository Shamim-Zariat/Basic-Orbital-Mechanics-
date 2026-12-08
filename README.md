# Project Name

This project is a basic calculator that tells you basic information about a rocket from raw information about it

## Features

- Celestial body selection (Earth, Mars, Moon).
- Orbital velocity calculations using vis-viva equation.
- Semi-major axis and orbital period calculation 
- Fuel consumption and burn-time estimate
- Basic Orbital meneuver planning
- Delta v calculations

## Physics and mathematics
- Vis-viva equation 
- Keplers 3rd law
- Tsiolkovsky rocket equation
- Conservation of energy 

## Limitations
- Assumes idealized two-body orbital mechanics.
- Assumes impulsive, tangential orbital maneuvers.
- Does not account for atmospheric drag, gravitational perturbations or finite-burn trajectory  effects.
- Uses simplified rocket performance assumptions.

## Languages
- Python
- C++

## Purpose
Educational project exploring orbital mechanics, rocket equations and cross-language programming.

## Showcase of use

```text
Select your celestial body (Earth, Mars or Moon): Earth

Current orbit (Enter 0 to skip)
Current apogee altitude (m): 150000
Current perigee altitude (m): 90000

> Orbit results:
  Semi Major Axis: 6491000.00 m
  Orbital period: 86.74 min
  Velocity: Perigee: 7872.63 m/s | Apogee: 7800.20 m/s

Rocket specs (Enter 0 to skip)
Initial mass (Kg): 27000
Final Mass (Kg): 9000
Engine isp (S): 300
Engine Thrust (N): 2696830

> Rocket Results:
  Available Delta-V: 3232.11 m/s
  Max Burn Time: 19.64 s

Maneuver Planning (Enter 0 to skip)
Target Apogee Altitude (m): 200000
Target Perigee Altitude (m): 90000
Where is the burn happening? (P for Perigee / A for Apogee): P

> Target Results:
  Target Velocity: Perigee 7887.58 m/s | Apogee 7755.54 m/s
  Executing burn at PERIGEE to change APOGEE.
  Burn Needed: 14.95 m/s
  Burn Time Needed: 0.15 s
  Status: [SUCCESS] Delta-V is sufficient.
  [Vessel Updated] New Mass: 26863.15 Kg | Remaining Delta-V: 3217.16 m/s
