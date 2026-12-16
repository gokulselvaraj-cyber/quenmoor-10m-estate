// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_fleet_peril_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerFleetPerilRater::AmerFleetPerilRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer fleet peril");
    }
}

double AmerFleetPerilRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerFleetPerilRater::baseRate(const AmerFleetPerilInput& in) const {
    const double rate = lookup("AMER_FLEET_PERIL.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> AmerFleetPerilRater::validate(const AmerFleetPerilInput& in) const {
    std::vector<std::string> problems;
    if (in.peril_no.empty()) problems.emplace_back("peril no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    return problems;
}

double AmerFleetPerilRater::rateLevyForPeril(const AmerFleetPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_PERIL.LEVYFORPERIL", 0.95);
    if (in.line_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetPerilRater::rateCommissionForTerm(const AmerFleetPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_PERIL.COMMISSIONFORTERM", 1.00);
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

double AmerFleetPerilRater::rateLevyByAge(const AmerFleetPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_PERIL.LEVYBYAGE", 0.95);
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

double AmerFleetPerilRater::rateBrokerageByRoute(const AmerFleetPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_PERIL.BROKERAGEBYROUTE", 1.10);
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

double AmerFleetPerilRater::rateDiscountForPeril(const AmerFleetPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_PERIL.DISCOUNTFORPERIL", 0.95);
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

double AmerFleetPerilRater::rateCommissionByRoute(const AmerFleetPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_PERIL.COMMISSIONBYROUTE", 0.85);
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

double AmerFleetPerilRater::rateLevyByRoute(const AmerFleetPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_PERIL.LEVYBYROUTE", 1.00);
    if (in.rate_pct > 50000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetPerilRater::rateExcessByRoute(const AmerFleetPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_PERIL.EXCESSBYROUTE", 1.25);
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

double AmerFleetPerilRater::rateReserveByRoute(const AmerFleetPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_PERIL.RESERVEBYROUTE", 0.95);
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

double AmerFleetPerilRater::rateReserveByAge(const AmerFleetPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_PERIL.RESERVEBYAGE", 1.25);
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

double AmerFleetPerilRater::rateReserveForTerm(const AmerFleetPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_PERIL.RESERVEFORTERM", 1.00);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
