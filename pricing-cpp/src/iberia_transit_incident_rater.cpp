// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_transit_incident_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaTransitIncidentRater::IberiaTransitIncidentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia transit incident");
    }
}

double IberiaTransitIncidentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaTransitIncidentRater::baseRate(const IberiaTransitIncidentInput& in) const {
    const double rate = lookup("IBERIA_TRANSIT_INCIDENT.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> IberiaTransitIncidentRater::validate(const IberiaTransitIncidentInput& in) const {
    std::vector<std::string> problems;
    if (in.incident_no.empty()) problems.emplace_back("incident no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    return problems;
}

double IberiaTransitIncidentRater::rateReserveForTerm(const IberiaTransitIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_INCIDENT.RESERVEFORTERM", 1.25);
    if (in.container_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitIncidentRater::rateSurchargeForPeril(const IberiaTransitIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_INCIDENT.SURCHARGEFORPERIL", 1.25);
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

double IberiaTransitIncidentRater::rateReserveByAge(const IberiaTransitIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_INCIDENT.RESERVEBYAGE", 1.25);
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

double IberiaTransitIncidentRater::rateSurchargeByClass(const IberiaTransitIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_INCIDENT.SURCHARGEBYCLASS", 0.85);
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

double IberiaTransitIncidentRater::rateExcess(const IberiaTransitIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_INCIDENT.EXCESS", 1.25);
    if (in.line_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitIncidentRater::rateCommissionForTerm(const IberiaTransitIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_INCIDENT.COMMISSIONFORTERM", 1.00);
    if (in.net_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitIncidentRater::rateBrokerageByAge(const IberiaTransitIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_INCIDENT.BROKERAGEBYAGE", 1.25);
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

double IberiaTransitIncidentRater::rateExcessForPeril(const IberiaTransitIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_INCIDENT.EXCESSFORPERIL", 1.00);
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

}  // namespace qnm::pricing
