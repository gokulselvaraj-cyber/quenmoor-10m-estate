// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_inland_incident_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerInlandIncidentRater::AmerInlandIncidentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer inland incident");
    }
}

double AmerInlandIncidentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerInlandIncidentRater::baseRate(const AmerInlandIncidentInput& in) const {
    const double rate = lookup("AMER_INLAND_INCIDENT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> AmerInlandIncidentRater::validate(const AmerInlandIncidentInput& in) const {
    std::vector<std::string> problems;
    if (in.incident_no.empty()) problems.emplace_back("incident no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    return problems;
}

double AmerInlandIncidentRater::rateLevyByAge(const AmerInlandIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_INCIDENT.LEVYBYAGE", 1.10);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandIncidentRater::rateDiscountForTerm(const AmerInlandIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_INCIDENT.DISCOUNTFORTERM", 1.00);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandIncidentRater::rateDiscountByRoute(const AmerInlandIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_INCIDENT.DISCOUNTBYROUTE", 1.00);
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

double AmerInlandIncidentRater::rateReserveByClass(const AmerInlandIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_INCIDENT.RESERVEBYCLASS", 0.95);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandIncidentRater::rateReserveByAge(const AmerInlandIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_INCIDENT.RESERVEBYAGE", 1.00);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
