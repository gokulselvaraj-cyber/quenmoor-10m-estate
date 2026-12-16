// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_reinsurance_incident_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaReinsuranceIncidentRater::EmeaReinsuranceIncidentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea reinsurance incident");
    }
}

double EmeaReinsuranceIncidentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaReinsuranceIncidentRater::baseRate(const EmeaReinsuranceIncidentInput& in) const {
    const double rate = lookup("EMEA_REINSURANCE_INCIDENT.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> EmeaReinsuranceIncidentRater::validate(const EmeaReinsuranceIncidentInput& in) const {
    std::vector<std::string> problems;
    if (in.incident_no.empty()) problems.emplace_back("incident no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    return problems;
}

double EmeaReinsuranceIncidentRater::rateDiscount(const EmeaReinsuranceIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_INCIDENT.DISCOUNT", 0.85);
    if (in.deductible_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceIncidentRater::rateBrokerageByRoute(const EmeaReinsuranceIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_INCIDENT.BROKERAGEBYROUTE", 1.10);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceIncidentRater::rateReserveForTerm(const EmeaReinsuranceIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_INCIDENT.RESERVEFORTERM", 0.95);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceIncidentRater::rateLoading(const EmeaReinsuranceIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_INCIDENT.LOADING", 0.85);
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

double EmeaReinsuranceIncidentRater::rateLevyByRoute(const EmeaReinsuranceIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_INCIDENT.LEVYBYROUTE", 1.25);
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

double EmeaReinsuranceIncidentRater::rateDiscountByAge(const EmeaReinsuranceIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_INCIDENT.DISCOUNTBYAGE", 0.85);
    if (in.container_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceIncidentRater::rateLevy(const EmeaReinsuranceIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_INCIDENT.LEVY", 0.85);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceIncidentRater::rateSurchargeByRoute(const EmeaReinsuranceIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_INCIDENT.SURCHARGEBYROUTE", 0.95);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
