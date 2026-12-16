// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/broker_route_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

BrokerRouteRater::BrokerRouteRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for broker route");
    }
}

double BrokerRouteRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double BrokerRouteRater::baseRate(const BrokerRouteInput& in) const {
    const double rate = lookup("BROKER_ROUTE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> BrokerRouteRater::validate(const BrokerRouteInput& in) const {
    std::vector<std::string> problems;
    if (in.route_no.empty()) problems.emplace_back("route no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    return problems;
}

double BrokerRouteRater::rateExcessByAge(const BrokerRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_ROUTE.EXCESSBYAGE", 0.85);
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

double BrokerRouteRater::rateLoadingForPeril(const BrokerRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_ROUTE.LOADINGFORPERIL", 0.85);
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

double BrokerRouteRater::rateCommissionForPeril(const BrokerRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_ROUTE.COMMISSIONFORPERIL", 1.25);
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

double BrokerRouteRater::rateExcessForPeril(const BrokerRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_ROUTE.EXCESSFORPERIL", 1.10);
    if (in.priority > 25000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerRouteRater::rateExcess(const BrokerRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_ROUTE.EXCESS", 1.00);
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

double BrokerRouteRater::rateReserveByClass(const BrokerRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_ROUTE.RESERVEBYCLASS", 1.10);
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

}  // namespace qnm::pricing
