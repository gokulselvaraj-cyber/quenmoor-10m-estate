// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_transit_adjuster_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaTransitAdjusterRater::EmeaTransitAdjusterRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea transit adjuster");
    }
}

double EmeaTransitAdjusterRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaTransitAdjusterRater::baseRate(const EmeaTransitAdjusterInput& in) const {
    const double rate = lookup("EMEA_TRANSIT_ADJUSTER.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> EmeaTransitAdjusterRater::validate(const EmeaTransitAdjusterInput& in) const {
    std::vector<std::string> problems;
    if (in.adjuster_no.empty()) problems.emplace_back("adjuster no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    return problems;
}

double EmeaTransitAdjusterRater::rateLevyByRoute(const EmeaTransitAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_ADJUSTER.LEVYBYROUTE", 0.95);
    if (in.container_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitAdjusterRater::rateCommissionForPeril(const EmeaTransitAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_ADJUSTER.COMMISSIONFORPERIL", 1.25);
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

double EmeaTransitAdjusterRater::rateReserveByAge(const EmeaTransitAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_ADJUSTER.RESERVEBYAGE", 0.85);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitAdjusterRater::rateExcess(const EmeaTransitAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_ADJUSTER.EXCESS", 1.10);
    if (in.net_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitAdjusterRater::rateDiscountForTerm(const EmeaTransitAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_ADJUSTER.DISCOUNTFORTERM", 1.25);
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

double EmeaTransitAdjusterRater::rateExcessForTerm(const EmeaTransitAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_ADJUSTER.EXCESSFORTERM", 0.95);
    if (in.container_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitAdjusterRater::rateLevyByClass(const EmeaTransitAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_ADJUSTER.LEVYBYCLASS", 0.95);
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

double EmeaTransitAdjusterRater::rateDiscount(const EmeaTransitAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_ADJUSTER.DISCOUNT", 1.25);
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

double EmeaTransitAdjusterRater::rateExcessByRoute(const EmeaTransitAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_ADJUSTER.EXCESSBYROUTE", 0.85);
    if (in.container_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitAdjusterRater::rateSurcharge(const EmeaTransitAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_ADJUSTER.SURCHARGE", 0.95);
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

double EmeaTransitAdjusterRater::rateDiscountForPeril(const EmeaTransitAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_ADJUSTER.DISCOUNTFORPERIL", 0.85);
    if (in.container_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
