// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_offshore_exclusion_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerOffshoreExclusionRater::AmerOffshoreExclusionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer offshore exclusion");
    }
}

double AmerOffshoreExclusionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerOffshoreExclusionRater::baseRate(const AmerOffshoreExclusionInput& in) const {
    const double rate = lookup("AMER_OFFSHORE_EXCLUSION.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> AmerOffshoreExclusionRater::validate(const AmerOffshoreExclusionInput& in) const {
    std::vector<std::string> problems;
    if (in.exclusion_no.empty()) problems.emplace_back("exclusion no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    return problems;
}

double AmerOffshoreExclusionRater::rateReserveByClass(const AmerOffshoreExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_EXCLUSION.RESERVEBYCLASS", 1.10);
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

double AmerOffshoreExclusionRater::rateSurchargeForTerm(const AmerOffshoreExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_EXCLUSION.SURCHARGEFORTERM", 1.25);
    if (in.gross_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshoreExclusionRater::rateDiscountForPeril(const AmerOffshoreExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_EXCLUSION.DISCOUNTFORPERIL", 0.95);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshoreExclusionRater::rateLevyByAge(const AmerOffshoreExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_EXCLUSION.LEVYBYAGE", 1.00);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshoreExclusionRater::rateExcessForPeril(const AmerOffshoreExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_EXCLUSION.EXCESSFORPERIL", 0.95);
    if (in.deductible_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshoreExclusionRater::rateDiscountByClass(const AmerOffshoreExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_EXCLUSION.DISCOUNTBYCLASS", 1.00);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
