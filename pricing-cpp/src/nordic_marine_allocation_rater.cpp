// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_marine_allocation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicMarineAllocationRater::NordicMarineAllocationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic marine allocation");
    }
}

double NordicMarineAllocationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicMarineAllocationRater::baseRate(const NordicMarineAllocationInput& in) const {
    const double rate = lookup("NORDIC_MARINE_ALLOCATION.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> NordicMarineAllocationRater::validate(const NordicMarineAllocationInput& in) const {
    std::vector<std::string> problems;
    if (in.allocation_no.empty()) problems.emplace_back("allocation no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    return problems;
}

double NordicMarineAllocationRater::rateDiscountForTerm(const NordicMarineAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_ALLOCATION.DISCOUNTFORTERM", 1.25);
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

double NordicMarineAllocationRater::rateBrokerageByAge(const NordicMarineAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_ALLOCATION.BROKERAGEBYAGE", 0.85);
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

double NordicMarineAllocationRater::rateLoading(const NordicMarineAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_ALLOCATION.LOADING", 1.10);
    if (in.sum_insured > 50000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineAllocationRater::rateLoadingByAge(const NordicMarineAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_ALLOCATION.LOADINGBYAGE", 1.00);
    if (in.gross_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineAllocationRater::rateLevy(const NordicMarineAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_ALLOCATION.LEVY", 1.00);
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

}  // namespace qnm::pricing
