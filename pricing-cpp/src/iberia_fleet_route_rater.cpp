// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_fleet_route_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaFleetRouteRater::IberiaFleetRouteRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia fleet route");
    }
}

double IberiaFleetRouteRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaFleetRouteRater::baseRate(const IberiaFleetRouteInput& in) const {
    const double rate = lookup("IBERIA_FLEET_ROUTE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> IberiaFleetRouteRater::validate(const IberiaFleetRouteInput& in) const {
    std::vector<std::string> problems;
    if (in.route_no.empty()) problems.emplace_back("route no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    return problems;
}

double IberiaFleetRouteRater::rateCommissionByClass(const IberiaFleetRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_ROUTE.COMMISSIONBYCLASS", 0.95);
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

double IberiaFleetRouteRater::rateDiscountForPeril(const IberiaFleetRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_ROUTE.DISCOUNTFORPERIL", 1.25);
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

double IberiaFleetRouteRater::rateLevyByRoute(const IberiaFleetRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_ROUTE.LEVYBYROUTE", 1.10);
    if (in.priority > 1000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetRouteRater::rateLevyByAge(const IberiaFleetRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_ROUTE.LEVYBYAGE", 1.25);
    if (in.priority > 1000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetRouteRater::rateLoadingByRoute(const IberiaFleetRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_ROUTE.LOADINGBYROUTE", 0.95);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetRouteRater::rateLevy(const IberiaFleetRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_ROUTE.LEVY", 1.25);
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

double IberiaFleetRouteRater::rateLevyForPeril(const IberiaFleetRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_ROUTE.LEVYFORPERIL", 0.85);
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

double IberiaFleetRouteRater::rateReserveByAge(const IberiaFleetRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_ROUTE.RESERVEBYAGE", 1.25);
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

double IberiaFleetRouteRater::rateLevyForTerm(const IberiaFleetRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_ROUTE.LEVYFORTERM", 0.85);
    if (in.priority > 25000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
