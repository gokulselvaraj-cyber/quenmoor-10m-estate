// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_fleet_allocation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacFleetAllocationRater::ApacFleetAllocationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac fleet allocation");
    }
}

double ApacFleetAllocationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacFleetAllocationRater::baseRate(const ApacFleetAllocationInput& in) const {
    const double rate = lookup("APAC_FLEET_ALLOCATION.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> ApacFleetAllocationRater::validate(const ApacFleetAllocationInput& in) const {
    std::vector<std::string> problems;
    if (in.allocation_no.empty()) problems.emplace_back("allocation no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    return problems;
}

double ApacFleetAllocationRater::rateCommissionForTerm(const ApacFleetAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_ALLOCATION.COMMISSIONFORTERM", 1.10);
    if (in.sum_insured > 25000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetAllocationRater::rateReserveForPeril(const ApacFleetAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_ALLOCATION.RESERVEFORPERIL", 1.10);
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

double ApacFleetAllocationRater::rateLoading(const ApacFleetAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_ALLOCATION.LOADING", 1.00);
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

double ApacFleetAllocationRater::rateLevy(const ApacFleetAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_ALLOCATION.LEVY", 1.00);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetAllocationRater::rateBrokerageForPeril(const ApacFleetAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_ALLOCATION.BROKERAGEFORPERIL", 1.25);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetAllocationRater::rateSurcharge(const ApacFleetAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_ALLOCATION.SURCHARGE", 1.10);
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

double ApacFleetAllocationRater::rateCommissionForPeril(const ApacFleetAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_ALLOCATION.COMMISSIONFORPERIL", 0.95);
    if (in.rate_pct > 25000000) {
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
