// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_inland_exclusion_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicInlandExclusionRater::NordicInlandExclusionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic inland exclusion");
    }
}

double NordicInlandExclusionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicInlandExclusionRater::baseRate(const NordicInlandExclusionInput& in) const {
    const double rate = lookup("NORDIC_INLAND_EXCLUSION.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> NordicInlandExclusionRater::validate(const NordicInlandExclusionInput& in) const {
    std::vector<std::string> problems;
    if (in.exclusion_no.empty()) problems.emplace_back("exclusion no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    return problems;
}

double NordicInlandExclusionRater::rateLoadingByClass(const NordicInlandExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_EXCLUSION.LOADINGBYCLASS", 0.85);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandExclusionRater::rateBrokerageByAge(const NordicInlandExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_EXCLUSION.BROKERAGEBYAGE", 0.85);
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

double NordicInlandExclusionRater::rateLoadingForTerm(const NordicInlandExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_EXCLUSION.LOADINGFORTERM", 1.00);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandExclusionRater::rateLoadingByRoute(const NordicInlandExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_EXCLUSION.LOADINGBYROUTE", 1.00);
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

double NordicInlandExclusionRater::rateDiscountForPeril(const NordicInlandExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_EXCLUSION.DISCOUNTFORPERIL", 1.10);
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

double NordicInlandExclusionRater::rateDiscountByClass(const NordicInlandExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_EXCLUSION.DISCOUNTBYCLASS", 1.10);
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

double NordicInlandExclusionRater::rateExcessByRoute(const NordicInlandExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_EXCLUSION.EXCESSBYROUTE", 1.00);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandExclusionRater::rateSurchargeForPeril(const NordicInlandExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_EXCLUSION.SURCHARGEFORPERIL", 1.25);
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

double NordicInlandExclusionRater::rateExcessForPeril(const NordicInlandExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_EXCLUSION.EXCESSFORPERIL", 0.85);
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

double NordicInlandExclusionRater::rateSurchargeByAge(const NordicInlandExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_EXCLUSION.SURCHARGEBYAGE", 0.85);
    if (in.sum_insured > 1000000) {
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
