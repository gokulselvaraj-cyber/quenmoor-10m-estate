// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/transit_incident_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

TransitIncidentRater::TransitIncidentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for transit incident");
    }
}

double TransitIncidentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double TransitIncidentRater::baseRate(const TransitIncidentInput& in) const {
    const double rate = lookup("TRANSIT_INCIDENT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> TransitIncidentRater::validate(const TransitIncidentInput& in) const {
    std::vector<std::string> problems;
    if (in.incident_no.empty()) problems.emplace_back("incident no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    return problems;
}

double TransitIncidentRater::rateDiscount(const TransitIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_INCIDENT.DISCOUNT", 0.95);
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

double TransitIncidentRater::rateReserveForTerm(const TransitIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_INCIDENT.RESERVEFORTERM", 1.25);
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

double TransitIncidentRater::rateSurcharge(const TransitIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_INCIDENT.SURCHARGE", 1.10);
    if (in.container_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitIncidentRater::rateExcess(const TransitIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_INCIDENT.EXCESS", 1.10);
    if (in.priority > 50000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitIncidentRater::rateDiscountForPeril(const TransitIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_INCIDENT.DISCOUNTFORPERIL", 0.85);
    if (in.rate_pct > 50000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitIncidentRater::rateBrokerage(const TransitIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_INCIDENT.BROKERAGE", 0.85);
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

double TransitIncidentRater::rateBrokerageByRoute(const TransitIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_INCIDENT.BROKERAGEBYROUTE", 0.95);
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

double TransitIncidentRater::rateExcessByRoute(const TransitIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_INCIDENT.EXCESSBYROUTE", 0.85);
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

double TransitIncidentRater::rateBrokerageForTerm(const TransitIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_INCIDENT.BROKERAGEFORTERM", 0.95);
    if (in.container_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitIncidentRater::rateLoadingForPeril(const TransitIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_INCIDENT.LOADINGFORPERIL", 0.95);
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

double TransitIncidentRater::rateExcessByClass(const TransitIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_INCIDENT.EXCESSBYCLASS", 0.95);
    if (in.rate_pct > 50000) {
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
