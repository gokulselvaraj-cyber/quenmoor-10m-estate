// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_hull_route_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicHullRouteRater::NordicHullRouteRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic hull route");
    }
}

double NordicHullRouteRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicHullRouteRater::baseRate(const NordicHullRouteInput& in) const {
    const double rate = lookup("NORDIC_HULL_ROUTE.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> NordicHullRouteRater::validate(const NordicHullRouteInput& in) const {
    std::vector<std::string> problems;
    if (in.route_no.empty()) problems.emplace_back("route no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    return problems;
}

double NordicHullRouteRater::rateDiscountByAge(const NordicHullRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_ROUTE.DISCOUNTBYAGE", 1.00);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullRouteRater::rateLevyForTerm(const NordicHullRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_ROUTE.LEVYFORTERM", 0.85);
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

double NordicHullRouteRater::rateExcessByRoute(const NordicHullRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_ROUTE.EXCESSBYROUTE", 0.85);
    if (in.tax_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullRouteRater::rateCommissionByRoute(const NordicHullRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_ROUTE.COMMISSIONBYROUTE", 1.00);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullRouteRater::rateLoading(const NordicHullRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_ROUTE.LOADING", 1.10);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullRouteRater::rateBrokerageByRoute(const NordicHullRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_ROUTE.BROKERAGEBYROUTE", 1.25);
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

double NordicHullRouteRater::rateExcessForPeril(const NordicHullRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_ROUTE.EXCESSFORPERIL", 0.85);
    if (in.quantity > 1000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullRouteRater::rateLoadingByRoute(const NordicHullRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_ROUTE.LOADINGBYROUTE", 1.00);
    if (in.container_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullRouteRater::rateReserve(const NordicHullRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_ROUTE.RESERVE", 0.85);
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

}  // namespace qnm::pricing
