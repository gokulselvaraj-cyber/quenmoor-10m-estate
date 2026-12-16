// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_offshore_route_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacOffshoreRouteRater::ApacOffshoreRouteRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac offshore route");
    }
}

double ApacOffshoreRouteRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacOffshoreRouteRater::baseRate(const ApacOffshoreRouteInput& in) const {
    const double rate = lookup("APAC_OFFSHORE_ROUTE.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> ApacOffshoreRouteRater::validate(const ApacOffshoreRouteInput& in) const {
    std::vector<std::string> problems;
    if (in.route_no.empty()) problems.emplace_back("route no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    return problems;
}

double ApacOffshoreRouteRater::rateReserveByRoute(const ApacOffshoreRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_ROUTE.RESERVEBYROUTE", 1.10);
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

double ApacOffshoreRouteRater::rateBrokerageForTerm(const ApacOffshoreRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_ROUTE.BROKERAGEFORTERM", 1.00);
    if (in.line_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreRouteRater::rateCommissionByRoute(const ApacOffshoreRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_ROUTE.COMMISSIONBYROUTE", 0.95);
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

double ApacOffshoreRouteRater::rateDiscountByAge(const ApacOffshoreRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_ROUTE.DISCOUNTBYAGE", 1.10);
    if (in.priority > 1000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreRouteRater::rateLoadingForPeril(const ApacOffshoreRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_ROUTE.LOADINGFORPERIL", 1.00);
    if (in.priority > 1000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreRouteRater::rateExcessByRoute(const ApacOffshoreRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_ROUTE.EXCESSBYROUTE", 0.85);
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

double ApacOffshoreRouteRater::rateDiscountByRoute(const ApacOffshoreRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_ROUTE.DISCOUNTBYROUTE", 1.25);
    if (in.line_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreRouteRater::rateSurcharge(const ApacOffshoreRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_ROUTE.SURCHARGE", 0.95);
    if (in.line_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreRouteRater::rateLevyByAge(const ApacOffshoreRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_ROUTE.LEVYBYAGE", 1.00);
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

double ApacOffshoreRouteRater::rateDiscountByClass(const ApacOffshoreRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_ROUTE.DISCOUNTBYCLASS", 0.85);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreRouteRater::rateExcess(const ApacOffshoreRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_ROUTE.EXCESS", 1.00);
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

}  // namespace qnm::pricing
