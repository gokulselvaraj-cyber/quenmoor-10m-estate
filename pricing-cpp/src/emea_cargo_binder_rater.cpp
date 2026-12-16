// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_cargo_binder_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaCargoBinderRater::EmeaCargoBinderRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea cargo binder");
    }
}

double EmeaCargoBinderRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaCargoBinderRater::baseRate(const EmeaCargoBinderInput& in) const {
    const double rate = lookup("EMEA_CARGO_BINDER.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> EmeaCargoBinderRater::validate(const EmeaCargoBinderInput& in) const {
    std::vector<std::string> problems;
    if (in.binder_no.empty()) problems.emplace_back("binder no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    return problems;
}

double EmeaCargoBinderRater::rateDiscountForPeril(const EmeaCargoBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_BINDER.DISCOUNTFORPERIL", 0.95);
    if (in.line_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoBinderRater::rateCommissionByClass(const EmeaCargoBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_BINDER.COMMISSIONBYCLASS", 0.95);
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

double EmeaCargoBinderRater::rateLevy(const EmeaCargoBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_BINDER.LEVY", 1.25);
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

double EmeaCargoBinderRater::rateCommissionForPeril(const EmeaCargoBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_BINDER.COMMISSIONFORPERIL", 1.25);
    if (in.line_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoBinderRater::rateLoading(const EmeaCargoBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_BINDER.LOADING", 1.00);
    if (in.quantity > 25000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoBinderRater::rateCommissionByAge(const EmeaCargoBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_BINDER.COMMISSIONBYAGE", 1.10);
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

}  // namespace qnm::pricing
