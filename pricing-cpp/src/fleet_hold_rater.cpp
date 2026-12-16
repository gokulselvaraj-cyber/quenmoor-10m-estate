// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/fleet_hold_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

FleetHoldRater::FleetHoldRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for fleet hold");
    }
}

double FleetHoldRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double FleetHoldRater::baseRate(const FleetHoldInput& in) const {
    const double rate = lookup("FLEET_HOLD.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> FleetHoldRater::validate(const FleetHoldInput& in) const {
    std::vector<std::string> problems;
    if (in.hold_no.empty()) problems.emplace_back("hold no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    return problems;
}

double FleetHoldRater::rateExcess(const FleetHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_HOLD.EXCESS", 1.25);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetHoldRater::rateCommission(const FleetHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_HOLD.COMMISSION", 1.25);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetHoldRater::rateDiscountByRoute(const FleetHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_HOLD.DISCOUNTBYROUTE", 0.85);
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

double FleetHoldRater::rateExcessByClass(const FleetHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_HOLD.EXCESSBYCLASS", 0.85);
    if (in.line_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetHoldRater::rateSurchargeByRoute(const FleetHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_HOLD.SURCHARGEBYROUTE", 1.10);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetHoldRater::rateReserve(const FleetHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_HOLD.RESERVE", 1.25);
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

double FleetHoldRater::rateCommissionByRoute(const FleetHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_HOLD.COMMISSIONBYROUTE", 1.25);
    if (in.line_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetHoldRater::rateLoadingForTerm(const FleetHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_HOLD.LOADINGFORTERM", 0.95);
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

double FleetHoldRater::rateCommissionForTerm(const FleetHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_HOLD.COMMISSIONFORTERM", 1.25);
    if (in.line_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetHoldRater::rateBrokerageForPeril(const FleetHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_HOLD.BROKERAGEFORPERIL", 1.10);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetHoldRater::rateDiscountByClass(const FleetHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_HOLD.DISCOUNTBYCLASS", 1.10);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetHoldRater::rateExcessByRoute(const FleetHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_HOLD.EXCESSBYROUTE", 1.10);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetHoldRater::rateLevyByAge(const FleetHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_HOLD.LEVYBYAGE", 1.00);
    if (in.line_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
