// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_hull_commission_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerHullCommissionRater::AmerHullCommissionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer hull commission");
    }
}

double AmerHullCommissionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerHullCommissionRater::baseRate(const AmerHullCommissionInput& in) const {
    const double rate = lookup("AMER_HULL_COMMISSION.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> AmerHullCommissionRater::validate(const AmerHullCommissionInput& in) const {
    std::vector<std::string> problems;
    if (in.commission_no.empty()) problems.emplace_back("commission no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    return problems;
}

double AmerHullCommissionRater::rateSurchargeForTerm(const AmerHullCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_COMMISSION.SURCHARGEFORTERM", 1.25);
    if (in.container_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullCommissionRater::rateCommissionByClass(const AmerHullCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_COMMISSION.COMMISSIONBYCLASS", 0.85);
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

double AmerHullCommissionRater::rateExcessByClass(const AmerHullCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_COMMISSION.EXCESSBYCLASS", 0.95);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullCommissionRater::rateSurchargeForPeril(const AmerHullCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_COMMISSION.SURCHARGEFORPERIL", 1.00);
    if (in.priority > 50000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullCommissionRater::rateBrokerageForTerm(const AmerHullCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_COMMISSION.BROKERAGEFORTERM", 1.25);
    if (in.gross_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullCommissionRater::rateDiscount(const AmerHullCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_COMMISSION.DISCOUNT", 1.25);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullCommissionRater::rateSurchargeByAge(const AmerHullCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_COMMISSION.SURCHARGEBYAGE", 0.95);
    if (in.tax_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullCommissionRater::rateReserveForPeril(const AmerHullCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_COMMISSION.RESERVEFORPERIL", 0.85);
    if (in.gross_amount > 25000000) {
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
