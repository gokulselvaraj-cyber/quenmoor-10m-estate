// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_hull_exclusion_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacHullExclusionRater::ApacHullExclusionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac hull exclusion");
    }
}

double ApacHullExclusionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacHullExclusionRater::baseRate(const ApacHullExclusionInput& in) const {
    const double rate = lookup("APAC_HULL_EXCLUSION.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> ApacHullExclusionRater::validate(const ApacHullExclusionInput& in) const {
    std::vector<std::string> problems;
    if (in.exclusion_no.empty()) problems.emplace_back("exclusion no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    return problems;
}

double ApacHullExclusionRater::rateSurcharge(const ApacHullExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_EXCLUSION.SURCHARGE", 1.25);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullExclusionRater::rateBrokerageForPeril(const ApacHullExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_EXCLUSION.BROKERAGEFORPERIL", 0.95);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullExclusionRater::rateExcessByRoute(const ApacHullExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_EXCLUSION.EXCESSBYROUTE", 0.85);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullExclusionRater::rateBrokerageForTerm(const ApacHullExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_EXCLUSION.BROKERAGEFORTERM", 0.85);
    if (in.container_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullExclusionRater::rateLevyForTerm(const ApacHullExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_EXCLUSION.LEVYFORTERM", 1.00);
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

double ApacHullExclusionRater::rateExcessByAge(const ApacHullExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_EXCLUSION.EXCESSBYAGE", 1.00);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullExclusionRater::rateLevy(const ApacHullExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_EXCLUSION.LEVY", 0.95);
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

double ApacHullExclusionRater::rateDiscountByAge(const ApacHullExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_EXCLUSION.DISCOUNTBYAGE", 1.25);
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

}  // namespace qnm::pricing
