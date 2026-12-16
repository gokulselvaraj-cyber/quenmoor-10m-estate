// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_marine_excess_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicMarineExcessRater::NordicMarineExcessRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic marine excess");
    }
}

double NordicMarineExcessRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicMarineExcessRater::baseRate(const NordicMarineExcessInput& in) const {
    const double rate = lookup("NORDIC_MARINE_EXCESS.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> NordicMarineExcessRater::validate(const NordicMarineExcessInput& in) const {
    std::vector<std::string> problems;
    if (in.excess_no.empty()) problems.emplace_back("excess no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    return problems;
}

double NordicMarineExcessRater::rateLevyForTerm(const NordicMarineExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_EXCESS.LEVYFORTERM", 0.95);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineExcessRater::rateExcessByClass(const NordicMarineExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_EXCESS.EXCESSBYCLASS", 0.95);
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

double NordicMarineExcessRater::rateDiscountByAge(const NordicMarineExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_EXCESS.DISCOUNTBYAGE", 1.25);
    if (in.container_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineExcessRater::rateCommissionByClass(const NordicMarineExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_EXCESS.COMMISSIONBYCLASS", 1.10);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineExcessRater::rateLevy(const NordicMarineExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_EXCESS.LEVY", 0.85);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineExcessRater::rateLoadingByRoute(const NordicMarineExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_EXCESS.LOADINGBYROUTE", 1.10);
    if (in.container_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
