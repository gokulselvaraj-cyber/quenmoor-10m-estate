// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_liability_route_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicLiabilityRouteRater::NordicLiabilityRouteRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic liability route");
    }
}

double NordicLiabilityRouteRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicLiabilityRouteRater::baseRate(const NordicLiabilityRouteInput& in) const {
    const double rate = lookup("NORDIC_LIABILITY_ROUTE.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> NordicLiabilityRouteRater::validate(const NordicLiabilityRouteInput& in) const {
    std::vector<std::string> problems;
    if (in.route_no.empty()) problems.emplace_back("route no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    return problems;
}

double NordicLiabilityRouteRater::rateLoadingForTerm(const NordicLiabilityRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_ROUTE.LOADINGFORTERM", 0.85);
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

double NordicLiabilityRouteRater::rateLevy(const NordicLiabilityRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_ROUTE.LEVY", 1.10);
    if (in.priority > 50000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityRouteRater::rateExcessByRoute(const NordicLiabilityRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_ROUTE.EXCESSBYROUTE", 1.00);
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

double NordicLiabilityRouteRater::rateLoading(const NordicLiabilityRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_ROUTE.LOADING", 1.10);
    if (in.rate_pct > 25000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityRouteRater::rateSurchargeByRoute(const NordicLiabilityRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_ROUTE.SURCHARGEBYROUTE", 1.25);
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

double NordicLiabilityRouteRater::rateSurchargeByClass(const NordicLiabilityRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_ROUTE.SURCHARGEBYCLASS", 1.25);
    if (in.quantity > 1000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
