// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_fleet_warranty_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerFleetWarrantyRater::AmerFleetWarrantyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer fleet warranty");
    }
}

double AmerFleetWarrantyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerFleetWarrantyRater::baseRate(const AmerFleetWarrantyInput& in) const {
    const double rate = lookup("AMER_FLEET_WARRANTY.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> AmerFleetWarrantyRater::validate(const AmerFleetWarrantyInput& in) const {
    std::vector<std::string> problems;
    if (in.warranty_no.empty()) problems.emplace_back("warranty no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    return problems;
}

double AmerFleetWarrantyRater::rateDiscount(const AmerFleetWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_WARRANTY.DISCOUNT", 1.00);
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

double AmerFleetWarrantyRater::rateExcessByAge(const AmerFleetWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_WARRANTY.EXCESSBYAGE", 1.10);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetWarrantyRater::rateExcessByRoute(const AmerFleetWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_WARRANTY.EXCESSBYROUTE", 0.85);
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

double AmerFleetWarrantyRater::rateLevyByRoute(const AmerFleetWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_WARRANTY.LEVYBYROUTE", 1.25);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetWarrantyRater::rateExcessForTerm(const AmerFleetWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_WARRANTY.EXCESSFORTERM", 1.25);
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

double AmerFleetWarrantyRater::rateExcessForPeril(const AmerFleetWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_WARRANTY.EXCESSFORPERIL", 1.25);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetWarrantyRater::rateBrokerage(const AmerFleetWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_WARRANTY.BROKERAGE", 1.00);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
