// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/hull_accumulation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

HullAccumulationRater::HullAccumulationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for hull accumulation");
    }
}

double HullAccumulationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double HullAccumulationRater::baseRate(const HullAccumulationInput& in) const {
    const double rate = lookup("HULL_ACCUMULATION.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.exposure_amount)) * rate;
}

std::vector<std::string> HullAccumulationRater::validate(const HullAccumulationInput& in) const {
    std::vector<std::string> problems;
    if (in.accumulation_no.empty()) problems.emplace_back("accumulation no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    return problems;
}

double HullAccumulationRater::rateSurchargeForTerm(const HullAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_ACCUMULATION.SURCHARGEFORTERM", 0.85);
    if (in.exposure_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullAccumulationRater::rateDiscountByClass(const HullAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_ACCUMULATION.DISCOUNTBYCLASS", 1.00);
    if (in.exposure_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullAccumulationRater::rateDiscount(const HullAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_ACCUMULATION.DISCOUNT", 1.00);
    if (in.exposure_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullAccumulationRater::rateLevyByRoute(const HullAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_ACCUMULATION.LEVYBYROUTE", 1.00);
    if (in.exposure_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullAccumulationRater::rateLoadingByRoute(const HullAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_ACCUMULATION.LOADINGBYROUTE", 1.10);
    if (in.exposure_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
