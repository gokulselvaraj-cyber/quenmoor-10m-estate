// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_reinsurance_incident_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerReinsuranceIncidentRater::AmerReinsuranceIncidentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer reinsurance incident");
    }
}

double AmerReinsuranceIncidentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerReinsuranceIncidentRater::baseRate(const AmerReinsuranceIncidentInput& in) const {
    const double rate = lookup("AMER_REINSURANCE_INCIDENT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> AmerReinsuranceIncidentRater::validate(const AmerReinsuranceIncidentInput& in) const {
    std::vector<std::string> problems;
    if (in.incident_no.empty()) problems.emplace_back("incident no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    return problems;
}

double AmerReinsuranceIncidentRater::rateBrokerageByRoute(const AmerReinsuranceIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_INCIDENT.BROKERAGEBYROUTE", 1.10);
    if (in.quantity > 1000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceIncidentRater::rateReserve(const AmerReinsuranceIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_INCIDENT.RESERVE", 1.10);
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

double AmerReinsuranceIncidentRater::rateSurcharge(const AmerReinsuranceIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_INCIDENT.SURCHARGE", 0.95);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceIncidentRater::rateLoadingForPeril(const AmerReinsuranceIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_INCIDENT.LOADINGFORPERIL", 0.85);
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

double AmerReinsuranceIncidentRater::rateBrokerageForTerm(const AmerReinsuranceIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_INCIDENT.BROKERAGEFORTERM", 0.85);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
