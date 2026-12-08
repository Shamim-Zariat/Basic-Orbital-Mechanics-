#include <iostream>
#include <cmath>
#include <string>
#include <iomanip>
#include <algorithm>

double EarthMu = 3.986e14;
double EarthRadius = 6371000.0;
double EarthG0 = 9.80665;

double MarsMu = 4.282837e13;
double MarsRadius = 3389500.0;
double MarsG0 = 3.721;

double MoonMu = 4.9048695e12;
double MoonRadius = 1737400.0;
double MoonG0 = 1.625;

double SelectedMu = EarthMu;
double SelectedRadius = EarthRadius;
double SelectedG0 = EarthG0;

void handleCurrentCelestial() {
    std::cout << "Select your celestial body (Earth, Mars or Moon): ";
    std::string celestialInput;
    std::cin >> celestialInput;
    std::transform(celestialInput.begin(), celestialInput.end(), celestialInput.begin(), ::tolower);

    if (celestialInput == "earth") {
        SelectedMu = EarthMu;
        SelectedRadius = EarthRadius;
        SelectedG0 = EarthG0;
    }
    else if (celestialInput == "mars") {
        SelectedMu = MarsMu;
        SelectedRadius = MarsRadius;
        SelectedG0 = MarsG0;
    }
    else if (celestialInput == "moon") {
        SelectedMu = MoonMu;
        SelectedRadius = MoonRadius;
        SelectedG0 = MoonG0;
    }
    else {
        std::cout << "invalid input, defaulting celestial body to Earth.\n";
        SelectedMu = EarthMu;
        SelectedRadius = EarthRadius;
        SelectedG0 = EarthG0;
    }
}

void handleCurrentOrbit(double& velocity_perigee, double& velocity_apogee) {
    std::cout << " Current orbit (Enter 0 to skip) \n";
    std::cout << "Current apogee altitude (m): ";
    double apogee_alt;
    std::cin >> apogee_alt;

    if (apogee_alt != 0) {
        std::cout << "Current perigee altitude (m): ";
        double perigee_alt;
        std::cin >> perigee_alt;

        double radius_apogee = SelectedRadius + apogee_alt;
        double radius_perigee = SelectedRadius + perigee_alt;
        double semi_major_axis = (radius_apogee + radius_perigee) / 2.0;

        // Vis-viva equation to find orbital speeds
        velocity_perigee = std::sqrt(SelectedMu * (2.0 / radius_perigee - 1.0 / semi_major_axis));
        velocity_apogee = std::sqrt(SelectedMu * (2.0 / radius_apogee - 1.0 / semi_major_axis));

        double orbital_period = 2 * 3.14159265 * std::sqrt(std::pow(semi_major_axis, 3) / SelectedMu) / 60.0;

        std::cout << "\n> Orbit results:\n";
        std::cout << "  SMA: " << semi_major_axis << " m | Period: " << orbital_period << " min\n";
        std::cout << "  Velocity: Perigee: " << velocity_perigee << " m/s | Apogee: " << velocity_apogee << " m/s\n";
    }
}

void handleRocketSpecs(double& initial_mass, double& isp, double& thrust, double& dv_max) {
    std::cout << "\n Rocket specs (Enter 0 to skip) \n";
    std::cout << "Initial mass (Kg): ";
    std::cin >> initial_mass;

    if (initial_mass != 0) {
        std::cout << "Final Mass (Kg): ";
        double final_mass;
        std::cin >> final_mass;
        std::cout << "Engine isp (S): ";
        std::cin >> isp;
        std::cout << "Engine Thrust (N): ";
        std::cin >> thrust;

        // rocket equation
        dv_max = isp * EarthG0 * std::log(initial_mass / final_mass);
        double fuel_mass = initial_mass - final_mass;
        double max_burn_time = (fuel_mass * isp * EarthG0) / thrust;

        std::cout << "\n> Rocket Results:\n";
        std::cout << "  Available Delta-V: " << dv_max << " m/s\n";
        std::cout << "  Max Burn Time: " << max_burn_time << " s\n";
    }
}

