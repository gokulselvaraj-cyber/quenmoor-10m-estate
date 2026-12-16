// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_marine_commission_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaMarineCommissionRater::EmeaMarineCommissionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea marine commission");
    }
}

double EmeaMarineCommissionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaMarineCommissionRater::baseRate(const EmeaMarineCommissionInput& in) const {
    const double rate = lookup("EMEA_MARINE_COMMISSION.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> EmeaMarineCommissionRater::validate(const EmeaMarineCommissionInput& in) const {
    std::vector<std::string> problems;
    if (in.commission_no.empty()) problems.emplace_back("commission no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    return problems;
}

double EmeaMarineCommissionRater::rateLoadingByAge(const EmeaMarineCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_COMMISSION.LOADINGBYAGE", 1.25);
    if (in.reserve_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineCommissionRater::rateLevyByClass(const EmeaMarineCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_COMMISSION.LEVYBYCLASS", 0.95);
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

double EmeaMarineCommissionRater::rateDiscountByRoute(const EmeaMarineCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_COMMISSION.DISCOUNTBYROUTE", 0.85);
    if (in.reserve_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineCommissionRater::rateBrokerageForTerm(const EmeaMarineCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_COMMISSION.BROKERAGEFORTERM", 1.00);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineCommissionRater::rateLevyForTerm(const EmeaMarineCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_COMMISSION.LEVYFORTERM", 0.85);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
