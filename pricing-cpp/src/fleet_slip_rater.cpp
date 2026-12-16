// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/fleet_slip_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

FleetSlipRater::FleetSlipRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for fleet slip");
    }
}

double FleetSlipRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double FleetSlipRater::baseRate(const FleetSlipInput& in) const {
    const double rate = lookup("FLEET_SLIP.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> FleetSlipRater::validate(const FleetSlipInput& in) const {
    std::vector<std::string> problems;
    if (in.slip_no.empty()) problems.emplace_back("slip no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    return problems;
}

double FleetSlipRater::rateLevyByRoute(const FleetSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_SLIP.LEVYBYROUTE", 1.00);
    if (in.line_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetSlipRater::rateSurchargeByClass(const FleetSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_SLIP.SURCHARGEBYCLASS", 1.00);
    if (in.line_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetSlipRater::rateBrokerageForPeril(const FleetSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_SLIP.BROKERAGEFORPERIL", 1.10);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetSlipRater::rateBrokerageByClass(const FleetSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_SLIP.BROKERAGEBYCLASS", 0.85);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
