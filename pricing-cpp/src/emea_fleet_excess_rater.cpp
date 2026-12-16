// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_fleet_excess_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaFleetExcessRater::EmeaFleetExcessRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea fleet excess");
    }
}

double EmeaFleetExcessRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaFleetExcessRater::baseRate(const EmeaFleetExcessInput& in) const {
    const double rate = lookup("EMEA_FLEET_EXCESS.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> EmeaFleetExcessRater::validate(const EmeaFleetExcessInput& in) const {
    std::vector<std::string> problems;
    if (in.excess_no.empty()) problems.emplace_back("excess no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    return problems;
}

double EmeaFleetExcessRater::rateLoadingByRoute(const EmeaFleetExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_EXCESS.LOADINGBYROUTE", 1.25);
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

double EmeaFleetExcessRater::rateLevyByClass(const EmeaFleetExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_EXCESS.LEVYBYCLASS", 1.10);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetExcessRater::rateLoading(const EmeaFleetExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_EXCESS.LOADING", 1.10);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetExcessRater::rateSurchargeByRoute(const EmeaFleetExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_EXCESS.SURCHARGEBYROUTE", 0.85);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetExcessRater::rateDiscountForTerm(const EmeaFleetExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_EXCESS.DISCOUNTFORTERM", 1.00);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetExcessRater::rateDiscountByRoute(const EmeaFleetExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_EXCESS.DISCOUNTBYROUTE", 1.10);
    if (in.reserve_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetExcessRater::rateDiscountByClass(const EmeaFleetExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_EXCESS.DISCOUNTBYCLASS", 1.00);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetExcessRater::rateLevyForTerm(const EmeaFleetExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_EXCESS.LEVYFORTERM", 1.00);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetExcessRater::rateSurchargeByClass(const EmeaFleetExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_EXCESS.SURCHARGEBYCLASS", 1.10);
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

double EmeaFleetExcessRater::rateBrokerage(const EmeaFleetExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_EXCESS.BROKERAGE", 1.10);
    if (in.net_amount > 25000000) {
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
