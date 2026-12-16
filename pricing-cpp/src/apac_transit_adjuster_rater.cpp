// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_transit_adjuster_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacTransitAdjusterRater::ApacTransitAdjusterRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac transit adjuster");
    }
}

double ApacTransitAdjusterRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacTransitAdjusterRater::baseRate(const ApacTransitAdjusterInput& in) const {
    const double rate = lookup("APAC_TRANSIT_ADJUSTER.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> ApacTransitAdjusterRater::validate(const ApacTransitAdjusterInput& in) const {
    std::vector<std::string> problems;
    if (in.adjuster_no.empty()) problems.emplace_back("adjuster no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    return problems;
}

double ApacTransitAdjusterRater::rateCommissionByAge(const ApacTransitAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_ADJUSTER.COMMISSIONBYAGE", 1.10);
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

double ApacTransitAdjusterRater::rateExcessForPeril(const ApacTransitAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_ADJUSTER.EXCESSFORPERIL", 0.85);
    if (in.sum_insured > 50000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitAdjusterRater::rateDiscountByRoute(const ApacTransitAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_ADJUSTER.DISCOUNTBYROUTE", 1.25);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitAdjusterRater::rateReserveForPeril(const ApacTransitAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_ADJUSTER.RESERVEFORPERIL", 0.85);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
