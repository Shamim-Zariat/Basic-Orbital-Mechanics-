import math

#Standard gravitational parameters (m^3/s^2), mean radii (m), and reference gravity (m/s^2)
EarthMu = 3.986e14
EarthRadius = 6371000.0
EarthG0 = 9.80665

MarsMu = 4.282837e13
MarsRadius = 3389500.0
MarsG0 = 3.721

MoonMu = 4.9048695e12
MoonRadius = 1737400.0
MoonG0 = 1.625

SelectedMu = EarthMu
SelectedRadius = EarthRadius
SelectedG0 = EarthG0


def handle_current_celestial():
    global SelectedMu, SelectedRadius, SelectedG0
    celestial_input = input("Select your celestial body (Earth, Mars or Moon): ").strip().lower()
    if celestial_input == "earth":
        SelectedMu = EarthMu
        SelectedRadius = EarthRadius
        SelectedG0 = EarthG0
    elif celestial_input == "mars":
        SelectedMu = MarsMu
        SelectedRadius = MarsRadius
        SelectedG0 = MarsG0
    elif celestial_input == "moon":
        SelectedMu = MoonMu
        SelectedRadius = MoonRadius
        SelectedG0 = MoonG0
    else:
        print("Invalid input, defaulting celestial body to Earth.")
        SelectedMu = EarthMu
        SelectedRadius = EarthRadius
        SelectedG0 = EarthG0


def handle_current_orbit():
    print("\nCurrent orbit (Enter 0 to skip)")
    apogee_alt = float(input("Current apogee altitude (m): "))
    if apogee_alt != 0.0:
        perigee_alt = float(input("Current perigee altitude (m): "))
        
        #Ensure apogee is >= perigee
        if perigee_alt > apogee_alt:
            apogee_alt, perigee_alt = perigee_alt, apogee_alt

        radius_apogee = SelectedRadius + apogee_alt
        radius_perigee = SelectedRadius + perigee_alt
        semi_major_axis = (radius_apogee + radius_perigee) / 2.0

        #Vis-viva equation to find orbital speeds
        velocity_perigee = math.sqrt(SelectedMu * (2.0 / radius_perigee - 1.0 / semi_major_axis))
        velocity_apogee = math.sqrt(SelectedMu * (2.0 / radius_apogee - 1.0 / semi_major_axis))
        orbital_period = 2.0 * math.pi * math.sqrt((semi_major_axis ** 3) / SelectedMu) / 60.0

        print("\n> Orbit results:")
        print(f"  Semi Major Axis: {semi_major_axis:.2f} m")
        print(f"  Orbital period: {orbital_period:.2f} min")
        print(f"  Velocity: Perigee: {velocity_perigee:.2f} m/s | Apogee: {velocity_apogee:.2f} m/s")
        return velocity_perigee, velocity_apogee
    return -1.0, -1.0


def handle_rocket_specs():
    print("\nRocket specs (Enter 0 to skip)")
    initial_mass = float(input("Initial mass (Kg): "))
    if initial_mass != 0.0:
        final_mass = float(input("Final Mass (Kg): "))
        isp = float(input("Engine isp (S): "))
        thrust = float(input("Engine Thrust (N): "))

        #Tsiolkovsky rocket equation
        dv_max = isp * EarthG0 * math.log(initial_mass / final_mass)
        fuel_mass = initial_mass - final_mass
        max_burn_time = (fuel_mass * isp * EarthG0) / thrust

        print("\n> Rocket Results:")
        print(f"  Available Delta-V: {dv_max:.2f} m/s")
        print(f"  Max Burn Time: {max_burn_time:.2f} s")
        return initial_mass, isp, thrust, dv_max
    return -1.0, -1.0, -1.0, -1.0


def handle_maneuver_planning(velocity_perigee, velocity_apogee, initial_mass, isp, thrust, dv_max):
    print("\nManeuver Planning (Enter 0 to skip)")
    target_apogee = float(input("Target Apogee Altitude (m): "))
    if target_apogee != 0.0:
        target_perigee = float(input("Target Perigee Altitude (m): "))
        
        if target_perigee > target_apogee:
            target_apogee, target_perigee = target_perigee, target_apogee

        while True:
            burn_loc = input("Where is the burn happening? (P for Perigee / A for Apogee): ").strip()
            burn_loc = burn_loc[0].upper() if burn_loc else ""
            if burn_loc in ("P", "A"):
                break
            print("Error: Invalid choice. Please enter 'P' or 'A'.")

        r_new_apogee = target_apogee + SelectedRadius
        r_new_perigee = target_perigee + SelectedRadius
        new_semi_major_axis = (r_new_apogee + r_new_perigee) / 2.0

        new_velocity_perigee = math.sqrt(SelectedMu * (2.0 / r_new_perigee - 1.0 / new_semi_major_axis))
        new_velocity_apogee = math.sqrt(SelectedMu * (2.0 / r_new_apogee - 1.0 / new_semi_major_axis))

        print("\n> Target Results:")
        print(f"  Target Velocity: Perigee {new_velocity_perigee:.2f} m/s | Apogee {new_velocity_apogee:.2f} m/s")

        if velocity_perigee != -1.0:
            if burn_loc == "P":
                needed_dv = abs(new_velocity_perigee - velocity_perigee)
                print("  Executing burn at PERIGEE to change APOGEE.")
            else:
                needed_dv = abs(new_velocity_apogee - velocity_apogee)
                print("  Executing burn at APOGEE to change PERIGEE.")

            print(f"  Burn Needed: {needed_dv:.2f} m/s")

            if thrust != -1.0 and isp != -1.0 and initial_mass != -1.0:
                #Fuel burn math
                m_final_after_burn = initial_mass / math.exp(needed_dv / (isp * EarthG0))
                fuel_burned = initial_mass - m_final_after_burn
                mdot = thrust / (isp * EarthG0)
                burn_time = fuel_burned / mdot
                print(f"  Burn Time Needed: {burn_time:.2f} s")

                if dv_max != -1.0:
                    if dv_max >= needed_dv:
                        print("  Status: [SUCCESS] Delta-V is sufficient.")
                        initial_mass = m_final_after_burn
                        dv_max -= needed_dv
                        print(
                            f"  [Vessel Updated] New Mass: {initial_mass:.2f} Kg | "
                            f"Remaining Delta-V: {dv_max:.2f} m/s"
                        )
                    else:
                        print("  Status: [FAILED] Insufficient Delta-V!")
        else:
            print("Error: Missing current orbit data for maneuver calculation.")


def main():
    handle_current_celestial()
    velocity_perigee, velocity_apogee = handle_current_orbit()
    initial_mass, isp, thrust, dv_max = handle_rocket_specs()
    handle_maneuver_planning(velocity_perigee, velocity_apogee, initial_mass, isp, thrust, dv_max)


if __name__ == "__main__":
    main()
