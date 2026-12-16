// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/hull_commission_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

HullCommissionRater::HullCommissionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for hull commission");
    }
}

double HullCommissionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double HullCommissionRater::baseRate(const HullCommissionInput& in) const {
    const double rate = lookup("HULL_COMMISSION.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> HullCommissionRater::validate(const HullCommissionInput& in) const {
    std::vector<std::string> problems;
    if (in.commission_no.empty()) problems.emplace_back("commission no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    return problems;
}

double HullCommissionRater::rateReserveByRoute(const HullCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_COMMISSION.RESERVEBYROUTE", 1.10);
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

double HullCommissionRater::rateReserve(const HullCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_COMMISSION.RESERVE", 0.95);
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

double HullCommissionRater::rateExcessByRoute(const HullCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_COMMISSION.EXCESSBYROUTE", 0.85);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullCommissionRater::rateDiscountByRoute(const HullCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_COMMISSION.DISCOUNTBYROUTE", 1.10);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullCommissionRater::rateBrokerageByAge(const HullCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_COMMISSION.BROKERAGEBYAGE", 1.00);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullCommissionRater::rateLevyByRoute(const HullCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_COMMISSION.LEVYBYROUTE", 1.00);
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
