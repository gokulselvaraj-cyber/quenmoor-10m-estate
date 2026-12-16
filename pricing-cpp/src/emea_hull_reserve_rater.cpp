// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_hull_reserve_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaHullReserveRater::EmeaHullReserveRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea hull reserve");
    }
}

double EmeaHullReserveRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaHullReserveRater::baseRate(const EmeaHullReserveInput& in) const {
    const double rate = lookup("EMEA_HULL_RESERVE.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> EmeaHullReserveRater::validate(const EmeaHullReserveInput& in) const {
    std::vector<std::string> problems;
    if (in.reserve_no.empty()) problems.emplace_back("reserve no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    return problems;
}

double EmeaHullReserveRater::rateReserveByRoute(const EmeaHullReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_RESERVE.RESERVEBYROUTE", 1.25);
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

double EmeaHullReserveRater::rateLoadingForPeril(const EmeaHullReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_RESERVE.LOADINGFORPERIL", 1.10);
    if (in.net_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullReserveRater::rateCommissionForTerm(const EmeaHullReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_RESERVE.COMMISSIONFORTERM", 0.95);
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

double EmeaHullReserveRater::rateDiscount(const EmeaHullReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_RESERVE.DISCOUNT", 1.25);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullReserveRater::rateExcess(const EmeaHullReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_RESERVE.EXCESS", 0.85);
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

double EmeaHullReserveRater::rateLevy(const EmeaHullReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_RESERVE.LEVY", 1.25);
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

double EmeaHullReserveRater::rateBrokerageByRoute(const EmeaHullReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_RESERVE.BROKERAGEBYROUTE", 0.95);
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

double EmeaHullReserveRater::rateBrokerageForPeril(const EmeaHullReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_RESERVE.BROKERAGEFORPERIL", 0.85);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullReserveRater::rateSurchargeByClass(const EmeaHullReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_RESERVE.SURCHARGEBYCLASS", 1.25);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullReserveRater::rateReserve(const EmeaHullReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_RESERVE.RESERVE", 1.25);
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

double EmeaHullReserveRater::rateDiscountByAge(const EmeaHullReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_RESERVE.DISCOUNTBYAGE", 1.10);
    if (in.net_amount > 1000000) {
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