void handleManeuverPlanning(double velocity_perigee, double velocity_apogee, double initial_mass, double isp, double thrust, double dv_max) {
    std::cout << "\n Maneuver Planning (Enter 0 to skip) \n";
    std::cout << "Target Apogee Altitude (m): ";
    double target_apogee;
    std::cin >> target_apogee;

    if (target_apogee != 0) {
        std::cout << "Target Perigee Altitude (m): ";
        double target_perigee;
        std::cin >> target_perigee;

        std::string burn_loc;
        bool valid_input = false;

        do {
            std::cout << "Where is the burn happening? (P for Perigee / A for Apogee): ";
            std::cin >> burn_loc;
            if (!burn_loc.empty()) {
                burn_loc[0] = std::toupper(burn_loc[0]);
                burn_loc = burn_loc.substr(0, 1);
            }

            if (burn_loc == "P" || burn_loc == "A") {
                valid_input = true;
            } else {
                std::cout << "Error: Invalid choice. Please enter 'P' or 'A'.\n";
            }
        } while (!valid_input);

        double r_new_apogee = target_apogee + SelectedRadius;
        double r_new_perigee = target_perigee + SelectedRadius;
        double new_semi_major_axis = (r_new_apogee + r_new_perigee) / 2.0;

        double new_velocity_perigee = std::sqrt(SelectedMu * (2.0 / r_new_perigee - 1.0 / new_semi_major_axis));
        double new_velocity_apogee = std::sqrt(SelectedMu * (2.0 / r_new_apogee - 1.0 / new_semi_major_axis));

        std::cout << "\n> Target Results:\n";
        std::cout << "  Target Velocity: Perigee " << new_velocity_perigee << " m/s | Apogee " << new_velocity_apogee << " m/s\n";

        if (velocity_perigee != -1.0) {
            double needed_dv = 0.0;

            // calculates velocity at target
            if (burn_loc == "P") {
                needed_dv = std::abs(new_velocity_perigee - velocity_perigee);
                std::cout << "  Executing burn at PERIGEE to change APOGEE.\n";
            } else {
                needed_dv = std::abs(new_velocity_apogee - velocity_apogee);
                std::cout << "  Executing burn at APOGEE to change PERIGEE.\n";
            }
            std::cout << "  Burn Needed: " << needed_dv << " m/s\n";

            if (thrust != -1.0 && isp != -1.0 && initial_mass != -1.0) {
                // fuel burn math
                double m_final_after_burn = initial_mass / std::exp(needed_dv / (isp * EarthG0));
                double fuel_burned = initial_mass - m_final_after_burn;
                double mdot = thrust / (isp * EarthG0);
                double burn_time = fuel_burned / mdot;

                std::cout << "  Burn Time Needed: " << burn_time << " s\n";

                if (dv_max != -1.0) {
                    if (dv_max >= needed_dv) {
                        std::cout << "  Status: [SUCCESS] Delta-V is sufficient.\n";
                        initial_mass = m_final_after_burn;
                        dv_max -= needed_dv;
                        std::cout << "  [Vessel Updated] New Mass: " << initial_mass << " Kg | Remaining Delta-V: " << dv_max << " m/s\n";
                    } else {
                        std::cout << "  Status: [FAILED] Insufficient Delta-V!\n";
                    }
                }
            }
        } else {
            std::cout << "Error: Missing current orbit data for maneuver calculation.\n";
        }
    }
}

int main() {
    // stores values
    double velocity_perigee = -1.0;
    double velocity_apogee = -1.0;
    double dv_max = -1.0;
    double thrust = -1.0;
    double isp = -1.0;
    double initial_mass = -1.0;

    std::cout << std::fixed << std::setprecision(2);

    handleCurrentCelestial();

    handleCurrentOrbit(velocity_perigee, velocity_apogee);
    handleRocketSpecs(initial_mass, isp, thrust, dv_max);
    handleManeuverPlanning(velocity_perigee, velocity_apogee, initial_mass, isp, thrust, dv_max);

    return 0;
}