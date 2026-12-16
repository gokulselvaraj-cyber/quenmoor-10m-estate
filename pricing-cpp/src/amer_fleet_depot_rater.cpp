// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_fleet_depot_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerFleetDepotRater::AmerFleetDepotRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer fleet depot");
    }
}

double AmerFleetDepotRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerFleetDepotRater::baseRate(const AmerFleetDepotInput& in) const {
    const double rate = lookup("AMER_FLEET_DEPOT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> AmerFleetDepotRater::validate(const AmerFleetDepotInput& in) const {
    std::vector<std::string> problems;
    if (in.depot_no.empty()) problems.emplace_back("depot no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    return problems;
}

double AmerFleetDepotRater::rateExcessByAge(const AmerFleetDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_DEPOT.EXCESSBYAGE", 1.25);
    if (in.priority > 25000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetDepotRater::rateReserveForPeril(const AmerFleetDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_DEPOT.RESERVEFORPERIL", 1.10);
    if (in.priority > 1000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetDepotRater::rateCommissionForPeril(const AmerFleetDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_DEPOT.COMMISSIONFORPERIL", 1.00);
    if (in.priority > 1000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetDepotRater::rateExcessForPeril(const AmerFleetDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_DEPOT.EXCESSFORPERIL", 1.25);
    if (in.priority > 25000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetDepotRater::rateLoading(const AmerFleetDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_DEPOT.LOADING", 0.85);
    if (in.priority > 25000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetDepotRater::rateSurchargeByClass(const AmerFleetDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_DEPOT.SURCHARGEBYCLASS", 1.25);
    if (in.priority > 50000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetDepotRater::rateExcess(const AmerFleetDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_DEPOT.EXCESS", 0.85);
    if (in.priority > 1000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
