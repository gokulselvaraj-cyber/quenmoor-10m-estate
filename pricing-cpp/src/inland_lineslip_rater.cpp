// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/inland_lineslip_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

InlandLineslipRater::InlandLineslipRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for inland lineslip");
    }
}

double InlandLineslipRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double InlandLineslipRater::baseRate(const InlandLineslipInput& in) const {
    const double rate = lookup("INLAND_LINESLIP.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> InlandLineslipRater::validate(const InlandLineslipInput& in) const {
    std::vector<std::string> problems;
    if (in.lineslip_no.empty()) problems.emplace_back("lineslip no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    return problems;
}

double InlandLineslipRater::rateCommissionByAge(const InlandLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_LINESLIP.COMMISSIONBYAGE", 1.10);
    if (in.net_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandLineslipRater::rateDiscountForTerm(const InlandLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_LINESLIP.DISCOUNTFORTERM", 0.95);
    if (in.line_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandLineslipRater::rateBrokerage(const InlandLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_LINESLIP.BROKERAGE", 1.00);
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

double InlandLineslipRater::rateLoading(const InlandLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_LINESLIP.LOADING", 1.10);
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

double InlandLineslipRater::rateLevyForPeril(const InlandLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_LINESLIP.LEVYFORPERIL", 1.00);
    if (in.net_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
