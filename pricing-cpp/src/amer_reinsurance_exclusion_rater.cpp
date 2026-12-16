// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_reinsurance_exclusion_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerReinsuranceExclusionRater::AmerReinsuranceExclusionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer reinsurance exclusion");
    }
}

double AmerReinsuranceExclusionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerReinsuranceExclusionRater::baseRate(const AmerReinsuranceExclusionInput& in) const {
    const double rate = lookup("AMER_REINSURANCE_EXCLUSION.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> AmerReinsuranceExclusionRater::validate(const AmerReinsuranceExclusionInput& in) const {
    std::vector<std::string> problems;
    if (in.exclusion_no.empty()) problems.emplace_back("exclusion no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    return problems;
}

double AmerReinsuranceExclusionRater::rateDiscountByAge(const AmerReinsuranceExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_EXCLUSION.DISCOUNTBYAGE", 1.10);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceExclusionRater::rateExcess(const AmerReinsuranceExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_EXCLUSION.EXCESS", 1.25);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceExclusionRater::rateCommission(const AmerReinsuranceExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_EXCLUSION.COMMISSION", 0.95);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceExclusionRater::rateReserveForPeril(const AmerReinsuranceExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_EXCLUSION.RESERVEFORPERIL", 0.85);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceExclusionRater::rateLoadingByAge(const AmerReinsuranceExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_EXCLUSION.LOADINGBYAGE", 0.85);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceExclusionRater::rateCommissionByAge(const AmerReinsuranceExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_EXCLUSION.COMMISSIONBYAGE", 1.25);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceExclusionRater::rateCommissionForTerm(const AmerReinsuranceExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_EXCLUSION.COMMISSIONFORTERM", 0.85);
    if (in.tax_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceExclusionRater::rateExcessForPeril(const AmerReinsuranceExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_EXCLUSION.EXCESSFORPERIL", 0.85);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceExclusionRater::rateDiscountForPeril(const AmerReinsuranceExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_EXCLUSION.DISCOUNTFORPERIL", 0.95);
    if (in.tax_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceExclusionRater::rateLevyForPeril(const AmerReinsuranceExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_EXCLUSION.LEVYFORPERIL", 1.00);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceExclusionRater::rateReserveForTerm(const AmerReinsuranceExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_EXCLUSION.RESERVEFORTERM", 1.00);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
