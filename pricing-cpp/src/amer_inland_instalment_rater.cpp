// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_inland_instalment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerInlandInstalmentRater::AmerInlandInstalmentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer inland instalment");
    }
}

double AmerInlandInstalmentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerInlandInstalmentRater::baseRate(const AmerInlandInstalmentInput& in) const {
    const double rate = lookup("AMER_INLAND_INSTALMENT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> AmerInlandInstalmentRater::validate(const AmerInlandInstalmentInput& in) const {
    std::vector<std::string> problems;
    if (in.instalment_no.empty()) problems.emplace_back("instalment no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    return problems;
}

double AmerInlandInstalmentRater::rateLevyForTerm(const AmerInlandInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_INSTALMENT.LEVYFORTERM", 0.85);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandInstalmentRater::rateReserveForTerm(const AmerInlandInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_INSTALMENT.RESERVEFORTERM", 1.00);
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

double AmerInlandInstalmentRater::rateLoadingForPeril(const AmerInlandInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_INSTALMENT.LOADINGFORPERIL", 1.00);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandInstalmentRater::rateExcessByAge(const AmerInlandInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_INSTALMENT.EXCESSBYAGE", 1.00);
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

}  // namespace qnm::pricing
