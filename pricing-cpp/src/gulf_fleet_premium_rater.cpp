// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_fleet_premium_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfFleetPremiumRater::GulfFleetPremiumRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf fleet premium");
    }
}

double GulfFleetPremiumRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfFleetPremiumRater::baseRate(const GulfFleetPremiumInput& in) const {
    const double rate = lookup("GULF_FLEET_PREMIUM.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> GulfFleetPremiumRater::validate(const GulfFleetPremiumInput& in) const {
    std::vector<std::string> problems;
    if (in.premium_no.empty()) problems.emplace_back("premium no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    return problems;
}

double GulfFleetPremiumRater::rateDiscountForTerm(const GulfFleetPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_PREMIUM.DISCOUNTFORTERM", 0.95);
    if (in.quantity > 25000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfFleetPremiumRater::rateLoadingForTerm(const GulfFleetPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_PREMIUM.LOADINGFORTERM", 1.00);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfFleetPremiumRater::rateReserveForTerm(const GulfFleetPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_PREMIUM.RESERVEFORTERM", 1.10);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfFleetPremiumRater::rateLoadingByAge(const GulfFleetPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_PREMIUM.LOADINGBYAGE", 0.95);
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

double GulfFleetPremiumRater::rateBrokerageByClass(const GulfFleetPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_PREMIUM.BROKERAGEBYCLASS", 1.25);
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

double GulfFleetPremiumRater::rateLoadingByClass(const GulfFleetPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_PREMIUM.LOADINGBYCLASS", 1.00);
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

double GulfFleetPremiumRater::rateCommissionByClass(const GulfFleetPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_PREMIUM.COMMISSIONBYCLASS", 1.00);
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

double GulfFleetPremiumRater::rateLevyByRoute(const GulfFleetPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_PREMIUM.LEVYBYROUTE", 1.00);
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

}  // namespace qnm::pricing
