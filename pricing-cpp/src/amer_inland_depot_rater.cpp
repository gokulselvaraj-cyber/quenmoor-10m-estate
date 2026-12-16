// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_inland_depot_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerInlandDepotRater::AmerInlandDepotRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer inland depot");
    }
}

double AmerInlandDepotRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerInlandDepotRater::baseRate(const AmerInlandDepotInput& in) const {
    const double rate = lookup("AMER_INLAND_DEPOT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> AmerInlandDepotRater::validate(const AmerInlandDepotInput& in) const {
    std::vector<std::string> problems;
    if (in.depot_no.empty()) problems.emplace_back("depot no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    return problems;
}

double AmerInlandDepotRater::rateReserveByRoute(const AmerInlandDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_DEPOT.RESERVEBYROUTE", 1.10);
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

double AmerInlandDepotRater::rateReserve(const AmerInlandDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_DEPOT.RESERVE", 1.10);
    if (in.container_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandDepotRater::rateCommissionByAge(const AmerInlandDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_DEPOT.COMMISSIONBYAGE", 1.10);
    if (in.container_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandDepotRater::rateLevyForPeril(const AmerInlandDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_DEPOT.LEVYFORPERIL", 1.10);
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

double AmerInlandDepotRater::rateLoadingByAge(const AmerInlandDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_DEPOT.LOADINGBYAGE", 0.95);
    if (in.container_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandDepotRater::rateCommission(const AmerInlandDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_DEPOT.COMMISSION", 1.25);
    if (in.container_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandDepotRater::rateReserveByClass(const AmerInlandDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_DEPOT.RESERVEBYCLASS", 1.10);
    if (in.container_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandDepotRater::rateDiscountByRoute(const AmerInlandDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_DEPOT.DISCOUNTBYROUTE", 1.00);
    if (in.container_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
