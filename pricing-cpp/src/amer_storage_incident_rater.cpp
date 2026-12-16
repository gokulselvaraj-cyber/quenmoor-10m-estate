// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_storage_incident_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerStorageIncidentRater::AmerStorageIncidentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer storage incident");
    }
}

double AmerStorageIncidentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerStorageIncidentRater::baseRate(const AmerStorageIncidentInput& in) const {
    const double rate = lookup("AMER_STORAGE_INCIDENT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> AmerStorageIncidentRater::validate(const AmerStorageIncidentInput& in) const {
    std::vector<std::string> problems;
    if (in.incident_no.empty()) problems.emplace_back("incident no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    return problems;
}

double AmerStorageIncidentRater::rateLevyForTerm(const AmerStorageIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_INCIDENT.LEVYFORTERM", 1.10);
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

double AmerStorageIncidentRater::rateExcessByClass(const AmerStorageIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_INCIDENT.EXCESSBYCLASS", 0.85);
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

double AmerStorageIncidentRater::rateReserveByRoute(const AmerStorageIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_INCIDENT.RESERVEBYROUTE", 1.25);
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

double AmerStorageIncidentRater::rateCommissionForPeril(const AmerStorageIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_INCIDENT.COMMISSIONFORPERIL", 1.00);
    if (in.container_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageIncidentRater::rateLoadingByClass(const AmerStorageIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_INCIDENT.LOADINGBYCLASS", 1.25);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageIncidentRater::rateBrokerageByClass(const AmerStorageIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_INCIDENT.BROKERAGEBYCLASS", 1.25);
    if (in.container_count > 25000000) {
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
