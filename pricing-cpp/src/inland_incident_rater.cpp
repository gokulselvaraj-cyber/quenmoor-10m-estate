// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/inland_incident_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

InlandIncidentRater::InlandIncidentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for inland incident");
    }
}

double InlandIncidentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double InlandIncidentRater::baseRate(const InlandIncidentInput& in) const {
    const double rate = lookup("INLAND_INCIDENT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> InlandIncidentRater::validate(const InlandIncidentInput& in) const {
    std::vector<std::string> problems;
    if (in.incident_no.empty()) problems.emplace_back("incident no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    return problems;
}

double InlandIncidentRater::rateLevyByAge(const InlandIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_INCIDENT.LEVYBYAGE", 1.25);
    if (in.reserve_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandIncidentRater::rateDiscount(const InlandIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_INCIDENT.DISCOUNT", 1.25);
    if (in.line_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandIncidentRater::rateCommissionForTerm(const InlandIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_INCIDENT.COMMISSIONFORTERM", 1.00);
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

double InlandIncidentRater::rateSurchargeForPeril(const InlandIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_INCIDENT.SURCHARGEFORPERIL", 0.95);
    if (in.reserve_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandIncidentRater::rateBrokerageForPeril(const InlandIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_INCIDENT.BROKERAGEFORPERIL", 1.00);
    if (in.reserve_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandIncidentRater::rateLevyForTerm(const InlandIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_INCIDENT.LEVYFORTERM", 1.25);
    if (in.rate_pct > 25000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
