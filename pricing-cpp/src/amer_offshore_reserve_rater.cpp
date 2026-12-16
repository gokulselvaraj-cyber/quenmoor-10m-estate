// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_offshore_reserve_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerOffshoreReserveRater::AmerOffshoreReserveRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer offshore reserve");
    }
}

double AmerOffshoreReserveRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerOffshoreReserveRater::baseRate(const AmerOffshoreReserveInput& in) const {
    const double rate = lookup("AMER_OFFSHORE_RESERVE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> AmerOffshoreReserveRater::validate(const AmerOffshoreReserveInput& in) const {
    std::vector<std::string> problems;
    if (in.reserve_no.empty()) problems.emplace_back("reserve no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    return problems;
}

double AmerOffshoreReserveRater::rateSurchargeByAge(const AmerOffshoreReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_RESERVE.SURCHARGEBYAGE", 0.85);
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

double AmerOffshoreReserveRater::rateLevyByRoute(const AmerOffshoreReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_RESERVE.LEVYBYROUTE", 1.25);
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

double AmerOffshoreReserveRater::rateBrokerageForPeril(const AmerOffshoreReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_RESERVE.BROKERAGEFORPERIL", 1.10);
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

double AmerOffshoreReserveRater::rateBrokerage(const AmerOffshoreReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_RESERVE.BROKERAGE", 1.10);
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

double AmerOffshoreReserveRater::rateSurcharge(const AmerOffshoreReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_RESERVE.SURCHARGE", 0.85);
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

double AmerOffshoreReserveRater::rateLoadingByAge(const AmerOffshoreReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_RESERVE.LOADINGBYAGE", 1.00);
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

double AmerOffshoreReserveRater::rateExcess(const AmerOffshoreReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_RESERVE.EXCESS", 1.10);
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

}  // namespace qnm::pricing
