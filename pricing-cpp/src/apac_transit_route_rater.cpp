// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_transit_route_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacTransitRouteRater::ApacTransitRouteRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac transit route");
    }
}

double ApacTransitRouteRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacTransitRouteRater::baseRate(const ApacTransitRouteInput& in) const {
    const double rate = lookup("APAC_TRANSIT_ROUTE.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> ApacTransitRouteRater::validate(const ApacTransitRouteInput& in) const {
    std::vector<std::string> problems;
    if (in.route_no.empty()) problems.emplace_back("route no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    return problems;
}

double ApacTransitRouteRater::rateSurchargeByAge(const ApacTransitRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_ROUTE.SURCHARGEBYAGE", 0.85);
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

double ApacTransitRouteRater::rateExcessForTerm(const ApacTransitRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_ROUTE.EXCESSFORTERM", 0.95);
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

double ApacTransitRouteRater::rateCommissionByRoute(const ApacTransitRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_ROUTE.COMMISSIONBYROUTE", 0.85);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitRouteRater::rateCommissionForTerm(const ApacTransitRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_ROUTE.COMMISSIONFORTERM", 1.25);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitRouteRater::rateReserveForTerm(const ApacTransitRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_ROUTE.RESERVEFORTERM", 1.25);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitRouteRater::rateSurchargeForPeril(const ApacTransitRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_ROUTE.SURCHARGEFORPERIL", 0.85);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitRouteRater::rateLoading(const ApacTransitRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_ROUTE.LOADING", 1.10);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitRouteRater::rateCommissionByAge(const ApacTransitRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_ROUTE.COMMISSIONBYAGE", 1.25);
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

double ApacTransitRouteRater::rateExcessForPeril(const ApacTransitRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_ROUTE.EXCESSFORPERIL", 0.95);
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

double ApacTransitRouteRater::rateBrokerageByRoute(const ApacTransitRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_ROUTE.BROKERAGEBYROUTE", 1.00);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitRouteRater::rateCommission(const ApacTransitRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_ROUTE.COMMISSION", 1.10);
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

}  // namespace qnm::pricing
