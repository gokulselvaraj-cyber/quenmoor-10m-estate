// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/fleet_premium_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

FleetPremiumRater::FleetPremiumRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for fleet premium");
    }
}

double FleetPremiumRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double FleetPremiumRater::baseRate(const FleetPremiumInput& in) const {
    const double rate = lookup("FLEET_PREMIUM.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> FleetPremiumRater::validate(const FleetPremiumInput& in) const {
    std::vector<std::string> problems;
    if (in.premium_no.empty()) problems.emplace_back("premium no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    return problems;
}

double FleetPremiumRater::rateSurcharge(const FleetPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_PREMIUM.SURCHARGE", 1.25);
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

double FleetPremiumRater::rateSurchargeForPeril(const FleetPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_PREMIUM.SURCHARGEFORPERIL", 1.00);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetPremiumRater::rateDiscount(const FleetPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_PREMIUM.DISCOUNT", 1.25);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetPremiumRater::rateCommissionForPeril(const FleetPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_PREMIUM.COMMISSIONFORPERIL", 0.95);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetPremiumRater::rateLoading(const FleetPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_PREMIUM.LOADING", 0.95);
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

}  // namespace qnm::pricing
