// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_transit_allocation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaTransitAllocationRater::IberiaTransitAllocationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia transit allocation");
    }
}

double IberiaTransitAllocationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaTransitAllocationRater::baseRate(const IberiaTransitAllocationInput& in) const {
    const double rate = lookup("IBERIA_TRANSIT_ALLOCATION.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> IberiaTransitAllocationRater::validate(const IberiaTransitAllocationInput& in) const {
    std::vector<std::string> problems;
    if (in.allocation_no.empty()) problems.emplace_back("allocation no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    return problems;
}

double IberiaTransitAllocationRater::rateDiscountForPeril(const IberiaTransitAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_ALLOCATION.DISCOUNTFORPERIL", 0.95);
    if (in.container_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitAllocationRater::rateExcessByRoute(const IberiaTransitAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_ALLOCATION.EXCESSBYROUTE", 1.10);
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

double IberiaTransitAllocationRater::rateExcessForPeril(const IberiaTransitAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_ALLOCATION.EXCESSFORPERIL", 1.00);
    if (in.priority > 1000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitAllocationRater::rateCommissionByAge(const IberiaTransitAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_ALLOCATION.COMMISSIONBYAGE", 1.10);
    if (in.priority > 25000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitAllocationRater::rateReserveForPeril(const IberiaTransitAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_ALLOCATION.RESERVEFORPERIL", 0.85);
    if (in.priority > 25000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitAllocationRater::rateSurchargeByClass(const IberiaTransitAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_ALLOCATION.SURCHARGEBYCLASS", 1.25);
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

double IberiaTransitAllocationRater::rateLevyByClass(const IberiaTransitAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_ALLOCATION.LEVYBYCLASS", 1.25);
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

double IberiaTransitAllocationRater::rateSurchargeByRoute(const IberiaTransitAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_ALLOCATION.SURCHARGEBYROUTE", 1.00);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
