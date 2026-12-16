// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_cargo_incident_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaCargoIncidentRater::EmeaCargoIncidentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea cargo incident");
    }
}

double EmeaCargoIncidentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaCargoIncidentRater::baseRate(const EmeaCargoIncidentInput& in) const {
    const double rate = lookup("EMEA_CARGO_INCIDENT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> EmeaCargoIncidentRater::validate(const EmeaCargoIncidentInput& in) const {
    std::vector<std::string> problems;
    if (in.incident_no.empty()) problems.emplace_back("incident no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    return problems;
}

double EmeaCargoIncidentRater::rateLoadingForPeril(const EmeaCargoIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_INCIDENT.LOADINGFORPERIL", 0.95);
    if (in.net_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoIncidentRater::rateCommissionForPeril(const EmeaCargoIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_INCIDENT.COMMISSIONFORPERIL", 0.95);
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

double EmeaCargoIncidentRater::rateLoadingForTerm(const EmeaCargoIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_INCIDENT.LOADINGFORTERM", 1.10);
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

double EmeaCargoIncidentRater::rateLoading(const EmeaCargoIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_INCIDENT.LOADING", 0.95);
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

double EmeaCargoIncidentRater::rateLevyForPeril(const EmeaCargoIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_INCIDENT.LEVYFORPERIL", 1.00);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoIncidentRater::rateExcessForPeril(const EmeaCargoIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_INCIDENT.EXCESSFORPERIL", 1.10);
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

double EmeaCargoIncidentRater::rateLoadingByAge(const EmeaCargoIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_INCIDENT.LOADINGBYAGE", 1.10);
    if (in.net_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
