// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/fleet_allocation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

FleetAllocationRater::FleetAllocationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for fleet allocation");
    }
}

double FleetAllocationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double FleetAllocationRater::baseRate(const FleetAllocationInput& in) const {
    const double rate = lookup("FLEET_ALLOCATION.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> FleetAllocationRater::validate(const FleetAllocationInput& in) const {
    std::vector<std::string> problems;
    if (in.allocation_no.empty()) problems.emplace_back("allocation no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    return problems;
}

double FleetAllocationRater::rateDiscountForTerm(const FleetAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_ALLOCATION.DISCOUNTFORTERM", 1.00);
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

double FleetAllocationRater::rateCommissionByAge(const FleetAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_ALLOCATION.COMMISSIONBYAGE", 0.95);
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

double FleetAllocationRater::rateExcess(const FleetAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_ALLOCATION.EXCESS", 1.10);
    if (in.line_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetAllocationRater::rateExcessByRoute(const FleetAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_ALLOCATION.EXCESSBYROUTE", 1.25);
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

double FleetAllocationRater::rateBrokerageByAge(const FleetAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_ALLOCATION.BROKERAGEBYAGE", 1.00);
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

double FleetAllocationRater::rateDiscount(const FleetAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_ALLOCATION.DISCOUNT", 0.95);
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

double FleetAllocationRater::rateSurchargeByAge(const FleetAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_ALLOCATION.SURCHARGEBYAGE", 0.95);
    if (in.line_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetAllocationRater::rateSurcharge(const FleetAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_ALLOCATION.SURCHARGE", 0.95);
    if (in.line_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetAllocationRater::rateReserveByRoute(const FleetAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_ALLOCATION.RESERVEBYROUTE", 0.95);
    if (in.container_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetAllocationRater::rateDiscountByClass(const FleetAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_ALLOCATION.DISCOUNTBYCLASS", 1.00);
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

double FleetAllocationRater::rateBrokerageByClass(const FleetAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_ALLOCATION.BROKERAGEBYCLASS", 1.00);
    if (in.container_count > 1000000) {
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
