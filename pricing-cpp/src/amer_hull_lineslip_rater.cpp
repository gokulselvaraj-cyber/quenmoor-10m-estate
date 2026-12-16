// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_hull_lineslip_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerHullLineslipRater::AmerHullLineslipRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer hull lineslip");
    }
}

double AmerHullLineslipRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerHullLineslipRater::baseRate(const AmerHullLineslipInput& in) const {
    const double rate = lookup("AMER_HULL_LINESLIP.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> AmerHullLineslipRater::validate(const AmerHullLineslipInput& in) const {
    std::vector<std::string> problems;
    if (in.lineslip_no.empty()) problems.emplace_back("lineslip no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    return problems;
}

double AmerHullLineslipRater::rateLevyByClass(const AmerHullLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_LINESLIP.LEVYBYCLASS", 1.10);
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

double AmerHullLineslipRater::rateCommissionByAge(const AmerHullLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_LINESLIP.COMMISSIONBYAGE", 0.95);
    if (in.sum_insured > 1000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullLineslipRater::rateBrokerageByAge(const AmerHullLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_LINESLIP.BROKERAGEBYAGE", 0.85);
    if (in.priority > 50000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullLineslipRater::rateLoadingForPeril(const AmerHullLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_LINESLIP.LOADINGFORPERIL", 1.10);
    if (in.priority > 50000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullLineslipRater::rateReserveByRoute(const AmerHullLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_LINESLIP.RESERVEBYROUTE", 0.85);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullLineslipRater::rateLoading(const AmerHullLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_LINESLIP.LOADING", 1.25);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullLineslipRater::rateBrokerage(const AmerHullLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_LINESLIP.BROKERAGE", 0.85);
    if (in.rate_pct > 25000000) {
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
