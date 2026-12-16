// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/inland_exclusion_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

InlandExclusionRater::InlandExclusionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for inland exclusion");
    }
}

double InlandExclusionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double InlandExclusionRater::baseRate(const InlandExclusionInput& in) const {
    const double rate = lookup("INLAND_EXCLUSION.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> InlandExclusionRater::validate(const InlandExclusionInput& in) const {
    std::vector<std::string> problems;
    if (in.exclusion_no.empty()) problems.emplace_back("exclusion no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    return problems;
}

double InlandExclusionRater::rateLevyByRoute(const InlandExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_EXCLUSION.LEVYBYROUTE", 1.25);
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

double InlandExclusionRater::rateExcessByRoute(const InlandExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_EXCLUSION.EXCESSBYROUTE", 1.25);
    if (in.priority > 1000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandExclusionRater::rateLevyByClass(const InlandExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_EXCLUSION.LEVYBYCLASS", 1.10);
    if (in.priority > 25000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandExclusionRater::rateBrokerage(const InlandExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_EXCLUSION.BROKERAGE", 1.25);
    if (in.priority > 25000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandExclusionRater::rateDiscountByRoute(const InlandExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_EXCLUSION.DISCOUNTBYROUTE", 0.95);
    if (in.priority > 50000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandExclusionRater::rateBrokerageByAge(const InlandExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_EXCLUSION.BROKERAGEBYAGE", 0.85);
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

double InlandExclusionRater::rateCommissionForTerm(const InlandExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_EXCLUSION.COMMISSIONFORTERM", 1.25);
    if (in.priority > 25000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandExclusionRater::rateDiscountForPeril(const InlandExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_EXCLUSION.DISCOUNTFORPERIL", 0.95);
    if (in.priority > 1000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
