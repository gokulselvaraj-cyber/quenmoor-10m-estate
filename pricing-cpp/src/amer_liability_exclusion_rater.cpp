// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_liability_exclusion_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerLiabilityExclusionRater::AmerLiabilityExclusionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer liability exclusion");
    }
}

double AmerLiabilityExclusionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerLiabilityExclusionRater::baseRate(const AmerLiabilityExclusionInput& in) const {
    const double rate = lookup("AMER_LIABILITY_EXCLUSION.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> AmerLiabilityExclusionRater::validate(const AmerLiabilityExclusionInput& in) const {
    std::vector<std::string> problems;
    if (in.exclusion_no.empty()) problems.emplace_back("exclusion no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    return problems;
}

double AmerLiabilityExclusionRater::rateSurchargeForPeril(const AmerLiabilityExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_EXCLUSION.SURCHARGEFORPERIL", 0.95);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityExclusionRater::rateLevyByRoute(const AmerLiabilityExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_EXCLUSION.LEVYBYROUTE", 0.95);
    if (in.quantity > 25000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityExclusionRater::rateBrokerageForPeril(const AmerLiabilityExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_EXCLUSION.BROKERAGEFORPERIL", 0.85);
    if (in.net_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityExclusionRater::rateReserveByAge(const AmerLiabilityExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_EXCLUSION.RESERVEBYAGE", 0.85);
    if (in.quantity > 50000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityExclusionRater::rateCommissionByRoute(const AmerLiabilityExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_EXCLUSION.COMMISSIONBYROUTE", 1.25);
    if (in.net_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
