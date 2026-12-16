// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_liability_adjuster_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerLiabilityAdjusterRater::AmerLiabilityAdjusterRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer liability adjuster");
    }
}

double AmerLiabilityAdjusterRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerLiabilityAdjusterRater::baseRate(const AmerLiabilityAdjusterInput& in) const {
    const double rate = lookup("AMER_LIABILITY_ADJUSTER.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> AmerLiabilityAdjusterRater::validate(const AmerLiabilityAdjusterInput& in) const {
    std::vector<std::string> problems;
    if (in.adjuster_no.empty()) problems.emplace_back("adjuster no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    return problems;
}

double AmerLiabilityAdjusterRater::rateLevyByAge(const AmerLiabilityAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_ADJUSTER.LEVYBYAGE", 1.10);
    if (in.line_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityAdjusterRater::rateLoadingByRoute(const AmerLiabilityAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_ADJUSTER.LOADINGBYROUTE", 0.85);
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

double AmerLiabilityAdjusterRater::rateReserveForTerm(const AmerLiabilityAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_ADJUSTER.RESERVEFORTERM", 1.00);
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

double AmerLiabilityAdjusterRater::rateReserve(const AmerLiabilityAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_ADJUSTER.RESERVE", 1.25);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityAdjusterRater::rateCommissionForTerm(const AmerLiabilityAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_ADJUSTER.COMMISSIONFORTERM", 1.25);
    if (in.line_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityAdjusterRater::rateLoadingForTerm(const AmerLiabilityAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_ADJUSTER.LOADINGFORTERM", 0.95);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityAdjusterRater::rateDiscountByAge(const AmerLiabilityAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_ADJUSTER.DISCOUNTBYAGE", 1.10);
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

double AmerLiabilityAdjusterRater::rateBrokerage(const AmerLiabilityAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_ADJUSTER.BROKERAGE", 1.00);
    if (in.line_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityAdjusterRater::rateLevyForTerm(const AmerLiabilityAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_ADJUSTER.LEVYFORTERM", 1.00);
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

double AmerLiabilityAdjusterRater::rateCommissionByClass(const AmerLiabilityAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_ADJUSTER.COMMISSIONBYCLASS", 0.95);
    if (in.line_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityAdjusterRater::rateExcessByRoute(const AmerLiabilityAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_ADJUSTER.EXCESSBYROUTE", 0.85);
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

}  // namespace qnm::pricing
