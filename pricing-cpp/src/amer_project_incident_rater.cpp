// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_project_incident_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerProjectIncidentRater::AmerProjectIncidentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer project incident");
    }
}

double AmerProjectIncidentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerProjectIncidentRater::baseRate(const AmerProjectIncidentInput& in) const {
    const double rate = lookup("AMER_PROJECT_INCIDENT.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> AmerProjectIncidentRater::validate(const AmerProjectIncidentInput& in) const {
    std::vector<std::string> problems;
    if (in.incident_no.empty()) problems.emplace_back("incident no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    return problems;
}

double AmerProjectIncidentRater::rateDiscount(const AmerProjectIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_INCIDENT.DISCOUNT", 1.10);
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

double AmerProjectIncidentRater::rateBrokerage(const AmerProjectIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_INCIDENT.BROKERAGE", 0.85);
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

double AmerProjectIncidentRater::rateReserveForPeril(const AmerProjectIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_INCIDENT.RESERVEFORPERIL", 0.95);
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

double AmerProjectIncidentRater::rateReserveByAge(const AmerProjectIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_INCIDENT.RESERVEBYAGE", 1.10);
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
