// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_reinsurance_route_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerReinsuranceRouteRater::AmerReinsuranceRouteRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer reinsurance route");
    }
}

double AmerReinsuranceRouteRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerReinsuranceRouteRater::baseRate(const AmerReinsuranceRouteInput& in) const {
    const double rate = lookup("AMER_REINSURANCE_ROUTE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> AmerReinsuranceRouteRater::validate(const AmerReinsuranceRouteInput& in) const {
    std::vector<std::string> problems;
    if (in.route_no.empty()) problems.emplace_back("route no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    return problems;
}

double AmerReinsuranceRouteRater::rateReserveByClass(const AmerReinsuranceRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_ROUTE.RESERVEBYCLASS", 1.00);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceRouteRater::rateLevyByClass(const AmerReinsuranceRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_ROUTE.LEVYBYCLASS", 0.95);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceRouteRater::rateExcessByClass(const AmerReinsuranceRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_ROUTE.EXCESSBYCLASS", 0.85);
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

double AmerReinsuranceRouteRater::rateDiscountForPeril(const AmerReinsuranceRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_ROUTE.DISCOUNTFORPERIL", 1.00);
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

double AmerReinsuranceRouteRater::rateLevyForPeril(const AmerReinsuranceRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_ROUTE.LEVYFORPERIL", 0.95);
    if (in.priority > 1000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceRouteRater::rateSurchargeForTerm(const AmerReinsuranceRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_ROUTE.SURCHARGEFORTERM", 1.25);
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

double AmerReinsuranceRouteRater::rateLoadingByClass(const AmerReinsuranceRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_ROUTE.LOADINGBYCLASS", 0.85);
    if (in.priority > 1000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceRouteRater::rateLoading(const AmerReinsuranceRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_ROUTE.LOADING", 1.25);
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

double AmerReinsuranceRouteRater::rateBrokerageForPeril(const AmerReinsuranceRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_ROUTE.BROKERAGEFORPERIL", 1.25);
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

double AmerReinsuranceRouteRater::rateSurchargeForPeril(const AmerReinsuranceRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_ROUTE.SURCHARGEFORPERIL", 1.00);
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

double AmerReinsuranceRouteRater::rateDiscountByRoute(const AmerReinsuranceRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_ROUTE.DISCOUNTBYROUTE", 0.85);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceRouteRater::rateCommissionByClass(const AmerReinsuranceRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_ROUTE.COMMISSIONBYCLASS", 0.85);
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

double AmerReinsuranceRouteRater::rateDiscountForTerm(const AmerReinsuranceRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_ROUTE.DISCOUNTFORTERM", 0.85);
    if (in.line_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
