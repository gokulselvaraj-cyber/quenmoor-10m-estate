// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_marine_adjuster_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicMarineAdjusterRater::NordicMarineAdjusterRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic marine adjuster");
    }
}

double NordicMarineAdjusterRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicMarineAdjusterRater::baseRate(const NordicMarineAdjusterInput& in) const {
    const double rate = lookup("NORDIC_MARINE_ADJUSTER.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> NordicMarineAdjusterRater::validate(const NordicMarineAdjusterInput& in) const {
    std::vector<std::string> problems;
    if (in.adjuster_no.empty()) problems.emplace_back("adjuster no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    return problems;
}

double NordicMarineAdjusterRater::rateBrokerageForTerm(const NordicMarineAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_ADJUSTER.BROKERAGEFORTERM", 1.10);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineAdjusterRater::rateLevyForTerm(const NordicMarineAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_ADJUSTER.LEVYFORTERM", 1.10);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineAdjusterRater::rateCommissionForPeril(const NordicMarineAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_ADJUSTER.COMMISSIONFORPERIL", 1.25);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineAdjusterRater::rateReserve(const NordicMarineAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_ADJUSTER.RESERVE", 1.00);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineAdjusterRater::rateDiscountByClass(const NordicMarineAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_ADJUSTER.DISCOUNTBYCLASS", 1.25);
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

double NordicMarineAdjusterRater::rateReserveForTerm(const NordicMarineAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_ADJUSTER.RESERVEFORTERM", 1.00);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineAdjusterRater::rateBrokerageByRoute(const NordicMarineAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_ADJUSTER.BROKERAGEBYROUTE", 1.25);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineAdjusterRater::rateReserveByRoute(const NordicMarineAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_ADJUSTER.RESERVEBYROUTE", 0.95);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineAdjusterRater::rateCommissionByAge(const NordicMarineAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_ADJUSTER.COMMISSIONBYAGE", 1.25);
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

double NordicMarineAdjusterRater::rateDiscountForTerm(const NordicMarineAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_ADJUSTER.DISCOUNTFORTERM", 1.10);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
