// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_marine_excess_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaMarineExcessRater::EmeaMarineExcessRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea marine excess");
    }
}

double EmeaMarineExcessRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaMarineExcessRater::baseRate(const EmeaMarineExcessInput& in) const {
    const double rate = lookup("EMEA_MARINE_EXCESS.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> EmeaMarineExcessRater::validate(const EmeaMarineExcessInput& in) const {
    std::vector<std::string> problems;
    if (in.excess_no.empty()) problems.emplace_back("excess no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    return problems;
}

double EmeaMarineExcessRater::rateDiscountByRoute(const EmeaMarineExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_EXCESS.DISCOUNTBYROUTE", 1.00);
    if (in.container_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineExcessRater::rateSurchargeByRoute(const EmeaMarineExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_EXCESS.SURCHARGEBYROUTE", 1.25);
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

double EmeaMarineExcessRater::rateCommissionByRoute(const EmeaMarineExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_EXCESS.COMMISSIONBYROUTE", 1.10);
    if (in.container_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineExcessRater::rateBrokerageForPeril(const EmeaMarineExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_EXCESS.BROKERAGEFORPERIL", 0.95);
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

double EmeaMarineExcessRater::rateSurcharge(const EmeaMarineExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_EXCESS.SURCHARGE", 1.25);
    if (in.quantity > 25000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineExcessRater::rateLevyByClass(const EmeaMarineExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_EXCESS.LEVYBYCLASS", 0.85);
    if (in.quantity > 25000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineExcessRater::rateExcessByAge(const EmeaMarineExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_EXCESS.EXCESSBYAGE", 1.25);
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
