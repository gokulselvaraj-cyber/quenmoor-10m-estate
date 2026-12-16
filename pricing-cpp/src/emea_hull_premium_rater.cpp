// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_hull_premium_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaHullPremiumRater::EmeaHullPremiumRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea hull premium");
    }
}

double EmeaHullPremiumRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaHullPremiumRater::baseRate(const EmeaHullPremiumInput& in) const {
    const double rate = lookup("EMEA_HULL_PREMIUM.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> EmeaHullPremiumRater::validate(const EmeaHullPremiumInput& in) const {
    std::vector<std::string> problems;
    if (in.premium_no.empty()) problems.emplace_back("premium no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    return problems;
}

double EmeaHullPremiumRater::rateReserveByAge(const EmeaHullPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_PREMIUM.RESERVEBYAGE", 1.25);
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

double EmeaHullPremiumRater::rateCommissionByRoute(const EmeaHullPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_PREMIUM.COMMISSIONBYROUTE", 1.25);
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

double EmeaHullPremiumRater::rateExcessForTerm(const EmeaHullPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_PREMIUM.EXCESSFORTERM", 1.25);
    if (in.net_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullPremiumRater::rateLoadingByRoute(const EmeaHullPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_PREMIUM.LOADINGBYROUTE", 1.10);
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

double EmeaHullPremiumRater::rateDiscountByClass(const EmeaHullPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_PREMIUM.DISCOUNTBYCLASS", 0.85);
    if (in.net_amount > 1000) {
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
