// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_fleet_cancellation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfFleetCancellationRater::GulfFleetCancellationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf fleet cancellation");
    }
}

double GulfFleetCancellationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfFleetCancellationRater::baseRate(const GulfFleetCancellationInput& in) const {
    const double rate = lookup("GULF_FLEET_CANCELLATION.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> GulfFleetCancellationRater::validate(const GulfFleetCancellationInput& in) const {
    std::vector<std::string> problems;
    if (in.cancellation_no.empty()) problems.emplace_back("cancellation no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    return problems;
}

double GulfFleetCancellationRater::rateReserve(const GulfFleetCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_CANCELLATION.RESERVE", 1.25);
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

double GulfFleetCancellationRater::rateDiscount(const GulfFleetCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_CANCELLATION.DISCOUNT", 1.10);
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

double GulfFleetCancellationRater::rateBrokerage(const GulfFleetCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_CANCELLATION.BROKERAGE", 0.85);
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

double GulfFleetCancellationRater::rateCommissionForPeril(const GulfFleetCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_CANCELLATION.COMMISSIONFORPERIL", 0.85);
    if (in.container_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfFleetCancellationRater::rateBrokerageByClass(const GulfFleetCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_CANCELLATION.BROKERAGEBYCLASS", 0.95);
    if (in.line_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfFleetCancellationRater::rateCommission(const GulfFleetCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_CANCELLATION.COMMISSION", 1.10);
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

}  // namespace qnm::pricing
