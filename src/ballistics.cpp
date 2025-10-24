#include "ballistics.h"

std::string resolve_path(const std::string& relative_path) {
    try {
        return boost::filesystem::absolute(relative_path).string();
    }
    catch (const boost::filesystem::filesystem_error& e)
    {
        throw std::runtime_error("Failed to open json: " +  relative_path);
    }
}

Vec3 operator+(const Vec3& a, const Vec3& b) {
    return {a.x + b.x, a.y + b.y, a.z + b.z};
}

Vec3 operator*(const Vec3& a, double scalar) {
    return {a.x * scalar, a.y * scalar, a.z * scalar};
}

bullet::bullet(const std::string& path) {
    const std::string absolute_path = resolve_path(path);
    std::ifstream config_file(absolute_path);
    if (!config_file.is_open()) {
        throw std::runtime_error("Failed to open json: " + absolute_path);
    }
    nlohmann::json config;
    config_file >> config;
    parse(config);
}

void bullet::parse(const nlohmann::json& config) {
    // eg. json structure
    /*
            {
                "shooter": {"x": 0, "y": 0, "z": 0},
                "target": {"x": 100, "y": 0, "z": 0},
                "muzzle_velocity": 50,
                "mass": 0.01,
                "dt": 0.01,
                "print_step": 10
            }
    */
    if (!(config.contains("shooter")
                && config["shooter"]["x"].is_number()
                && config["shooter"]["y"].is_number()
                && config["shooter"]["z"].is_number()))
    {
        throw std::runtime_error("Invalid or missing 'shooter' in config");
    }
    shooter.x = config["shooter"]["x"].get<double>();
    shooter.y = config["shooter"]["y"].get<double>();
    shooter.z = config["shooter"]["z"].get<double>();

    if (!(config.contains("target")
                && config["target"]["x"].is_number()
                && config["target"]["y"].is_number()
                && config["target"]["z"].is_number()))
    {
        throw std::runtime_error("Invalid or missing 'target' in config");
    }
    target.x = config["target"]["x"].get<double>();
    target.y = config["target"]["y"].get<double>();
    target.z = config["target"]["z"].get<double>();

    if (!(config.contains("muzzle_velocity") 
                && config["muzzle_velocity"].is_number()))
    {
        throw std::runtime_error("Invalid or missing 'muzzle_velocity' in config");
    }
    muzzle_velocity = config["muzzle_velocity"].get<double>();

    if (!(config.contains("mass") 
                && config["mass"].is_number()))
    {
        throw std::runtime_error("Invalid or missing 'mass' in config");
    }
    mass = config["mass"].get<double>();

    if (config.contains("dt") && config["dt"].is_number())
    {
        dt = config["dt"].get<double>();
    }
    if (config.contains("print_step") && config["print_step"].is_number_integer())
    {
        print_step = config["print_step"].get<int>();
    }
};




void bullet::gravity_system(entt::registry& registry, double d_t) noexcept {
    auto view = registry.view<Velocity>();
    for (auto entity : view) {
        auto& vel = view.get<Velocity>(entity);
        vel.vel.z -= G * d_t;
    }
};

void bullet::motion_system(entt::registry& registry, double d_t) noexcept {
    auto view = registry.view<Position, Velocity>();
    for (auto entity : view) {
        auto& pos = view.get<Position>(entity);
        auto& vel = view.get<Velocity>(entity);
        pos.pos = pos.pos + (vel.vel * d_t);
    }
};

std::tuple<double, double, double> bullet::horizontal_distance_and_directions() const noexcept {
    const double dx = target.x - shooter.x;
    const double dy = target.y - shooter.y;
    const double dist = std::sqrt(dx * dx + dy * dy);
    return {dist, dx/dist, dy/dist};
}

Vec3 bullet::initial_velocity(const double theta, const double dist_x, const double dist_y) const noexcept {
    const double theta_rad = theta * DEG_TO_RAD;
    const double muzzle_velocity_times_cos_theta_rad = muzzle_velocity * std::cos(theta_rad);
    const double vx = muzzle_velocity_times_cos_theta_rad * dist_x;
    const double vy = muzzle_velocity_times_cos_theta_rad * dist_y;
    const double vz = muzzle_velocity * std::sin(theta_rad);
    return Vec3{vx, vy, vz};
}


