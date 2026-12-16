// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_inland_accumulation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacInlandAccumulationRater::ApacInlandAccumulationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac inland accumulation");
    }
}

double ApacInlandAccumulationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacInlandAccumulationRater::baseRate(const ApacInlandAccumulationInput& in) const {
    const double rate = lookup("APAC_INLAND_ACCUMULATION.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> ApacInlandAccumulationRater::validate(const ApacInlandAccumulationInput& in) const {
    std::vector<std::string> problems;
    if (in.accumulation_no.empty()) problems.emplace_back("accumulation no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    return problems;
}

double ApacInlandAccumulationRater::rateSurchargeForTerm(const ApacInlandAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_ACCUMULATION.SURCHARGEFORTERM", 1.25);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandAccumulationRater::rateExcessForPeril(const ApacInlandAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_ACCUMULATION.EXCESSFORPERIL", 1.00);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandAccumulationRater::rateCommissionForPeril(const ApacInlandAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_ACCUMULATION.COMMISSIONFORPERIL", 0.95);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandAccumulationRater::rateExcessByClass(const ApacInlandAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_ACCUMULATION.EXCESSBYCLASS", 0.85);
    if (in.reserve_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandAccumulationRater::rateLevyForTerm(const ApacInlandAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_ACCUMULATION.LEVYFORTERM", 1.10);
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

double ApacInlandAccumulationRater::rateSurchargeByAge(const ApacInlandAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_ACCUMULATION.SURCHARGEBYAGE", 0.95);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandAccumulationRater::rateDiscountByRoute(const ApacInlandAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_ACCUMULATION.DISCOUNTBYROUTE", 0.95);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandAccumulationRater::rateReserve(const ApacInlandAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_ACCUMULATION.RESERVE", 1.10);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
