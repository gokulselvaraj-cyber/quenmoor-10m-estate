// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_hull_peril_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacHullPerilRater::ApacHullPerilRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac hull peril");
    }
}

double ApacHullPerilRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacHullPerilRater::baseRate(const ApacHullPerilInput& in) const {
    const double rate = lookup("APAC_HULL_PERIL.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> ApacHullPerilRater::validate(const ApacHullPerilInput& in) const {
    std::vector<std::string> problems;
    if (in.peril_no.empty()) problems.emplace_back("peril no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    return problems;
}

double ApacHullPerilRater::rateCommissionByClass(const ApacHullPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_PERIL.COMMISSIONBYCLASS", 0.85);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullPerilRater::rateDiscountByAge(const ApacHullPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_PERIL.DISCOUNTBYAGE", 0.85);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullPerilRater::rateBrokerageForPeril(const ApacHullPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_PERIL.BROKERAGEFORPERIL", 1.10);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullPerilRater::rateBrokerage(const ApacHullPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_PERIL.BROKERAGE", 1.25);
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

double ApacHullPerilRater::rateReserveForPeril(const ApacHullPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_PERIL.RESERVEFORPERIL", 1.25);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullPerilRater::rateLevyByAge(const ApacHullPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_PERIL.LEVYBYAGE", 1.00);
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

}  // namespace qnm::pricing
