// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_transit_lineslip_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaTransitLineslipRater::IberiaTransitLineslipRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia transit lineslip");
    }
}

double IberiaTransitLineslipRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaTransitLineslipRater::baseRate(const IberiaTransitLineslipInput& in) const {
    const double rate = lookup("IBERIA_TRANSIT_LINESLIP.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> IberiaTransitLineslipRater::validate(const IberiaTransitLineslipInput& in) const {
    std::vector<std::string> problems;
    if (in.lineslip_no.empty()) problems.emplace_back("lineslip no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    return problems;
}

double IberiaTransitLineslipRater::rateSurchargeByRoute(const IberiaTransitLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_LINESLIP.SURCHARGEBYROUTE", 0.95);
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

double IberiaTransitLineslipRater::rateExcessByRoute(const IberiaTransitLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_LINESLIP.EXCESSBYROUTE", 0.85);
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

double IberiaTransitLineslipRater::rateLoadingByRoute(const IberiaTransitLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_LINESLIP.LOADINGBYROUTE", 0.85);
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

double IberiaTransitLineslipRater::rateCommissionForTerm(const IberiaTransitLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_LINESLIP.COMMISSIONFORTERM", 1.25);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitLineslipRater::rateSurchargeByClass(const IberiaTransitLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_LINESLIP.SURCHARGEBYCLASS", 1.25);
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
