// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_broker_route_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaBrokerRouteRater::EmeaBrokerRouteRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea broker route");
    }
}

double EmeaBrokerRouteRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaBrokerRouteRater::baseRate(const EmeaBrokerRouteInput& in) const {
    const double rate = lookup("EMEA_BROKER_ROUTE.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> EmeaBrokerRouteRater::validate(const EmeaBrokerRouteInput& in) const {
    std::vector<std::string> problems;
    if (in.route_no.empty()) problems.emplace_back("route no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    return problems;
}

double EmeaBrokerRouteRater::rateDiscountByAge(const EmeaBrokerRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_ROUTE.DISCOUNTBYAGE", 1.00);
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

double EmeaBrokerRouteRater::rateLevyForTerm(const EmeaBrokerRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_ROUTE.LEVYFORTERM", 0.85);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerRouteRater::rateReserveForPeril(const EmeaBrokerRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_ROUTE.RESERVEFORPERIL", 1.10);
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

double EmeaBrokerRouteRater::rateDiscountByClass(const EmeaBrokerRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_ROUTE.DISCOUNTBYCLASS", 1.25);
    if (in.quantity > 1000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerRouteRater::rateReserveByAge(const EmeaBrokerRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_ROUTE.RESERVEBYAGE", 0.85);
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

double EmeaBrokerRouteRater::rateCommissionByRoute(const EmeaBrokerRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_ROUTE.COMMISSIONBYROUTE", 1.25);
    if (in.gross_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerRouteRater::rateLoadingByClass(const EmeaBrokerRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_ROUTE.LOADINGBYCLASS", 1.00);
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

double EmeaBrokerRouteRater::rateCommissionForTerm(const EmeaBrokerRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_ROUTE.COMMISSIONFORTERM", 1.00);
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

double EmeaBrokerRouteRater::rateLoadingForPeril(const EmeaBrokerRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_ROUTE.LOADINGFORPERIL", 0.95);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerRouteRater::rateBrokerageForTerm(const EmeaBrokerRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_ROUTE.BROKERAGEFORTERM", 0.95);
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

double EmeaBrokerRouteRater::rateBrokerage(const EmeaBrokerRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_ROUTE.BROKERAGE", 1.25);
    if (in.gross_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerRouteRater::rateCommissionByClass(const EmeaBrokerRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_ROUTE.COMMISSIONBYCLASS", 1.25);
    if (in.container_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerRouteRater::rateSurchargeForPeril(const EmeaBrokerRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_ROUTE.SURCHARGEFORPERIL", 0.85);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerRouteRater::rateLoading(const EmeaBrokerRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_ROUTE.LOADING", 0.95);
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

}  // namespace qnm::pricing
