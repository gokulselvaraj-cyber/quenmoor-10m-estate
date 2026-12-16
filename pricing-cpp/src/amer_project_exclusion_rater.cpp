// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_project_exclusion_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerProjectExclusionRater::AmerProjectExclusionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer project exclusion");
    }
}

double AmerProjectExclusionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerProjectExclusionRater::baseRate(const AmerProjectExclusionInput& in) const {
    const double rate = lookup("AMER_PROJECT_EXCLUSION.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> AmerProjectExclusionRater::validate(const AmerProjectExclusionInput& in) const {
    std::vector<std::string> problems;
    if (in.exclusion_no.empty()) problems.emplace_back("exclusion no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    return problems;
}

double AmerProjectExclusionRater::rateCommissionByAge(const AmerProjectExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_EXCLUSION.COMMISSIONBYAGE", 1.00);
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

double AmerProjectExclusionRater::rateSurchargeForPeril(const AmerProjectExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_EXCLUSION.SURCHARGEFORPERIL", 1.00);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectExclusionRater::rateDiscountByAge(const AmerProjectExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_EXCLUSION.DISCOUNTBYAGE", 0.85);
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

double AmerProjectExclusionRater::rateCommissionByClass(const AmerProjectExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_EXCLUSION.COMMISSIONBYCLASS", 0.85);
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

double AmerProjectExclusionRater::rateLevyForPeril(const AmerProjectExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_EXCLUSION.LEVYFORPERIL", 1.00);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectExclusionRater::rateLevy(const AmerProjectExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_EXCLUSION.LEVY", 0.95);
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

double AmerProjectExclusionRater::rateReserveByAge(const AmerProjectExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_EXCLUSION.RESERVEBYAGE", 1.10);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectExclusionRater::rateBrokerageForTerm(const AmerProjectExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_EXCLUSION.BROKERAGEFORTERM", 1.10);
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

double AmerProjectExclusionRater::rateExcessForPeril(const AmerProjectExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_EXCLUSION.EXCESSFORPERIL", 1.00);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectExclusionRater::rateDiscountByClass(const AmerProjectExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_EXCLUSION.DISCOUNTBYCLASS", 1.25);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectExclusionRater::rateLevyForTerm(const AmerProjectExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_EXCLUSION.LEVYFORTERM", 1.10);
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
