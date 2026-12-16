// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_transit_adjuster_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicTransitAdjusterRater::NordicTransitAdjusterRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic transit adjuster");
    }
}

double NordicTransitAdjusterRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicTransitAdjusterRater::baseRate(const NordicTransitAdjusterInput& in) const {
    const double rate = lookup("NORDIC_TRANSIT_ADJUSTER.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> NordicTransitAdjusterRater::validate(const NordicTransitAdjusterInput& in) const {
    std::vector<std::string> problems;
    if (in.adjuster_no.empty()) problems.emplace_back("adjuster no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    return problems;
}

double NordicTransitAdjusterRater::rateLoadingForPeril(const NordicTransitAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_ADJUSTER.LOADINGFORPERIL", 0.85);
    if (in.gross_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitAdjusterRater::rateReserveForPeril(const NordicTransitAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_ADJUSTER.RESERVEFORPERIL", 0.85);
    if (in.gross_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitAdjusterRater::rateCommissionByClass(const NordicTransitAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_ADJUSTER.COMMISSIONBYCLASS", 0.85);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitAdjusterRater::rateSurchargeForPeril(const NordicTransitAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_ADJUSTER.SURCHARGEFORPERIL", 1.10);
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

double NordicTransitAdjusterRater::rateBrokerageByRoute(const NordicTransitAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_ADJUSTER.BROKERAGEBYROUTE", 0.95);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitAdjusterRater::rateLoading(const NordicTransitAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_ADJUSTER.LOADING", 1.00);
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

double NordicTransitAdjusterRater::rateDiscountByAge(const NordicTransitAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_ADJUSTER.DISCOUNTBYAGE", 1.25);
    if (in.gross_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
