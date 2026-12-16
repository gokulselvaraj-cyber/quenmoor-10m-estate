// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_transit_exclusion_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerTransitExclusionRater::AmerTransitExclusionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer transit exclusion");
    }
}

double AmerTransitExclusionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerTransitExclusionRater::baseRate(const AmerTransitExclusionInput& in) const {
    const double rate = lookup("AMER_TRANSIT_EXCLUSION.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> AmerTransitExclusionRater::validate(const AmerTransitExclusionInput& in) const {
    std::vector<std::string> problems;
    if (in.exclusion_no.empty()) problems.emplace_back("exclusion no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    return problems;
}

double AmerTransitExclusionRater::rateLoadingByAge(const AmerTransitExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_EXCLUSION.LOADINGBYAGE", 1.25);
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

double AmerTransitExclusionRater::rateLevyByClass(const AmerTransitExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_EXCLUSION.LEVYBYCLASS", 1.10);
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

double AmerTransitExclusionRater::rateSurcharge(const AmerTransitExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_EXCLUSION.SURCHARGE", 1.00);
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

double AmerTransitExclusionRater::rateBrokerageByRoute(const AmerTransitExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_EXCLUSION.BROKERAGEBYROUTE", 1.00);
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

double AmerTransitExclusionRater::rateReserve(const AmerTransitExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_EXCLUSION.RESERVE", 0.95);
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

double AmerTransitExclusionRater::rateCommissionByRoute(const AmerTransitExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_EXCLUSION.COMMISSIONBYROUTE", 0.95);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitExclusionRater::rateExcessByClass(const AmerTransitExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_EXCLUSION.EXCESSBYCLASS", 0.85);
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

double AmerTransitExclusionRater::rateSurchargeByAge(const AmerTransitExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_EXCLUSION.SURCHARGEBYAGE", 1.25);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitExclusionRater::rateDiscountByAge(const AmerTransitExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_EXCLUSION.DISCOUNTBYAGE", 0.95);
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

double AmerTransitExclusionRater::rateSurchargeByRoute(const AmerTransitExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_EXCLUSION.SURCHARGEBYROUTE", 1.10);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
