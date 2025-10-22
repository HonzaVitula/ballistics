#define CATCH_CONFIG_MAIN
#include <catch2/catch.hpp>
#include "ballistics.h"

constexpr double do_not_shoot_yourself = -9999;
constexpr double bad_or_missing_file = -9998;
constexpr double fraction = 0.01;
constexpr double margin = 0.001;

void check_theta(std::string json, double expected)
{
    INFO("Exception while checking theta for config: " << json);
    std::unique_ptr<bullet> b;
    try
    {
        b = std::make_unique<bullet>(json);
    }
    catch(const std::exception& e)
    {
        CHECK_THAT(bad_or_missing_file, Catch::WithinAbs(expected, margin));
        std::cerr << e.what() << '\n';
        return;
    }
    double theta = b->evaluate_theta();
    CHECK_THAT(theta, Catch::WithinRel(expected, fraction));
}

void check_both_thetas(std::string json, double expected_low, double expected_high)
{
    INFO("While checking both thetas for config: " << json);
    std::unique_ptr<bullet> b;
    try
    {
        b = std::make_unique<bullet>(json);
    }
    catch(const std::exception& e)
    { // expected_high is not used in this case
        CHECK_THAT(bad_or_missing_file, Catch::WithinAbs(expected_low, margin));
        std::cerr << e.what() << '\n';
        return;
    }
    auto [theta_low, theta_high] = b->evaluate_both_thetas();
    CHECK_THAT(theta_low,  Catch::WithinRel(expected_low, fraction));
    CHECK_THAT(theta_high, Catch::WithinRel(expected_high, fraction));
}

TEST_CASE("Ballistics calculations", "[ballistics]")
{
    std::string name = "Common";
    SECTION(name)
    {
        std::cout << "\n---------Section: " << name << std::endl;
        check_theta      ("../cfg/simulation1.json", 14.72);
        check_both_thetas("../cfg/simulation1.json", 14.72, 75.28);
    }


    name = "OutOfRange";
    SECTION(name)
    {
        std::cout << "\n---------Section: " << name << std::endl;
        check_theta      ("../cfg/outOfRange1.json", bullet::error_theta);
        check_both_thetas("../cfg/outOfRange1.json", bullet::error_theta, bullet::error_theta);

        check_both_thetas("../cfg/down4.json", bullet::error_theta, bullet::error_theta);
    }


    name = "Down";
    SECTION(name)
    {
        std::cout << "\n---------Section: " << name << std::endl;
        check_both_thetas("../cfg/down1.json", -8.49, 87.5);
        check_both_thetas("../cfg/down2.json", -21.14, 85.0);
//        check_both_thetas("../cfg/down_do_not_shoot_yourself.json",
//                                       -89.4, do_not_shoot_yourself);
    }

    name = "Up";
    SECTION(name)
    {
        std::cout << "\n---------Section: " << name << std::endl;
        check_both_thetas("../cfg/up1.json", 84.3, 89.5);


        // todo implement shooting upwards better
        // check_both_thetas("../cfg/up2.json", 90, 90);
    }

    name = "Back again";
    SECTION("name")
    {
        std::cout << "\n---------Section: " << name << std::endl;
        check_theta      ("../cfg/simulation1back.json", 14.72);
        check_both_thetas("../cfg/simulation1back.json", 14.72, 75.28);

        check_both_thetas("../cfg/down1back.json", 14.18, 87.5);
    }

    name = "Pythagoras";
    SECTION(name)
    {
        std::cout << "\n---------Section: " << name << std::endl;
        check_theta      ("../cfg/simulation1pythagoras.json", 14.72);
        check_both_thetas("../cfg/simulation1pythagoras.json", 14.72, 75.28);
    }

    name = "Bad input";
    SECTION(name)
    {
        std::cout << "\n---------Section: " << name << std::endl;
        check_theta      ("../cfg/bad_input1.json", bad_or_missing_file);
        check_theta      ("../cfg/nonexisting_file.json", bad_or_missing_file);
        check_both_thetas("../cfg/bad_input2.json", bad_or_missing_file, 0/* not used */);
    }

    /*
    name = "Edge cases";
    SECTION(name)
    {
        std::cout << "\n---------Section: " << name << std::endl;
        check_both_thetas("../cfg/edge1.json", 0, 90);
    }*/


}
