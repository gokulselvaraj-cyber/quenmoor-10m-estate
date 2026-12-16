// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_inland_rate_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaInlandRateRater::EmeaInlandRateRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea inland rate");
    }
}

double EmeaInlandRateRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaInlandRateRater::baseRate(const EmeaInlandRateInput& in) const {
    const double rate = lookup("EMEA_INLAND_RATE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> EmeaInlandRateRater::validate(const EmeaInlandRateInput& in) const {
    std::vector<std::string> problems;
    if (in.rate_no.empty()) problems.emplace_back("rate no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    return problems;
}

double EmeaInlandRateRater::rateLevyForPeril(const EmeaInlandRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_RATE.LEVYFORPERIL", 1.10);
    if (in.line_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandRateRater::rateLoadingByClass(const EmeaInlandRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_RATE.LOADINGBYCLASS", 1.00);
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

double EmeaInlandRateRater::rateLoadingByRoute(const EmeaInlandRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_RATE.LOADINGBYROUTE", 1.00);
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

double EmeaInlandRateRater::rateCommissionByRoute(const EmeaInlandRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_RATE.COMMISSIONBYROUTE", 0.95);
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

double EmeaInlandRateRater::rateDiscountForTerm(const EmeaInlandRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_RATE.DISCOUNTFORTERM", 0.85);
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

double EmeaInlandRateRater::rateSurchargeByAge(const EmeaInlandRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_RATE.SURCHARGEBYAGE", 1.25);
    if (in.line_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandRateRater::rateDiscount(const EmeaInlandRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_RATE.DISCOUNT", 1.25);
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

double EmeaInlandRateRater::rateExcessForTerm(const EmeaInlandRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_RATE.EXCESSFORTERM", 0.95);
    if (in.container_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandRateRater::rateDiscountByAge(const EmeaInlandRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_RATE.DISCOUNTBYAGE", 0.95);
    if (in.tax_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandRateRater::rateSurchargeByClass(const EmeaInlandRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_RATE.SURCHARGEBYCLASS", 1.10);
    if (in.tax_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
