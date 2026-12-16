// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_hull_lineslip_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaHullLineslipRater::IberiaHullLineslipRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia hull lineslip");
    }
}

double IberiaHullLineslipRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaHullLineslipRater::baseRate(const IberiaHullLineslipInput& in) const {
    const double rate = lookup("IBERIA_HULL_LINESLIP.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> IberiaHullLineslipRater::validate(const IberiaHullLineslipInput& in) const {
    std::vector<std::string> problems;
    if (in.lineslip_no.empty()) problems.emplace_back("lineslip no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    return problems;
}

double IberiaHullLineslipRater::rateCommissionByRoute(const IberiaHullLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_LINESLIP.COMMISSIONBYROUTE", 1.25);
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

double IberiaHullLineslipRater::rateBrokerageByAge(const IberiaHullLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_LINESLIP.BROKERAGEBYAGE", 0.95);
    if (in.priority > 50000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullLineslipRater::rateBrokerageForTerm(const IberiaHullLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_LINESLIP.BROKERAGEFORTERM", 1.00);
    if (in.priority > 1000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullLineslipRater::rateLoading(const IberiaHullLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_LINESLIP.LOADING", 1.25);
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

double IberiaHullLineslipRater::rateExcessByClass(const IberiaHullLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_LINESLIP.EXCESSBYCLASS", 1.25);
    if (in.priority > 1000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullLineslipRater::rateReserveByAge(const IberiaHullLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_LINESLIP.RESERVEBYAGE", 0.85);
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

}  // namespace qnm::pricing
