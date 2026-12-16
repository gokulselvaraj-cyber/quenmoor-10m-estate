// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_broker_route_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicBrokerRouteRater::NordicBrokerRouteRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic broker route");
    }
}

double NordicBrokerRouteRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicBrokerRouteRater::baseRate(const NordicBrokerRouteInput& in) const {
    const double rate = lookup("NORDIC_BROKER_ROUTE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> NordicBrokerRouteRater::validate(const NordicBrokerRouteInput& in) const {
    std::vector<std::string> problems;
    if (in.route_no.empty()) problems.emplace_back("route no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    return problems;
}

double NordicBrokerRouteRater::rateSurchargeForTerm(const NordicBrokerRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_ROUTE.SURCHARGEFORTERM", 0.95);
    if (in.net_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerRouteRater::rateLoadingForTerm(const NordicBrokerRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_ROUTE.LOADINGFORTERM", 1.25);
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

double NordicBrokerRouteRater::rateSurchargeForPeril(const NordicBrokerRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_ROUTE.SURCHARGEFORPERIL", 1.00);
    if (in.net_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerRouteRater::rateReserveForTerm(const NordicBrokerRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_ROUTE.RESERVEFORTERM", 1.10);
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

double NordicBrokerRouteRater::rateDiscountForPeril(const NordicBrokerRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_ROUTE.DISCOUNTFORPERIL", 1.10);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerRouteRater::rateExcessByAge(const NordicBrokerRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_ROUTE.EXCESSBYAGE", 1.10);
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

}  // namespace qnm::pricing
