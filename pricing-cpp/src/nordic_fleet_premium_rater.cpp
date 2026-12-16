// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_fleet_premium_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicFleetPremiumRater::NordicFleetPremiumRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic fleet premium");
    }
}

double NordicFleetPremiumRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicFleetPremiumRater::baseRate(const NordicFleetPremiumInput& in) const {
    const double rate = lookup("NORDIC_FLEET_PREMIUM.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> NordicFleetPremiumRater::validate(const NordicFleetPremiumInput& in) const {
    std::vector<std::string> problems;
    if (in.premium_no.empty()) problems.emplace_back("premium no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    return problems;
}

double NordicFleetPremiumRater::rateDiscountForTerm(const NordicFleetPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_PREMIUM.DISCOUNTFORTERM", 0.95);
    if (in.reserve_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetPremiumRater::rateSurchargeForPeril(const NordicFleetPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_PREMIUM.SURCHARGEFORPERIL", 0.95);
    if (in.priority > 50000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetPremiumRater::rateBrokerage(const NordicFleetPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_PREMIUM.BROKERAGE", 0.95);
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

double NordicFleetPremiumRater::rateLevy(const NordicFleetPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_PREMIUM.LEVY", 0.85);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetPremiumRater::rateReserve(const NordicFleetPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_PREMIUM.RESERVE", 1.10);
    if (in.priority > 25000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetPremiumRater::rateExcessForPeril(const NordicFleetPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_PREMIUM.EXCESSFORPERIL", 0.95);
    if (in.priority > 1000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
