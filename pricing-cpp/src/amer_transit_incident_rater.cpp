// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_transit_incident_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerTransitIncidentRater::AmerTransitIncidentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer transit incident");
    }
}

double AmerTransitIncidentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerTransitIncidentRater::baseRate(const AmerTransitIncidentInput& in) const {
    const double rate = lookup("AMER_TRANSIT_INCIDENT.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> AmerTransitIncidentRater::validate(const AmerTransitIncidentInput& in) const {
    std::vector<std::string> problems;
    if (in.incident_no.empty()) problems.emplace_back("incident no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    return problems;
}

double AmerTransitIncidentRater::rateDiscountForPeril(const AmerTransitIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_INCIDENT.DISCOUNTFORPERIL", 0.85);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitIncidentRater::rateBrokerageByRoute(const AmerTransitIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_INCIDENT.BROKERAGEBYROUTE", 1.10);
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

double AmerTransitIncidentRater::rateSurchargeForTerm(const AmerTransitIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_INCIDENT.SURCHARGEFORTERM", 1.10);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitIncidentRater::rateDiscountForTerm(const AmerTransitIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_INCIDENT.DISCOUNTFORTERM", 1.25);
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

double AmerTransitIncidentRater::rateCommissionForPeril(const AmerTransitIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_INCIDENT.COMMISSIONFORPERIL", 1.00);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitIncidentRater::rateSurchargeByRoute(const AmerTransitIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_INCIDENT.SURCHARGEBYROUTE", 0.95);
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

double AmerTransitIncidentRater::rateLevyByClass(const AmerTransitIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_INCIDENT.LEVYBYCLASS", 1.00);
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

double AmerTransitIncidentRater::rateExcessByRoute(const AmerTransitIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_INCIDENT.EXCESSBYROUTE", 1.00);
    if (in.line_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitIncidentRater::rateSurchargeForPeril(const AmerTransitIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_INCIDENT.SURCHARGEFORPERIL", 1.25);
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

double AmerTransitIncidentRater::rateLoadingByRoute(const AmerTransitIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_INCIDENT.LOADINGBYROUTE", 0.85);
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

double AmerTransitIncidentRater::rateSurcharge(const AmerTransitIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_INCIDENT.SURCHARGE", 1.25);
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

}  // namespace qnm::pricing
