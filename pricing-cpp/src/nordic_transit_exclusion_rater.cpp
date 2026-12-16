// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_transit_exclusion_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicTransitExclusionRater::NordicTransitExclusionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic transit exclusion");
    }
}

double NordicTransitExclusionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicTransitExclusionRater::baseRate(const NordicTransitExclusionInput& in) const {
    const double rate = lookup("NORDIC_TRANSIT_EXCLUSION.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> NordicTransitExclusionRater::validate(const NordicTransitExclusionInput& in) const {
    std::vector<std::string> problems;
    if (in.exclusion_no.empty()) problems.emplace_back("exclusion no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    return problems;
}

double NordicTransitExclusionRater::rateReserve(const NordicTransitExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_EXCLUSION.RESERVE", 0.95);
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

double NordicTransitExclusionRater::rateCommissionByAge(const NordicTransitExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_EXCLUSION.COMMISSIONBYAGE", 1.00);
    if (in.sum_insured > 1000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitExclusionRater::rateDiscountForPeril(const NordicTransitExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_EXCLUSION.DISCOUNTFORPERIL", 1.10);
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

double NordicTransitExclusionRater::rateReserveByRoute(const NordicTransitExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_EXCLUSION.RESERVEBYROUTE", 0.95);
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

}  // namespace qnm::pricing
