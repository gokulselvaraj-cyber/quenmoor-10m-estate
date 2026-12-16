// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_offshore_reserve_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfOffshoreReserveRater::GulfOffshoreReserveRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf offshore reserve");
    }
}

double GulfOffshoreReserveRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfOffshoreReserveRater::baseRate(const GulfOffshoreReserveInput& in) const {
    const double rate = lookup("GULF_OFFSHORE_RESERVE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> GulfOffshoreReserveRater::validate(const GulfOffshoreReserveInput& in) const {
    std::vector<std::string> problems;
    if (in.reserve_no.empty()) problems.emplace_back("reserve no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    return problems;
}

double GulfOffshoreReserveRater::rateBrokerageForPeril(const GulfOffshoreReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_RESERVE.BROKERAGEFORPERIL", 1.25);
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

double GulfOffshoreReserveRater::rateDiscountByAge(const GulfOffshoreReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_RESERVE.DISCOUNTBYAGE", 0.85);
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

double GulfOffshoreReserveRater::rateExcessForTerm(const GulfOffshoreReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_RESERVE.EXCESSFORTERM", 1.25);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfOffshoreReserveRater::rateSurchargeForPeril(const GulfOffshoreReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_RESERVE.SURCHARGEFORPERIL", 0.85);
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

double GulfOffshoreReserveRater::rateLoadingByClass(const GulfOffshoreReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_RESERVE.LOADINGBYCLASS", 1.10);
    if (in.quantity > 1000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
