#pragma once

#include <entt/entt.hpp>
#include <iostream>
#include <cmath>
#include <iomanip>

#include <nlohmann/json.hpp>
#include <fstream>
//#include <stdexcept>
#include <boost/filesystem.hpp>

std::string resolve_path(const std::string& relative_path);

struct Vec3 {
    double x, y, z;
};

Vec3 operator+(const Vec3& a, const Vec3& b);
Vec3 operator*(const Vec3& a, double scalar);

struct Position {
    Vec3 pos;
};

struct Velocity {
    Vec3 vel;
};

struct Mass {
    double mass;
};


class bullet
{
public:
    bullet(const std::string& path);
    ~bullet() = default;

private:
    Vec3 shooter = {0, 0, 0};     // [m^3]
    Vec3 target = {0, 0, 0};      // [m^3]
    double muzzle_velocity = 0.0; // [m/s]
    double mass = 0.0;            // [kg]
    double dt = 0.01;             // [s]
    int print_step = 10;           // Print every print_step steps, 0 = no printing

    double epsilon_theta = 0.0001; // Convergence criterion for theta search


    void parse(const nlohmann::json& config);
    static constexpr double G = 9.81; // [m/s²]
    static constexpr double PI = 3.141592653589793;
    static constexpr double DEG_TO_RAD = PI / 180.0;
    static constexpr double RAD_TO_DEG = 180.0 / PI;

    std::tuple<double, double, double> horizontal_distance_and_directions() const noexcept;
    Vec3 initial_velocity(const double theta, const double dist_x, const double dist_y) const noexcept;


    static void gravity_system(entt::registry& registry, double d_t) noexcept;
    static void motion_system(entt::registry& registry, double d_t) noexcept;

    double simulate(double theta, bool mute) const noexcept;

    double low_angle_theta_binary_search(double low = 0, double high = 45) const noexcept;
    std::pair<double, double> both_thetas_brute_force_search(double min = -90, double max = 90, double step = 0.5) const noexcept;

public:
    double evaluate_theta() const noexcept;
    std::pair<double, double> evaluate_both_thetas() const noexcept;

    static constexpr double error_theta = -1000; // Error value when theta cannot be found

    // todo set/get functions
};