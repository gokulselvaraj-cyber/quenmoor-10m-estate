// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_inland_exclusion_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfInlandExclusionRater::GulfInlandExclusionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf inland exclusion");
    }
}

double GulfInlandExclusionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfInlandExclusionRater::baseRate(const GulfInlandExclusionInput& in) const {
    const double rate = lookup("GULF_INLAND_EXCLUSION.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> GulfInlandExclusionRater::validate(const GulfInlandExclusionInput& in) const {
    std::vector<std::string> problems;
    if (in.exclusion_no.empty()) problems.emplace_back("exclusion no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    return problems;
}

double GulfInlandExclusionRater::rateLoadingByAge(const GulfInlandExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_EXCLUSION.LOADINGBYAGE", 1.25);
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

double GulfInlandExclusionRater::rateLevy(const GulfInlandExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_EXCLUSION.LEVY", 0.85);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfInlandExclusionRater::rateCommission(const GulfInlandExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_EXCLUSION.COMMISSION", 1.25);
    if (in.quantity > 1000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfInlandExclusionRater::rateExcessForPeril(const GulfInlandExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_EXCLUSION.EXCESSFORPERIL", 1.25);
    if (in.quantity > 50000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfInlandExclusionRater::rateBrokerageByRoute(const GulfInlandExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_EXCLUSION.BROKERAGEBYROUTE", 1.10);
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

double GulfInlandExclusionRater::rateDiscountByAge(const GulfInlandExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_EXCLUSION.DISCOUNTBYAGE", 1.00);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfInlandExclusionRater::rateSurchargeByRoute(const GulfInlandExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_EXCLUSION.SURCHARGEBYROUTE", 1.10);
    if (in.sum_insured > 1000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