// Simulate trajectory for a given theta
//      return the distance error
//          (positive: simulation above the target (vertical distance),
//           negative: simulation closer then the target (horizontal distance))
double bullet::simulate(double theta, bool mute) const noexcept {
    entt::registry registry;
    auto bullet_sim = registry.create();
    registry.emplace<Position>(bullet_sim, shooter);
    registry.emplace<Velocity>(bullet_sim, Vec3{0, 0, 0});
    registry.emplace<Mass>(bullet_sim, 0.0); // Placeholder, not used

    const auto [dist, dist_x, dist_y] = horizontal_distance_and_directions();
    if (dist == 0.0)
    {
        return 0.0; // Shooter and target are at the same position (todo: better handling?)
    }

    registry.replace<Velocity>(bullet_sim, initial_velocity(theta, dist_x, dist_y));

    double time = 0.0;
    double current_dist = 0.0;
    double prev_dist = 0.0;
    Vec3 prev_pos = shooter;
    int step = 0;

    if (!mute && print_step > 0) {
        std::cout << std::fixed << std::setprecision(2);
        std::cout << "Simulation for theta = " << theta << " degrees\n";
        std::cout << "Time (s) | Pos X | Pos Y | Pos Z\n";
        std::cout << time << " | " << prev_pos.x << " | " << prev_pos.y << " | " << prev_pos.z << "\n";
    }

    while (true) {
        auto& pos = registry.get<Position>(bullet_sim);
        Vec3 current_pos = pos.pos;

        double dx_curr = current_pos.x - shooter.x;
        double dy_curr = current_pos.y - shooter.y;
        current_dist = dx_curr * dist_x + dy_curr * dist_y;

        if (current_dist > dist) {
            // return vertical distance because "dist - current_dist" is evaluated for different heights
            double fraction = (dist - prev_dist) / (current_dist - prev_dist);
            double interp_z = prev_pos.z + fraction * (current_pos.z - prev_pos.z);
            return interp_z - target.z; // possitive error
        }

        if (current_pos.z < 0.0) {
            return current_dist - dist; // negative error
        }

        prev_pos = current_pos;
        prev_dist = current_dist;

        bullet::gravity_system(registry, dt);
        motion_system(registry, dt);
        time += dt;
        step++;

        if    (!mute 
            && print_step > 0
            && (step % print_step) == 0) {
                std::cout << time << " | " 
                          << current_pos.x << " | "
                          << current_pos.y << " | "
                          << current_pos.z << "\n";
        }
    }
};

double bullet::low_angle_theta_binary_search(double low, double high) const noexcept {
    double theta = 0.0;
    while (high - low > epsilon_theta) {
        theta = (low + high) / 2.0;
        double error = simulate(theta, true);
        if (error > 0.0) {
            high = theta; // Too high, decrease theta
        } else {
            low = theta; // Too low, increase theta
        }
    }
    theta = (low + high) / 2.0;
    return theta;
};

double bullet::evaluate_theta() const noexcept {
    double theta = low_angle_theta_binary_search();

    double error = simulate(theta, true);
    if (std::abs(error) > 1.0) {
        std::cout << "Cannot reach the target.\n";
        return error_theta;
    }
//    std::cout << "Elevation angle: " << theta << " degrees\n";
    if (print_step > 0) {
        std::cout << "Running simulation:\n";
        simulate(theta, false);
        std::cout << "Simulation complete.\n\n";
    }
    return theta;
}

std::pair<double, double> bullet::both_thetas_brute_force_search
                                  (double min, double max, double step) const noexcept {
    bool sign_minus = true;
    double low_angle = 0.0;
    
    for(double theta = min; theta <= max; theta += step)
    {
        double error = simulate(theta, true);
//        std::cout << "Theta: = " << theta << ", error: " << error << " \n";
        if (sign_minus && error > 0.0)
        {
            sign_minus = false;
            low_angle = low_angle_theta_binary_search(theta - step, theta);
            std::cout << "Low angle theta found: " << low_angle << " degrees\n";
        }
        if (!sign_minus && error < 0.0)
        {
            sign_minus = true;
            double high_angle = low_angle_theta_binary_search(theta - step, theta);
            std::cout << "High angle theta found: " << high_angle << " degrees\n";
            return {low_angle, high_angle};
        }
    }
    return {error_theta, error_theta};
}


std::pair<double, double> bullet::evaluate_both_thetas() const noexcept {
    auto [low_angle, high_angle] = both_thetas_brute_force_search();

    if (low_angle == error_theta || high_angle == error_theta)
    {
        std::cout << "Cannot find both angles to reach the target.\n";
        return {error_theta, error_theta};
    }

    if (print_step > 0) {
        std::cout << "Running simulation for low angle:\n";
        simulate(low_angle, false);
        std::cout << "Simulation complete.\n\n";

        std::cout << "Running simulation for high angle:\n";
        simulate(high_angle, false);
        std::cout << "Simulation complete.\n\n";
    }
    return {low_angle, high_angle};
}
