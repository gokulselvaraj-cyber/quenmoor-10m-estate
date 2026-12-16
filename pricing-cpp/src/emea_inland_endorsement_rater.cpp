// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_inland_endorsement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaInlandEndorsementRater::EmeaInlandEndorsementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea inland endorsement");
    }
}

double EmeaInlandEndorsementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaInlandEndorsementRater::baseRate(const EmeaInlandEndorsementInput& in) const {
    const double rate = lookup("EMEA_INLAND_ENDORSEMENT.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> EmeaInlandEndorsementRater::validate(const EmeaInlandEndorsementInput& in) const {
    std::vector<std::string> problems;
    if (in.endorsement_no.empty()) problems.emplace_back("endorsement no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    return problems;
}

double EmeaInlandEndorsementRater::rateBrokerage(const EmeaInlandEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_ENDORSEMENT.BROKERAGE", 0.95);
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

double EmeaInlandEndorsementRater::rateCommissionForTerm(const EmeaInlandEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_ENDORSEMENT.COMMISSIONFORTERM", 1.10);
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

double EmeaInlandEndorsementRater::rateLoadingByAge(const EmeaInlandEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_ENDORSEMENT.LOADINGBYAGE", 0.85);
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

double EmeaInlandEndorsementRater::rateLevyForTerm(const EmeaInlandEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_ENDORSEMENT.LEVYFORTERM", 0.85);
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

double EmeaInlandEndorsementRater::rateLevyForPeril(const EmeaInlandEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_ENDORSEMENT.LEVYFORPERIL", 1.25);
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

double EmeaInlandEndorsementRater::rateLevy(const EmeaInlandEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_ENDORSEMENT.LEVY", 1.10);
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

double EmeaInlandEndorsementRater::rateLevyByAge(const EmeaInlandEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_ENDORSEMENT.LEVYBYAGE", 0.85);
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

}  // namespace qnm::pricing
