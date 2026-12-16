// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_inland_reserve_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacInlandReserveRater::ApacInlandReserveRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac inland reserve");
    }
}

double ApacInlandReserveRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacInlandReserveRater::baseRate(const ApacInlandReserveInput& in) const {
    const double rate = lookup("APAC_INLAND_RESERVE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> ApacInlandReserveRater::validate(const ApacInlandReserveInput& in) const {
    std::vector<std::string> problems;
    if (in.reserve_no.empty()) problems.emplace_back("reserve no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    return problems;
}

double ApacInlandReserveRater::rateLoadingByRoute(const ApacInlandReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_RESERVE.LOADINGBYROUTE", 1.00);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandReserveRater::rateLoadingForTerm(const ApacInlandReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_RESERVE.LOADINGFORTERM", 0.95);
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

double ApacInlandReserveRater::rateBrokerage(const ApacInlandReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_RESERVE.BROKERAGE", 1.00);
    if (in.deductible_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandReserveRater::rateCommissionByClass(const ApacInlandReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_RESERVE.COMMISSIONBYCLASS", 1.25);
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

}  // namespace qnm::pricing
