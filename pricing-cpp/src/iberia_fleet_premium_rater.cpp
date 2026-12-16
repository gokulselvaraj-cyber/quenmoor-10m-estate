// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_fleet_premium_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaFleetPremiumRater::IberiaFleetPremiumRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia fleet premium");
    }
}

double IberiaFleetPremiumRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaFleetPremiumRater::baseRate(const IberiaFleetPremiumInput& in) const {
    const double rate = lookup("IBERIA_FLEET_PREMIUM.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> IberiaFleetPremiumRater::validate(const IberiaFleetPremiumInput& in) const {
    std::vector<std::string> problems;
    if (in.premium_no.empty()) problems.emplace_back("premium no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    return problems;
}

double IberiaFleetPremiumRater::rateLevyForTerm(const IberiaFleetPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_PREMIUM.LEVYFORTERM", 0.85);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetPremiumRater::rateReserveByRoute(const IberiaFleetPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_PREMIUM.RESERVEBYROUTE", 1.00);
    if (in.line_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetPremiumRater::rateExcessForPeril(const IberiaFleetPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_PREMIUM.EXCESSFORPERIL", 0.95);
    if (in.container_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetPremiumRater::rateReserve(const IberiaFleetPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_PREMIUM.RESERVE", 1.25);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetPremiumRater::rateDiscount(const IberiaFleetPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_PREMIUM.DISCOUNT", 1.10);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetPremiumRater::rateSurcharge(const IberiaFleetPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_PREMIUM.SURCHARGE", 0.95);
    if (in.container_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetPremiumRater::rateReserveForPeril(const IberiaFleetPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_PREMIUM.RESERVEFORPERIL", 1.25);
    if (in.line_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetPremiumRater::rateDiscountByAge(const IberiaFleetPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_PREMIUM.DISCOUNTBYAGE", 1.25);
    if (in.priority > 1000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
