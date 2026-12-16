// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_hull_incident_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerHullIncidentRater::AmerHullIncidentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer hull incident");
    }
}

double AmerHullIncidentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerHullIncidentRater::baseRate(const AmerHullIncidentInput& in) const {
    const double rate = lookup("AMER_HULL_INCIDENT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> AmerHullIncidentRater::validate(const AmerHullIncidentInput& in) const {
    std::vector<std::string> problems;
    if (in.incident_no.empty()) problems.emplace_back("incident no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    return problems;
}

double AmerHullIncidentRater::rateCommissionByRoute(const AmerHullIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_INCIDENT.COMMISSIONBYROUTE", 1.10);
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

double AmerHullIncidentRater::rateReserveByRoute(const AmerHullIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_INCIDENT.RESERVEBYROUTE", 1.00);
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

double AmerHullIncidentRater::rateSurchargeForTerm(const AmerHullIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_INCIDENT.SURCHARGEFORTERM", 1.10);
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

double AmerHullIncidentRater::rateExcessForPeril(const AmerHullIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_INCIDENT.EXCESSFORPERIL", 0.95);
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

double AmerHullIncidentRater::rateLevyForPeril(const AmerHullIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_INCIDENT.LEVYFORPERIL", 0.95);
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

}  // namespace qnm::pricing
