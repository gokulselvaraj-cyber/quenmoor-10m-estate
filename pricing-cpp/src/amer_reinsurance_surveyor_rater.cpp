// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_reinsurance_surveyor_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerReinsuranceSurveyorRater::AmerReinsuranceSurveyorRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer reinsurance surveyor");
    }
}

double AmerReinsuranceSurveyorRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerReinsuranceSurveyorRater::baseRate(const AmerReinsuranceSurveyorInput& in) const {
    const double rate = lookup("AMER_REINSURANCE_SURVEYOR.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> AmerReinsuranceSurveyorRater::validate(const AmerReinsuranceSurveyorInput& in) const {
    std::vector<std::string> problems;
    if (in.surveyor_no.empty()) problems.emplace_back("surveyor no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    return problems;
}

double AmerReinsuranceSurveyorRater::rateLoadingByClass(const AmerReinsuranceSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_SURVEYOR.LOADINGBYCLASS", 1.00);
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

double AmerReinsuranceSurveyorRater::rateReserveByAge(const AmerReinsuranceSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_SURVEYOR.RESERVEBYAGE", 1.00);
    if (in.container_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceSurveyorRater::rateCommission(const AmerReinsuranceSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_SURVEYOR.COMMISSION", 0.85);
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

double AmerReinsuranceSurveyorRater::rateBrokerageByAge(const AmerReinsuranceSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_SURVEYOR.BROKERAGEBYAGE", 1.10);
    if (in.rate_pct > 1000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceSurveyorRater::rateBrokerageForTerm(const AmerReinsuranceSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_SURVEYOR.BROKERAGEFORTERM", 1.00);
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

double AmerReinsuranceSurveyorRater::rateDiscount(const AmerReinsuranceSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_SURVEYOR.DISCOUNT", 0.95);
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

double AmerReinsuranceSurveyorRater::rateExcessByAge(const AmerReinsuranceSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_SURVEYOR.EXCESSBYAGE", 0.95);
    if (in.container_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceSurveyorRater::rateDiscountByClass(const AmerReinsuranceSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_SURVEYOR.DISCOUNTBYCLASS", 1.00);
    if (in.rate_pct > 25000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
