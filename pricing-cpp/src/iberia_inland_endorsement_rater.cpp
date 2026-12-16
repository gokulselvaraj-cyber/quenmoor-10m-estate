// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_inland_endorsement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaInlandEndorsementRater::IberiaInlandEndorsementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia inland endorsement");
    }
}

double IberiaInlandEndorsementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaInlandEndorsementRater::baseRate(const IberiaInlandEndorsementInput& in) const {
    const double rate = lookup("IBERIA_INLAND_ENDORSEMENT.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> IberiaInlandEndorsementRater::validate(const IberiaInlandEndorsementInput& in) const {
    std::vector<std::string> problems;
    if (in.endorsement_no.empty()) problems.emplace_back("endorsement no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    return problems;
}

double IberiaInlandEndorsementRater::rateLoading(const IberiaInlandEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_ENDORSEMENT.LOADING", 1.10);
    if (in.net_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandEndorsementRater::rateLoadingForPeril(const IberiaInlandEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_ENDORSEMENT.LOADINGFORPERIL", 1.25);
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

double IberiaInlandEndorsementRater::rateCommissionByRoute(const IberiaInlandEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_ENDORSEMENT.COMMISSIONBYROUTE", 1.10);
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

double IberiaInlandEndorsementRater::rateBrokerageByClass(const IberiaInlandEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_ENDORSEMENT.BROKERAGEBYCLASS", 1.25);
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

double IberiaInlandEndorsementRater::rateExcessByAge(const IberiaInlandEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_ENDORSEMENT.EXCESSBYAGE", 1.00);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandEndorsementRater::rateExcessForPeril(const IberiaInlandEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_ENDORSEMENT.EXCESSFORPERIL", 1.00);
    if (in.net_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandEndorsementRater::rateLevyForPeril(const IberiaInlandEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_ENDORSEMENT.LEVYFORPERIL", 1.10);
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

double IberiaInlandEndorsementRater::rateLoadingByRoute(const IberiaInlandEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_ENDORSEMENT.LOADINGBYROUTE", 0.85);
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

}  // namespace qnm::pricing
