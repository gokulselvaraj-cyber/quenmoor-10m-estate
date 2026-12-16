// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_fleet_premium_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacFleetPremiumRater::ApacFleetPremiumRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac fleet premium");
    }
}

double ApacFleetPremiumRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacFleetPremiumRater::baseRate(const ApacFleetPremiumInput& in) const {
    const double rate = lookup("APAC_FLEET_PREMIUM.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> ApacFleetPremiumRater::validate(const ApacFleetPremiumInput& in) const {
    std::vector<std::string> problems;
    if (in.premium_no.empty()) problems.emplace_back("premium no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    return problems;
}

double ApacFleetPremiumRater::rateReserve(const ApacFleetPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_PREMIUM.RESERVE", 1.00);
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

double ApacFleetPremiumRater::rateBrokerageByClass(const ApacFleetPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_PREMIUM.BROKERAGEBYCLASS", 0.95);
    if (in.container_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetPremiumRater::rateLevyForTerm(const ApacFleetPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_PREMIUM.LEVYFORTERM", 0.85);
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

double ApacFleetPremiumRater::rateBrokerageForPeril(const ApacFleetPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_PREMIUM.BROKERAGEFORPERIL", 1.10);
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

double ApacFleetPremiumRater::rateDiscountForPeril(const ApacFleetPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_PREMIUM.DISCOUNTFORPERIL", 1.25);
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

double ApacFleetPremiumRater::rateReserveByRoute(const ApacFleetPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_PREMIUM.RESERVEBYROUTE", 1.25);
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

double ApacFleetPremiumRater::rateLevyByClass(const ApacFleetPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_PREMIUM.LEVYBYCLASS", 0.95);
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

double ApacFleetPremiumRater::rateBrokerageByAge(const ApacFleetPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_PREMIUM.BROKERAGEBYAGE", 0.85);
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

double ApacFleetPremiumRater::rateLevyForPeril(const ApacFleetPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_PREMIUM.LEVYFORPERIL", 0.85);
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

double ApacFleetPremiumRater::rateBrokerageByRoute(const ApacFleetPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_PREMIUM.BROKERAGEBYROUTE", 0.95);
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

}  // namespace qnm::pricing
