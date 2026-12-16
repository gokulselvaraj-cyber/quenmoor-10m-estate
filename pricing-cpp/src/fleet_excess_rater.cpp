// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/fleet_excess_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

FleetExcessRater::FleetExcessRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for fleet excess");
    }
}

double FleetExcessRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double FleetExcessRater::baseRate(const FleetExcessInput& in) const {
    const double rate = lookup("FLEET_EXCESS.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> FleetExcessRater::validate(const FleetExcessInput& in) const {
    std::vector<std::string> problems;
    if (in.excess_no.empty()) problems.emplace_back("excess no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    return problems;
}

double FleetExcessRater::rateBrokerageByClass(const FleetExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_EXCESS.BROKERAGEBYCLASS", 0.85);
    if (in.priority > 1000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetExcessRater::rateBrokerageForPeril(const FleetExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_EXCESS.BROKERAGEFORPERIL", 0.95);
    if (in.priority > 50000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetExcessRater::rateExcess(const FleetExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_EXCESS.EXCESS", 1.10);
    if (in.sum_insured > 1000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetExcessRater::rateLevyByClass(const FleetExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_EXCESS.LEVYBYCLASS", 1.00);
    if (in.sum_insured > 25000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
