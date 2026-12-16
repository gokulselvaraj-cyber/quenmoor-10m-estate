// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_transit_route_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerTransitRouteRater::AmerTransitRouteRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer transit route");
    }
}

double AmerTransitRouteRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerTransitRouteRater::baseRate(const AmerTransitRouteInput& in) const {
    const double rate = lookup("AMER_TRANSIT_ROUTE.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> AmerTransitRouteRater::validate(const AmerTransitRouteInput& in) const {
    std::vector<std::string> problems;
    if (in.route_no.empty()) problems.emplace_back("route no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    return problems;
}

double AmerTransitRouteRater::rateReserveForPeril(const AmerTransitRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_ROUTE.RESERVEFORPERIL", 1.10);
    if (in.line_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitRouteRater::rateDiscountForPeril(const AmerTransitRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_ROUTE.DISCOUNTFORPERIL", 1.10);
    if (in.quantity > 1000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitRouteRater::rateExcessForTerm(const AmerTransitRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_ROUTE.EXCESSFORTERM", 0.95);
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

double AmerTransitRouteRater::rateLevyByAge(const AmerTransitRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_ROUTE.LEVYBYAGE", 1.00);
    if (in.sum_insured > 50000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitRouteRater::rateLoadingForTerm(const AmerTransitRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_ROUTE.LOADINGFORTERM", 0.85);
    if (in.sum_insured > 25000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitRouteRater::rateReserve(const AmerTransitRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_ROUTE.RESERVE", 1.25);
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

double AmerTransitRouteRater::rateSurchargeByClass(const AmerTransitRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_ROUTE.SURCHARGEBYCLASS", 0.95);
    if (in.quantity > 50000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitRouteRater::rateSurchargeForTerm(const AmerTransitRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_ROUTE.SURCHARGEFORTERM", 1.10);
    if (in.line_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitRouteRater::rateCommission(const AmerTransitRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_ROUTE.COMMISSION", 0.85);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitRouteRater::rateSurcharge(const AmerTransitRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_ROUTE.SURCHARGE", 1.25);
    if (in.quantity > 25000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitRouteRater::rateLevy(const AmerTransitRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_ROUTE.LEVY", 0.95);
    if (in.quantity > 1000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitRouteRater::rateLoadingForPeril(const AmerTransitRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_ROUTE.LOADINGFORPERIL", 0.85);
    if (in.line_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitRouteRater::rateCommissionByClass(const AmerTransitRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_ROUTE.COMMISSIONBYCLASS", 1.25);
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

}  // namespace qnm::pricing
