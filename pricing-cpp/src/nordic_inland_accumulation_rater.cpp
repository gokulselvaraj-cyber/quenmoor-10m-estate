// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_inland_accumulation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicInlandAccumulationRater::NordicInlandAccumulationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic inland accumulation");
    }
}

double NordicInlandAccumulationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicInlandAccumulationRater::baseRate(const NordicInlandAccumulationInput& in) const {
    const double rate = lookup("NORDIC_INLAND_ACCUMULATION.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> NordicInlandAccumulationRater::validate(const NordicInlandAccumulationInput& in) const {
    std::vector<std::string> problems;
    if (in.accumulation_no.empty()) problems.emplace_back("accumulation no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    return problems;
}

double NordicInlandAccumulationRater::rateLevy(const NordicInlandAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_ACCUMULATION.LEVY", 0.85);
    if (in.rate_pct > 25000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandAccumulationRater::rateReserveForPeril(const NordicInlandAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_ACCUMULATION.RESERVEFORPERIL", 0.85);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandAccumulationRater::rateDiscount(const NordicInlandAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_ACCUMULATION.DISCOUNT", 1.25);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandAccumulationRater::rateLoadingForTerm(const NordicInlandAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_ACCUMULATION.LOADINGFORTERM", 1.00);
    if (in.rate_pct > 50000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
