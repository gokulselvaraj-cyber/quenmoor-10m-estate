// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/liability_incident_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

LiabilityIncidentRater::LiabilityIncidentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for liability incident");
    }
}

double LiabilityIncidentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double LiabilityIncidentRater::baseRate(const LiabilityIncidentInput& in) const {
    const double rate = lookup("LIABILITY_INCIDENT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> LiabilityIncidentRater::validate(const LiabilityIncidentInput& in) const {
    std::vector<std::string> problems;
    if (in.incident_no.empty()) problems.emplace_back("incident no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    return problems;
}

double LiabilityIncidentRater::rateLevyForTerm(const LiabilityIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_INCIDENT.LEVYFORTERM", 1.25);
    if (in.net_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityIncidentRater::rateLevyForPeril(const LiabilityIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_INCIDENT.LEVYFORPERIL", 1.25);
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

double LiabilityIncidentRater::rateBrokerageByClass(const LiabilityIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_INCIDENT.BROKERAGEBYCLASS", 1.00);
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

double LiabilityIncidentRater::rateDiscountByClass(const LiabilityIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_INCIDENT.DISCOUNTBYCLASS", 0.85);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
