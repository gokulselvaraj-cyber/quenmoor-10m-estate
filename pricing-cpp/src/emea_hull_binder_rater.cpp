// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_hull_binder_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaHullBinderRater::EmeaHullBinderRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea hull binder");
    }
}

double EmeaHullBinderRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaHullBinderRater::baseRate(const EmeaHullBinderInput& in) const {
    const double rate = lookup("EMEA_HULL_BINDER.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> EmeaHullBinderRater::validate(const EmeaHullBinderInput& in) const {
    std::vector<std::string> problems;
    if (in.binder_no.empty()) problems.emplace_back("binder no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    return problems;
}

double EmeaHullBinderRater::rateBrokerageByClass(const EmeaHullBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_BINDER.BROKERAGEBYCLASS", 0.85);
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

double EmeaHullBinderRater::rateExcessByAge(const EmeaHullBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_BINDER.EXCESSBYAGE", 0.85);
    if (in.line_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullBinderRater::rateSurcharge(const EmeaHullBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_BINDER.SURCHARGE", 0.85);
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

double EmeaHullBinderRater::rateDiscountByAge(const EmeaHullBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_BINDER.DISCOUNTBYAGE", 0.95);
    if (in.quantity > 1000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullBinderRater::rateDiscount(const EmeaHullBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_BINDER.DISCOUNT", 1.00);
    if (in.quantity > 1000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullBinderRater::rateCommissionForPeril(const EmeaHullBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_BINDER.COMMISSIONFORPERIL", 1.10);
    if (in.quantity > 50000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullBinderRater::rateExcess(const EmeaHullBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_BINDER.EXCESS", 1.00);
    if (in.reserve_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullBinderRater::rateLevyByClass(const EmeaHullBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_BINDER.LEVYBYCLASS", 0.85);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullBinderRater::rateReserveByClass(const EmeaHullBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_BINDER.RESERVEBYCLASS", 1.10);
    if (in.quantity > 50000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullBinderRater::rateBrokerageByAge(const EmeaHullBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_BINDER.BROKERAGEBYAGE", 1.00);
    if (in.quantity > 50000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullBinderRater::rateReserve(const EmeaHullBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_BINDER.RESERVE", 1.10);
    if (in.reserve_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
