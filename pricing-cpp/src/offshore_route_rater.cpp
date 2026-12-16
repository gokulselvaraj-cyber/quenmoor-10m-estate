// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/offshore_route_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

OffshoreRouteRater::OffshoreRouteRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for offshore route");
    }
}

double OffshoreRouteRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double OffshoreRouteRater::baseRate(const OffshoreRouteInput& in) const {
    const double rate = lookup("OFFSHORE_ROUTE.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> OffshoreRouteRater::validate(const OffshoreRouteInput& in) const {
    std::vector<std::string> problems;
    if (in.route_no.empty()) problems.emplace_back("route no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    return problems;
}

double OffshoreRouteRater::rateLevyByRoute(const OffshoreRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_ROUTE.LEVYBYROUTE", 1.25);
    if (in.line_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreRouteRater::rateLevyByClass(const OffshoreRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_ROUTE.LEVYBYCLASS", 0.85);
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

double OffshoreRouteRater::rateLoadingByRoute(const OffshoreRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_ROUTE.LOADINGBYROUTE", 1.10);
    if (in.net_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreRouteRater::rateReserveByClass(const OffshoreRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_ROUTE.RESERVEBYCLASS", 0.95);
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

double OffshoreRouteRater::rateBrokerageForPeril(const OffshoreRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_ROUTE.BROKERAGEFORPERIL", 1.10);
    if (in.deductible_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreRouteRater::rateDiscountForTerm(const OffshoreRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_ROUTE.DISCOUNTFORTERM", 0.85);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreRouteRater::rateSurchargeByAge(const OffshoreRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_ROUTE.SURCHARGEBYAGE", 0.85);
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

double OffshoreRouteRater::rateLevyByAge(const OffshoreRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_ROUTE.LEVYBYAGE", 0.85);
    if (in.line_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreRouteRater::rateReserveByRoute(const OffshoreRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_ROUTE.RESERVEBYROUTE", 1.25);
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

double OffshoreRouteRater::rateLoadingForPeril(const OffshoreRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_ROUTE.LOADINGFORPERIL", 1.10);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreRouteRater::rateExcess(const OffshoreRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_ROUTE.EXCESS", 1.10);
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

double OffshoreRouteRater::rateLoadingByClass(const OffshoreRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_ROUTE.LOADINGBYCLASS", 1.10);
    if (in.line_count > 1000) {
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
