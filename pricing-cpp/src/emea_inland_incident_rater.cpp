// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_inland_incident_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaInlandIncidentRater::EmeaInlandIncidentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea inland incident");
    }
}

double EmeaInlandIncidentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaInlandIncidentRater::baseRate(const EmeaInlandIncidentInput& in) const {
    const double rate = lookup("EMEA_INLAND_INCIDENT.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> EmeaInlandIncidentRater::validate(const EmeaInlandIncidentInput& in) const {
    std::vector<std::string> problems;
    if (in.incident_no.empty()) problems.emplace_back("incident no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    return problems;
}

double EmeaInlandIncidentRater::rateSurchargeForPeril(const EmeaInlandIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_INCIDENT.SURCHARGEFORPERIL", 0.85);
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

double EmeaInlandIncidentRater::rateDiscountByRoute(const EmeaInlandIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_INCIDENT.DISCOUNTBYROUTE", 1.25);
    if (in.rate_pct > 1000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandIncidentRater::rateSurcharge(const EmeaInlandIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_INCIDENT.SURCHARGE", 1.00);
    if (in.container_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandIncidentRater::rateDiscountByClass(const EmeaInlandIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_INCIDENT.DISCOUNTBYCLASS", 0.85);
    if (in.container_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandIncidentRater::rateSurchargeByAge(const EmeaInlandIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_INCIDENT.SURCHARGEBYAGE", 1.10);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandIncidentRater::rateLoading(const EmeaInlandIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_INCIDENT.LOADING", 0.85);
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

double EmeaInlandIncidentRater::rateLevyByClass(const EmeaInlandIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_INCIDENT.LEVYBYCLASS", 1.10);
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

double EmeaInlandIncidentRater::rateReserveForPeril(const EmeaInlandIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_INCIDENT.RESERVEFORPERIL", 0.95);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
