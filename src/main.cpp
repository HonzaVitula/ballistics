#include "ballistics.h"



int main(int argc, char* argv[]) {
//    bullet b("../cfg/simulation.json");
//    bullet b("../cfg/down2.json");
    bullet b("../cfg/outOfRange1.json");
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
     implement shooting upwards better (see tests for details)
     test edge cases (e.g. target at shooter position, very close, very far, very high, very low, ...)
     test dt, muzzle_velocity, mass variations
     


   Nice to have:
     air resistance
     all bullets in one entt::registry (entt::registry is reconstructed for each bullet now)

*/
