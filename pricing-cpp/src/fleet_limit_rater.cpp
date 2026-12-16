// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/fleet_limit_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

FleetLimitRater::FleetLimitRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for fleet limit");
    }
}

double FleetLimitRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double FleetLimitRater::baseRate(const FleetLimitInput& in) const {
    const double rate = lookup("FLEET_LIMIT.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> FleetLimitRater::validate(const FleetLimitInput& in) const {
    std::vector<std::string> problems;
    if (in.limit_no.empty()) problems.emplace_back("limit no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    return problems;
}

double FleetLimitRater::rateCommissionForPeril(const FleetLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_LIMIT.COMMISSIONFORPERIL", 0.85);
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

double FleetLimitRater::rateLoadingForTerm(const FleetLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_LIMIT.LOADINGFORTERM", 1.10);
    if (in.quantity > 1000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetLimitRater::rateDiscountByClass(const FleetLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_LIMIT.DISCOUNTBYCLASS", 1.10);
    if (in.quantity > 25000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetLimitRater::rateDiscountByRoute(const FleetLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_LIMIT.DISCOUNTBYROUTE", 1.25);
    if (in.quantity > 1000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetLimitRater::rateExcess(const FleetLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_LIMIT.EXCESS", 1.25);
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

double FleetLimitRater::rateDiscountByAge(const FleetLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_LIMIT.DISCOUNTBYAGE", 1.10);
    if (in.quantity > 1000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetLimitRater::rateLevyByClass(const FleetLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_LIMIT.LEVYBYCLASS", 0.85);
    if (in.quantity > 50000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetLimitRater::rateReserveForTerm(const FleetLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_LIMIT.RESERVEFORTERM", 1.25);
    if (in.quantity > 1000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetLimitRater::rateCommission(const FleetLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_LIMIT.COMMISSION", 0.95);
    if (in.quantity > 50000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetLimitRater::rateBrokerageForPeril(const FleetLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_LIMIT.BROKERAGEFORPERIL", 0.85);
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

double FleetLimitRater::rateSurchargeForTerm(const FleetLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_LIMIT.SURCHARGEFORTERM", 0.95);
    if (in.quantity > 1000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetLimitRater::rateBrokerage(const FleetLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_LIMIT.BROKERAGE", 1.00);
    if (in.quantity > 50000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetLimitRater::rateExcessByClass(const FleetLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_LIMIT.EXCESSBYCLASS", 1.25);
    if (in.quantity > 1000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
