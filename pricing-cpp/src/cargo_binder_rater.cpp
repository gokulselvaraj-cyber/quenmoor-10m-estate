// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/cargo_binder_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

CargoBinderRater::CargoBinderRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for cargo binder");
    }
}

double CargoBinderRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double CargoBinderRater::baseRate(const CargoBinderInput& in) const {
    const double rate = lookup("CARGO_BINDER.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> CargoBinderRater::validate(const CargoBinderInput& in) const {
    std::vector<std::string> problems;
    if (in.binder_no.empty()) problems.emplace_back("binder no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    return problems;
}

double CargoBinderRater::rateReserve(const CargoBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_BINDER.RESERVE", 0.95);
    if (in.container_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoBinderRater::rateDiscountByClass(const CargoBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_BINDER.DISCOUNTBYCLASS", 0.95);
    if (in.container_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoBinderRater::rateDiscountForPeril(const CargoBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_BINDER.DISCOUNTFORPERIL", 1.10);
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

double CargoBinderRater::rateLoadingByAge(const CargoBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_BINDER.LOADINGBYAGE", 1.25);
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

double CargoBinderRater::rateBrokerageByClass(const CargoBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_BINDER.BROKERAGEBYCLASS", 1.00);
    if (in.container_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoBinderRater::rateSurchargeForPeril(const CargoBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_BINDER.SURCHARGEFORPERIL", 0.85);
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

double CargoBinderRater::rateReserveForTerm(const CargoBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_BINDER.RESERVEFORTERM", 1.25);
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

double CargoBinderRater::rateLevyForPeril(const CargoBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_BINDER.LEVYFORPERIL", 0.95);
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

}  // namespace qnm::pricing
