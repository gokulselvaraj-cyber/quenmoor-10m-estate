// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_marine_incident_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicMarineIncidentRater::NordicMarineIncidentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic marine incident");
    }
}

double NordicMarineIncidentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicMarineIncidentRater::baseRate(const NordicMarineIncidentInput& in) const {
    const double rate = lookup("NORDIC_MARINE_INCIDENT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> NordicMarineIncidentRater::validate(const NordicMarineIncidentInput& in) const {
    std::vector<std::string> problems;
    if (in.incident_no.empty()) problems.emplace_back("incident no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    return problems;
}

double NordicMarineIncidentRater::rateExcessForPeril(const NordicMarineIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_INCIDENT.EXCESSFORPERIL", 1.10);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineIncidentRater::rateDiscountByClass(const NordicMarineIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_INCIDENT.DISCOUNTBYCLASS", 0.95);
    if (in.sum_insured > 25000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineIncidentRater::rateSurchargeForTerm(const NordicMarineIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_INCIDENT.SURCHARGEFORTERM", 0.95);
    if (in.sum_insured > 1000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineIncidentRater::rateLoadingForPeril(const NordicMarineIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_INCIDENT.LOADINGFORPERIL", 1.00);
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

double NordicMarineIncidentRater::rateExcessForTerm(const NordicMarineIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_INCIDENT.EXCESSFORTERM", 0.95);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineIncidentRater::rateLevyForTerm(const NordicMarineIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_INCIDENT.LEVYFORTERM", 1.25);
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

double NordicMarineIncidentRater::rateLevyByClass(const NordicMarineIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_INCIDENT.LEVYBYCLASS", 0.95);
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

double NordicMarineIncidentRater::rateDiscountByRoute(const NordicMarineIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_INCIDENT.DISCOUNTBYROUTE", 0.95);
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

double NordicMarineIncidentRater::rateSurcharge(const NordicMarineIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_INCIDENT.SURCHARGE", 0.85);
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

double NordicMarineIncidentRater::rateBrokerageForPeril(const NordicMarineIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_INCIDENT.BROKERAGEFORPERIL", 0.85);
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

double NordicMarineIncidentRater::rateCommissionForTerm(const NordicMarineIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_INCIDENT.COMMISSIONFORTERM", 1.25);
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

}  // namespace qnm::pricing
