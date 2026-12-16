// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_fleet_incident_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerFleetIncidentRater::AmerFleetIncidentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer fleet incident");
    }
}

double AmerFleetIncidentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerFleetIncidentRater::baseRate(const AmerFleetIncidentInput& in) const {
    const double rate = lookup("AMER_FLEET_INCIDENT.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> AmerFleetIncidentRater::validate(const AmerFleetIncidentInput& in) const {
    std::vector<std::string> problems;
    if (in.incident_no.empty()) problems.emplace_back("incident no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    return problems;
}

double AmerFleetIncidentRater::rateExcess(const AmerFleetIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_INCIDENT.EXCESS", 1.25);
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

double AmerFleetIncidentRater::rateBrokerageByClass(const AmerFleetIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_INCIDENT.BROKERAGEBYCLASS", 1.25);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetIncidentRater::rateReserveForTerm(const AmerFleetIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_INCIDENT.RESERVEFORTERM", 0.85);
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

double AmerFleetIncidentRater::rateDiscountForTerm(const AmerFleetIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_INCIDENT.DISCOUNTFORTERM", 1.10);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetIncidentRater::rateSurchargeByRoute(const AmerFleetIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_INCIDENT.SURCHARGEBYROUTE", 1.00);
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

double AmerFleetIncidentRater::rateExcessByRoute(const AmerFleetIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_INCIDENT.EXCESSBYROUTE", 0.85);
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

double AmerFleetIncidentRater::rateReserve(const AmerFleetIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_INCIDENT.RESERVE", 0.95);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetIncidentRater::rateBrokerageByRoute(const AmerFleetIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_INCIDENT.BROKERAGEBYROUTE", 1.10);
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

double AmerFleetIncidentRater::rateExcessForTerm(const AmerFleetIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_INCIDENT.EXCESSFORTERM", 1.25);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetIncidentRater::rateCommissionForPeril(const AmerFleetIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_INCIDENT.COMMISSIONFORPERIL", 1.25);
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

double AmerFleetIncidentRater::rateLevyByClass(const AmerFleetIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_INCIDENT.LEVYBYCLASS", 1.00);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetIncidentRater::rateLevy(const AmerFleetIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_INCIDENT.LEVY", 1.25);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetIncidentRater::rateSurchargeForPeril(const AmerFleetIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_INCIDENT.SURCHARGEFORPERIL", 0.85);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetIncidentRater::rateReserveByRoute(const AmerFleetIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_INCIDENT.RESERVEBYROUTE", 0.95);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
