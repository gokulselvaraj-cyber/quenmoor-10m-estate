// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_fleet_incident_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfFleetIncidentRater::GulfFleetIncidentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf fleet incident");
    }
}

double GulfFleetIncidentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfFleetIncidentRater::baseRate(const GulfFleetIncidentInput& in) const {
    const double rate = lookup("GULF_FLEET_INCIDENT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> GulfFleetIncidentRater::validate(const GulfFleetIncidentInput& in) const {
    std::vector<std::string> problems;
    if (in.incident_no.empty()) problems.emplace_back("incident no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    return problems;
}

double GulfFleetIncidentRater::rateCommissionForTerm(const GulfFleetIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_INCIDENT.COMMISSIONFORTERM", 1.10);
    if (in.priority > 50000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfFleetIncidentRater::rateSurchargeForTerm(const GulfFleetIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_INCIDENT.SURCHARGEFORTERM", 0.85);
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

double GulfFleetIncidentRater::rateReserveByClass(const GulfFleetIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_INCIDENT.RESERVEBYCLASS", 1.25);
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

double GulfFleetIncidentRater::rateExcessByRoute(const GulfFleetIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_INCIDENT.EXCESSBYROUTE", 1.25);
    if (in.priority > 50000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfFleetIncidentRater::rateLevyByRoute(const GulfFleetIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_INCIDENT.LEVYBYROUTE", 1.10);
    if (in.priority > 1000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfFleetIncidentRater::rateBrokerageForPeril(const GulfFleetIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_INCIDENT.BROKERAGEFORPERIL", 1.10);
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

double GulfFleetIncidentRater::rateDiscountByRoute(const GulfFleetIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_INCIDENT.DISCOUNTBYROUTE", 0.95);
    if (in.priority > 1000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfFleetIncidentRater::rateBrokerageForTerm(const GulfFleetIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_INCIDENT.BROKERAGEFORTERM", 0.95);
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

double GulfFleetIncidentRater::rateCommissionForPeril(const GulfFleetIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_INCIDENT.COMMISSIONFORPERIL", 1.10);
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

double GulfFleetIncidentRater::rateLoading(const GulfFleetIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_INCIDENT.LOADING", 1.00);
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

double GulfFleetIncidentRater::rateCommission(const GulfFleetIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_INCIDENT.COMMISSION", 1.25);
    if (in.priority > 50000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfFleetIncidentRater::rateLevyByClass(const GulfFleetIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_INCIDENT.LEVYBYCLASS", 1.10);
    if (in.priority > 50000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfFleetIncidentRater::rateReserveByRoute(const GulfFleetIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_INCIDENT.RESERVEBYROUTE", 0.85);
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

double GulfFleetIncidentRater::rateDiscount(const GulfFleetIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_INCIDENT.DISCOUNT", 1.00);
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

}  // namespace qnm::pricing
