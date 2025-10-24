#include "ballistics.h"

int main(int argc, char* argv[]) {
    const std::string config_path = "../../cfg/";

    bullet b(config_path + "simulation.json");
//    bullet b(config_path + "down2.json");
//    bullet b(config_path + "outOfRange1.json");
    double theta = b.evaluate_theta();
    std::cout << "Single theta found: " << theta << " degrees\n";

    auto [theta_low, theta_high] = b.evaluate_both_thetas();
    std::cout << "Low angle theta: " << theta_low << " degrees\n";
    std::cout << "High angle theta: " << theta_high << " degrees\n";

    return 0;
}

/* TODO:
     verify results in tests with math
     set/get functions
     instead of error_theta, use exceptions or stdexcept
     compiled against C++23 but never used
     tested on unix only, test on Windows
     more bullets? If not, rename the class to ballistics to be consistent with the file names
     implement shooting upwards better (see tests for details)
     brute force both thetas search optimization
     test edge cases (e.g. target at shooter's position, very close, very far, very high, very low, ...)
     test dt, muzzle_velocity, mass variations
     ignored parameters in json, see tests, dangerous
     


   Nice to have:
     air resistance
     all bullets in one entt::registry (entt::registry is reconstructed for each bullet now)

*/
