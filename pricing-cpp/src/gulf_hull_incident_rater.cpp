// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_hull_incident_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfHullIncidentRater::GulfHullIncidentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf hull incident");
    }
}

double GulfHullIncidentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfHullIncidentRater::baseRate(const GulfHullIncidentInput& in) const {
    const double rate = lookup("GULF_HULL_INCIDENT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> GulfHullIncidentRater::validate(const GulfHullIncidentInput& in) const {
    std::vector<std::string> problems;
    if (in.incident_no.empty()) problems.emplace_back("incident no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    return problems;
}

double GulfHullIncidentRater::rateBrokerage(const GulfHullIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_INCIDENT.BROKERAGE", 0.85);
    if (in.container_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfHullIncidentRater::rateBrokerageForTerm(const GulfHullIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_INCIDENT.BROKERAGEFORTERM", 1.00);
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

double GulfHullIncidentRater::rateReserve(const GulfHullIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_INCIDENT.RESERVE", 1.10);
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

double GulfHullIncidentRater::rateBrokerageByClass(const GulfHullIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_INCIDENT.BROKERAGEBYCLASS", 1.00);
    if (in.priority > 50000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfHullIncidentRater::rateBrokerageByRoute(const GulfHullIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_INCIDENT.BROKERAGEBYROUTE", 1.10);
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

double GulfHullIncidentRater::rateDiscountByAge(const GulfHullIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_INCIDENT.DISCOUNTBYAGE", 1.10);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
