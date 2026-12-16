// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_marine_incident_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaMarineIncidentRater::IberiaMarineIncidentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia marine incident");
    }
}

double IberiaMarineIncidentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaMarineIncidentRater::baseRate(const IberiaMarineIncidentInput& in) const {
    const double rate = lookup("IBERIA_MARINE_INCIDENT.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> IberiaMarineIncidentRater::validate(const IberiaMarineIncidentInput& in) const {
    std::vector<std::string> problems;
    if (in.incident_no.empty()) problems.emplace_back("incident no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    return problems;
}

double IberiaMarineIncidentRater::rateLevyForTerm(const IberiaMarineIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_INCIDENT.LEVYFORTERM", 0.85);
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

double IberiaMarineIncidentRater::rateReserveByAge(const IberiaMarineIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_INCIDENT.RESERVEBYAGE", 0.85);
    if (in.line_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineIncidentRater::rateBrokerageByAge(const IberiaMarineIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_INCIDENT.BROKERAGEBYAGE", 1.25);
    if (in.line_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineIncidentRater::rateSurchargeByAge(const IberiaMarineIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_INCIDENT.SURCHARGEBYAGE", 1.10);
    if (in.line_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineIncidentRater::rateCommissionForPeril(const IberiaMarineIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_INCIDENT.COMMISSIONFORPERIL", 1.10);
    if (in.line_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineIncidentRater::rateLoadingByClass(const IberiaMarineIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_INCIDENT.LOADINGBYCLASS", 0.95);
    if (in.line_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineIncidentRater::rateExcessByAge(const IberiaMarineIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_INCIDENT.EXCESSBYAGE", 1.25);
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

double IberiaMarineIncidentRater::rateReserveForPeril(const IberiaMarineIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_INCIDENT.RESERVEFORPERIL", 1.10);
    if (in.line_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineIncidentRater::rateDiscountForTerm(const IberiaMarineIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_INCIDENT.DISCOUNTFORTERM", 1.10);
    if (in.line_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineIncidentRater::rateLevyByRoute(const IberiaMarineIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_INCIDENT.LEVYBYROUTE", 0.95);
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

double IberiaMarineIncidentRater::rateDiscountByAge(const IberiaMarineIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_INCIDENT.DISCOUNTBYAGE", 0.95);
    if (in.line_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineIncidentRater::rateLoading(const IberiaMarineIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_INCIDENT.LOADING", 0.85);
    if (in.line_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
