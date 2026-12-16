// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_marine_lineslip_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaMarineLineslipRater::IberiaMarineLineslipRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia marine lineslip");
    }
}

double IberiaMarineLineslipRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaMarineLineslipRater::baseRate(const IberiaMarineLineslipInput& in) const {
    const double rate = lookup("IBERIA_MARINE_LINESLIP.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> IberiaMarineLineslipRater::validate(const IberiaMarineLineslipInput& in) const {
    std::vector<std::string> problems;
    if (in.lineslip_no.empty()) problems.emplace_back("lineslip no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    return problems;
}

double IberiaMarineLineslipRater::rateReserveByClass(const IberiaMarineLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_LINESLIP.RESERVEBYCLASS", 0.95);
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

double IberiaMarineLineslipRater::rateLevyByAge(const IberiaMarineLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_LINESLIP.LEVYBYAGE", 1.10);
    if (in.net_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineLineslipRater::rateDiscount(const IberiaMarineLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_LINESLIP.DISCOUNT", 0.85);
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

double IberiaMarineLineslipRater::rateBrokerageForTerm(const IberiaMarineLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_LINESLIP.BROKERAGEFORTERM", 0.85);
    if (in.net_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineLineslipRater::rateBrokerageByRoute(const IberiaMarineLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_LINESLIP.BROKERAGEBYROUTE", 1.10);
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

double IberiaMarineLineslipRater::rateLoadingForPeril(const IberiaMarineLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_LINESLIP.LOADINGFORPERIL", 1.00);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineLineslipRater::rateLoadingByAge(const IberiaMarineLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_LINESLIP.LOADINGBYAGE", 0.85);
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

double IberiaMarineLineslipRater::rateReserveByRoute(const IberiaMarineLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_LINESLIP.RESERVEBYROUTE", 0.85);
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

}  // namespace qnm::pricing
