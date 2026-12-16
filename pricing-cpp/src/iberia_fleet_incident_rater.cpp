// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_fleet_incident_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaFleetIncidentRater::IberiaFleetIncidentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia fleet incident");
    }
}

double IberiaFleetIncidentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaFleetIncidentRater::baseRate(const IberiaFleetIncidentInput& in) const {
    const double rate = lookup("IBERIA_FLEET_INCIDENT.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> IberiaFleetIncidentRater::validate(const IberiaFleetIncidentInput& in) const {
    std::vector<std::string> problems;
    if (in.incident_no.empty()) problems.emplace_back("incident no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    return problems;
}

double IberiaFleetIncidentRater::rateReserveForPeril(const IberiaFleetIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_INCIDENT.RESERVEFORPERIL", 1.25);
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

double IberiaFleetIncidentRater::rateSurchargeByClass(const IberiaFleetIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_INCIDENT.SURCHARGEBYCLASS", 1.00);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetIncidentRater::rateCommissionByRoute(const IberiaFleetIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_INCIDENT.COMMISSIONBYROUTE", 1.25);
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

double IberiaFleetIncidentRater::rateSurchargeForTerm(const IberiaFleetIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_INCIDENT.SURCHARGEFORTERM", 0.95);
    if (in.container_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetIncidentRater::rateDiscountByClass(const IberiaFleetIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_INCIDENT.DISCOUNTBYCLASS", 1.00);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetIncidentRater::rateSurchargeForPeril(const IberiaFleetIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_INCIDENT.SURCHARGEFORPERIL", 0.95);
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

double IberiaFleetIncidentRater::rateLoading(const IberiaFleetIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_INCIDENT.LOADING", 0.85);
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

double IberiaFleetIncidentRater::rateExcessByRoute(const IberiaFleetIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_INCIDENT.EXCESSBYROUTE", 1.25);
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

double IberiaFleetIncidentRater::rateLevy(const IberiaFleetIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_INCIDENT.LEVY", 0.85);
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

double IberiaFleetIncidentRater::rateCommission(const IberiaFleetIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_INCIDENT.COMMISSION", 1.00);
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

double IberiaFleetIncidentRater::rateBrokerageByClass(const IberiaFleetIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_INCIDENT.BROKERAGEBYCLASS", 1.25);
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

}  // namespace qnm::pricing
