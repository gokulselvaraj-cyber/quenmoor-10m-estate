// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/fleet_instalment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

FleetInstalmentRater::FleetInstalmentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for fleet instalment");
    }
}

double FleetInstalmentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double FleetInstalmentRater::baseRate(const FleetInstalmentInput& in) const {
    const double rate = lookup("FLEET_INSTALMENT.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> FleetInstalmentRater::validate(const FleetInstalmentInput& in) const {
    std::vector<std::string> problems;
    if (in.instalment_no.empty()) problems.emplace_back("instalment no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    return problems;
}

double FleetInstalmentRater::rateLoadingByClass(const FleetInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_INSTALMENT.LOADINGBYCLASS", 1.00);
    if (in.reserve_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetInstalmentRater::rateDiscountByAge(const FleetInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_INSTALMENT.DISCOUNTBYAGE", 1.25);
    if (in.quantity > 1000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetInstalmentRater::rateDiscount(const FleetInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_INSTALMENT.DISCOUNT", 0.95);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetInstalmentRater::rateLoadingForTerm(const FleetInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_INSTALMENT.LOADINGFORTERM", 1.25);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetInstalmentRater::rateDiscountByRoute(const FleetInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_INSTALMENT.DISCOUNTBYROUTE", 0.95);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
