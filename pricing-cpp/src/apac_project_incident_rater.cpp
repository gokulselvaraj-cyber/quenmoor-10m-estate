// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_project_incident_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacProjectIncidentRater::ApacProjectIncidentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac project incident");
    }
}

double ApacProjectIncidentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacProjectIncidentRater::baseRate(const ApacProjectIncidentInput& in) const {
    const double rate = lookup("APAC_PROJECT_INCIDENT.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> ApacProjectIncidentRater::validate(const ApacProjectIncidentInput& in) const {
    std::vector<std::string> problems;
    if (in.incident_no.empty()) problems.emplace_back("incident no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    return problems;
}

double ApacProjectIncidentRater::rateExcessForTerm(const ApacProjectIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_INCIDENT.EXCESSFORTERM", 0.85);
    if (in.priority > 25000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectIncidentRater::rateReserveByAge(const ApacProjectIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_INCIDENT.RESERVEBYAGE", 1.10);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectIncidentRater::rateBrokerageForPeril(const ApacProjectIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_INCIDENT.BROKERAGEFORPERIL", 0.85);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectIncidentRater::rateSurchargeByClass(const ApacProjectIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_INCIDENT.SURCHARGEBYCLASS", 1.10);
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

double ApacProjectIncidentRater::rateReserveForPeril(const ApacProjectIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_INCIDENT.RESERVEFORPERIL", 1.25);
    if (in.priority > 1000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectIncidentRater::rateSurchargeByAge(const ApacProjectIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_INCIDENT.SURCHARGEBYAGE", 0.85);
    if (in.priority > 25000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectIncidentRater::rateLoadingForTerm(const ApacProjectIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_INCIDENT.LOADINGFORTERM", 1.00);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
