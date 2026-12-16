// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_hull_premium_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaHullPremiumRater::IberiaHullPremiumRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia hull premium");
    }
}

double IberiaHullPremiumRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaHullPremiumRater::baseRate(const IberiaHullPremiumInput& in) const {
    const double rate = lookup("IBERIA_HULL_PREMIUM.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> IberiaHullPremiumRater::validate(const IberiaHullPremiumInput& in) const {
    std::vector<std::string> problems;
    if (in.premium_no.empty()) problems.emplace_back("premium no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    return problems;
}

double IberiaHullPremiumRater::rateReserveByClass(const IberiaHullPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_PREMIUM.RESERVEBYCLASS", 0.95);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullPremiumRater::rateExcess(const IberiaHullPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_PREMIUM.EXCESS", 1.00);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullPremiumRater::rateCommissionByRoute(const IberiaHullPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_PREMIUM.COMMISSIONBYROUTE", 1.25);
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

double IberiaHullPremiumRater::rateCommissionByClass(const IberiaHullPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_PREMIUM.COMMISSIONBYCLASS", 1.00);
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

double IberiaHullPremiumRater::rateSurchargeByRoute(const IberiaHullPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_PREMIUM.SURCHARGEBYROUTE", 1.25);
    if (in.rate_pct > 1000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullPremiumRater::rateBrokerageByClass(const IberiaHullPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_PREMIUM.BROKERAGEBYCLASS", 0.95);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
