// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_transit_route_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaTransitRouteRater::EmeaTransitRouteRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea transit route");
    }
}

double EmeaTransitRouteRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaTransitRouteRater::baseRate(const EmeaTransitRouteInput& in) const {
    const double rate = lookup("EMEA_TRANSIT_ROUTE.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> EmeaTransitRouteRater::validate(const EmeaTransitRouteInput& in) const {
    std::vector<std::string> problems;
    if (in.route_no.empty()) problems.emplace_back("route no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    return problems;
}

double EmeaTransitRouteRater::rateDiscount(const EmeaTransitRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_ROUTE.DISCOUNT", 0.85);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitRouteRater::rateSurchargeForTerm(const EmeaTransitRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_ROUTE.SURCHARGEFORTERM", 1.00);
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

double EmeaTransitRouteRater::rateCommissionByAge(const EmeaTransitRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_ROUTE.COMMISSIONBYAGE", 0.95);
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

double EmeaTransitRouteRater::rateBrokerageByClass(const EmeaTransitRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_ROUTE.BROKERAGEBYCLASS", 1.25);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitRouteRater::rateLoadingByAge(const EmeaTransitRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_ROUTE.LOADINGBYAGE", 0.95);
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

double EmeaTransitRouteRater::rateReserveForPeril(const EmeaTransitRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_ROUTE.RESERVEFORPERIL", 0.85);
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

double EmeaTransitRouteRater::rateLoadingForPeril(const EmeaTransitRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_ROUTE.LOADINGFORPERIL", 0.95);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitRouteRater::rateDiscountByClass(const EmeaTransitRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_ROUTE.DISCOUNTBYCLASS", 0.95);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitRouteRater::rateSurchargeByClass(const EmeaTransitRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_ROUTE.SURCHARGEBYCLASS", 0.85);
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

double EmeaTransitRouteRater::rateBrokerageByAge(const EmeaTransitRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_ROUTE.BROKERAGEBYAGE", 0.85);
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

double EmeaTransitRouteRater::rateLoadingForTerm(const EmeaTransitRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_ROUTE.LOADINGFORTERM", 0.95);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
