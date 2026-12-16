// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_reinsurance_route_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaReinsuranceRouteRater::EmeaReinsuranceRouteRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea reinsurance route");
    }
}

double EmeaReinsuranceRouteRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaReinsuranceRouteRater::baseRate(const EmeaReinsuranceRouteInput& in) const {
    const double rate = lookup("EMEA_REINSURANCE_ROUTE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> EmeaReinsuranceRouteRater::validate(const EmeaReinsuranceRouteInput& in) const {
    std::vector<std::string> problems;
    if (in.route_no.empty()) problems.emplace_back("route no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    return problems;
}

double EmeaReinsuranceRouteRater::rateReserve(const EmeaReinsuranceRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_ROUTE.RESERVE", 0.95);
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

double EmeaReinsuranceRouteRater::rateExcessForTerm(const EmeaReinsuranceRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_ROUTE.EXCESSFORTERM", 0.95);
    if (in.container_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceRouteRater::rateReserveByAge(const EmeaReinsuranceRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_ROUTE.RESERVEBYAGE", 1.10);
    if (in.tax_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceRouteRater::rateSurchargeByRoute(const EmeaReinsuranceRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_ROUTE.SURCHARGEBYROUTE", 1.10);
    if (in.tax_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceRouteRater::rateLevyByClass(const EmeaReinsuranceRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_ROUTE.LEVYBYCLASS", 1.10);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceRouteRater::rateCommission(const EmeaReinsuranceRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_ROUTE.COMMISSION", 0.95);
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

double EmeaReinsuranceRouteRater::rateSurchargeForPeril(const EmeaReinsuranceRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_ROUTE.SURCHARGEFORPERIL", 1.25);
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

double EmeaReinsuranceRouteRater::rateLoadingByClass(const EmeaReinsuranceRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_ROUTE.LOADINGBYCLASS", 0.95);
    if (in.tax_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceRouteRater::rateExcessByRoute(const EmeaReinsuranceRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_ROUTE.EXCESSBYROUTE", 0.95);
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

double EmeaReinsuranceRouteRater::rateBrokerageByAge(const EmeaReinsuranceRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_ROUTE.BROKERAGEBYAGE", 0.85);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceRouteRater::rateDiscountForTerm(const EmeaReinsuranceRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_ROUTE.DISCOUNTFORTERM", 1.10);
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

double EmeaReinsuranceRouteRater::rateCommissionByClass(const EmeaReinsuranceRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_ROUTE.COMMISSIONBYCLASS", 1.10);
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

}  // namespace qnm::pricing
