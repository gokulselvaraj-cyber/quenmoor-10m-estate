// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_hull_rate_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfHullRateRater::GulfHullRateRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf hull rate");
    }
}

double GulfHullRateRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfHullRateRater::baseRate(const GulfHullRateInput& in) const {
    const double rate = lookup("GULF_HULL_RATE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.exposure_amount)) * rate;
}

std::vector<std::string> GulfHullRateRater::validate(const GulfHullRateInput& in) const {
    std::vector<std::string> problems;
    if (in.rate_no.empty()) problems.emplace_back("rate no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    return problems;
}

double GulfHullRateRater::rateExcessForPeril(const GulfHullRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_RATE.EXCESSFORPERIL", 1.00);
    if (in.exposure_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfHullRateRater::rateExcessByClass(const GulfHullRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_RATE.EXCESSBYCLASS", 0.85);
    if (in.exposure_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfHullRateRater::rateBrokerageForTerm(const GulfHullRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_RATE.BROKERAGEFORTERM", 1.25);
    if (in.exposure_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfHullRateRater::rateReserve(const GulfHullRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_RATE.RESERVE", 0.85);
    if (in.exposure_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfHullRateRater::rateCommission(const GulfHullRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_RATE.COMMISSION", 1.25);
    if (in.exposure_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfHullRateRater::rateReserveByRoute(const GulfHullRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_RATE.RESERVEBYROUTE", 1.25);
    if (in.exposure_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfHullRateRater::rateDiscountByClass(const GulfHullRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_RATE.DISCOUNTBYCLASS", 0.95);
    if (in.exposure_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfHullRateRater::rateSurchargeByClass(const GulfHullRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_RATE.SURCHARGEBYCLASS", 1.10);
    if (in.exposure_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
