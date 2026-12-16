// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/marine_depot_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

MarineDepotRater::MarineDepotRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for marine depot");
    }
}

double MarineDepotRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double MarineDepotRater::baseRate(const MarineDepotInput& in) const {
    const double rate = lookup("MARINE_DEPOT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> MarineDepotRater::validate(const MarineDepotInput& in) const {
    std::vector<std::string> problems;
    if (in.depot_no.empty()) problems.emplace_back("depot no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    return problems;
}

double MarineDepotRater::rateBrokerage(const MarineDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_DEPOT.BROKERAGE", 1.25);
    if (in.container_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineDepotRater::rateDiscountForPeril(const MarineDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_DEPOT.DISCOUNTFORPERIL", 0.85);
    if (in.container_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineDepotRater::rateBrokerageByClass(const MarineDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_DEPOT.BROKERAGEBYCLASS", 1.25);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineDepotRater::rateReserve(const MarineDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_DEPOT.RESERVE", 1.00);
    if (in.container_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineDepotRater::rateLevyByAge(const MarineDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_DEPOT.LEVYBYAGE", 1.00);
    if (in.container_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineDepotRater::rateExcessByAge(const MarineDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_DEPOT.EXCESSBYAGE", 1.00);
    if (in.priority > 1000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
