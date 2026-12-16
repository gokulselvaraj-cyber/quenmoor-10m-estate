// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_reinsurance_limit_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerReinsuranceLimitRater::AmerReinsuranceLimitRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer reinsurance limit");
    }
}

double AmerReinsuranceLimitRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerReinsuranceLimitRater::baseRate(const AmerReinsuranceLimitInput& in) const {
    const double rate = lookup("AMER_REINSURANCE_LIMIT.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> AmerReinsuranceLimitRater::validate(const AmerReinsuranceLimitInput& in) const {
    std::vector<std::string> problems;
    if (in.limit_no.empty()) problems.emplace_back("limit no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    return problems;
}

double AmerReinsuranceLimitRater::rateDiscountForPeril(const AmerReinsuranceLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_LIMIT.DISCOUNTFORPERIL", 1.25);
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

double AmerReinsuranceLimitRater::rateCommissionForPeril(const AmerReinsuranceLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_LIMIT.COMMISSIONFORPERIL", 1.25);
    if (in.container_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceLimitRater::rateExcess(const AmerReinsuranceLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_LIMIT.EXCESS", 1.10);
    if (in.container_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceLimitRater::rateExcessForTerm(const AmerReinsuranceLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_LIMIT.EXCESSFORTERM", 0.95);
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

double AmerReinsuranceLimitRater::rateSurchargeByAge(const AmerReinsuranceLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_LIMIT.SURCHARGEBYAGE", 1.00);
    if (in.container_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceLimitRater::rateReserve(const AmerReinsuranceLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_LIMIT.RESERVE", 1.10);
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

double AmerReinsuranceLimitRater::rateDiscount(const AmerReinsuranceLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_LIMIT.DISCOUNT", 1.25);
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

double AmerReinsuranceLimitRater::rateDiscountByAge(const AmerReinsuranceLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_LIMIT.DISCOUNTBYAGE", 0.85);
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

double AmerReinsuranceLimitRater::rateLevyForPeril(const AmerReinsuranceLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_LIMIT.LEVYFORPERIL", 1.25);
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

double AmerReinsuranceLimitRater::rateExcessByClass(const AmerReinsuranceLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_LIMIT.EXCESSBYCLASS", 0.95);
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

double AmerReinsuranceLimitRater::rateLevyForTerm(const AmerReinsuranceLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_LIMIT.LEVYFORTERM", 1.25);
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
