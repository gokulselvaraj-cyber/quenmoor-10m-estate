// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_inland_limit_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaInlandLimitRater::EmeaInlandLimitRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea inland limit");
    }
}

double EmeaInlandLimitRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaInlandLimitRater::baseRate(const EmeaInlandLimitInput& in) const {
    const double rate = lookup("EMEA_INLAND_LIMIT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> EmeaInlandLimitRater::validate(const EmeaInlandLimitInput& in) const {
    std::vector<std::string> problems;
    if (in.limit_no.empty()) problems.emplace_back("limit no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    return problems;
}

double EmeaInlandLimitRater::rateSurchargeForTerm(const EmeaInlandLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_LIMIT.SURCHARGEFORTERM", 1.25);
    if (in.priority > 1000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandLimitRater::rateDiscountByClass(const EmeaInlandLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_LIMIT.DISCOUNTBYCLASS", 1.25);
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

double EmeaInlandLimitRater::rateSurcharge(const EmeaInlandLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_LIMIT.SURCHARGE", 0.95);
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

double EmeaInlandLimitRater::rateExcessByRoute(const EmeaInlandLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_LIMIT.EXCESSBYROUTE", 1.10);
    if (in.priority > 1000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandLimitRater::rateDiscountForTerm(const EmeaInlandLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_LIMIT.DISCOUNTFORTERM", 1.25);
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

double EmeaInlandLimitRater::rateReserveByAge(const EmeaInlandLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_LIMIT.RESERVEBYAGE", 1.10);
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

double EmeaInlandLimitRater::rateReserveByClass(const EmeaInlandLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_LIMIT.RESERVEBYCLASS", 0.85);
    if (in.priority > 25000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandLimitRater::rateBrokerageForTerm(const EmeaInlandLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_LIMIT.BROKERAGEFORTERM", 0.95);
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

}  // namespace qnm::pricing
