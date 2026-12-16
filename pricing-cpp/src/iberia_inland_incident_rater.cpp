// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_inland_incident_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaInlandIncidentRater::IberiaInlandIncidentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia inland incident");
    }
}

double IberiaInlandIncidentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaInlandIncidentRater::baseRate(const IberiaInlandIncidentInput& in) const {
    const double rate = lookup("IBERIA_INLAND_INCIDENT.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> IberiaInlandIncidentRater::validate(const IberiaInlandIncidentInput& in) const {
    std::vector<std::string> problems;
    if (in.incident_no.empty()) problems.emplace_back("incident no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    return problems;
}

double IberiaInlandIncidentRater::rateLoadingByClass(const IberiaInlandIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_INCIDENT.LOADINGBYCLASS", 0.85);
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

double IberiaInlandIncidentRater::rateLoadingForPeril(const IberiaInlandIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_INCIDENT.LOADINGFORPERIL", 1.25);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandIncidentRater::rateSurchargeByRoute(const IberiaInlandIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_INCIDENT.SURCHARGEBYROUTE", 1.00);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandIncidentRater::rateCommissionForTerm(const IberiaInlandIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_INCIDENT.COMMISSIONFORTERM", 1.00);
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

double IberiaInlandIncidentRater::rateDiscountForTerm(const IberiaInlandIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_INCIDENT.DISCOUNTFORTERM", 0.95);
    if (in.line_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
