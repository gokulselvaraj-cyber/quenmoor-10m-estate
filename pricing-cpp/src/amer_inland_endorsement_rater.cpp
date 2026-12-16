// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_inland_endorsement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerInlandEndorsementRater::AmerInlandEndorsementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer inland endorsement");
    }
}

double AmerInlandEndorsementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerInlandEndorsementRater::baseRate(const AmerInlandEndorsementInput& in) const {
    const double rate = lookup("AMER_INLAND_ENDORSEMENT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> AmerInlandEndorsementRater::validate(const AmerInlandEndorsementInput& in) const {
    std::vector<std::string> problems;
    if (in.endorsement_no.empty()) problems.emplace_back("endorsement no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    return problems;
}

double AmerInlandEndorsementRater::rateLevyForPeril(const AmerInlandEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_ENDORSEMENT.LEVYFORPERIL", 0.95);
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

double AmerInlandEndorsementRater::rateLoadingForTerm(const AmerInlandEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_ENDORSEMENT.LOADINGFORTERM", 1.25);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandEndorsementRater::rateExcessByClass(const AmerInlandEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_ENDORSEMENT.EXCESSBYCLASS", 1.00);
    if (in.container_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandEndorsementRater::rateLevy(const AmerInlandEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_ENDORSEMENT.LEVY", 1.25);
    if (in.tax_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandEndorsementRater::rateCommissionForTerm(const AmerInlandEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_ENDORSEMENT.COMMISSIONFORTERM", 1.25);
    if (in.container_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandEndorsementRater::rateBrokerage(const AmerInlandEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_ENDORSEMENT.BROKERAGE", 1.25);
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

double AmerInlandEndorsementRater::rateReserve(const AmerInlandEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_ENDORSEMENT.RESERVE", 0.85);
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

double AmerInlandEndorsementRater::rateDiscountForPeril(const AmerInlandEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_ENDORSEMENT.DISCOUNTFORPERIL", 1.10);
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
