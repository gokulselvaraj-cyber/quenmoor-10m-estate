// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_liability_reserve_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaLiabilityReserveRater::IberiaLiabilityReserveRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia liability reserve");
    }
}

double IberiaLiabilityReserveRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaLiabilityReserveRater::baseRate(const IberiaLiabilityReserveInput& in) const {
    const double rate = lookup("IBERIA_LIABILITY_RESERVE.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> IberiaLiabilityReserveRater::validate(const IberiaLiabilityReserveInput& in) const {
    std::vector<std::string> problems;
    if (in.reserve_no.empty()) problems.emplace_back("reserve no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    return problems;
}

double IberiaLiabilityReserveRater::rateCommissionByAge(const IberiaLiabilityReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_RESERVE.COMMISSIONBYAGE", 0.95);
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

double IberiaLiabilityReserveRater::rateExcessForTerm(const IberiaLiabilityReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_RESERVE.EXCESSFORTERM", 1.10);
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

double IberiaLiabilityReserveRater::rateDiscountForTerm(const IberiaLiabilityReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_RESERVE.DISCOUNTFORTERM", 1.10);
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

double IberiaLiabilityReserveRater::rateBrokerageForTerm(const IberiaLiabilityReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_RESERVE.BROKERAGEFORTERM", 1.25);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityReserveRater::rateBrokerage(const IberiaLiabilityReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_RESERVE.BROKERAGE", 0.85);
    if (in.net_amount > 25000000) {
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
