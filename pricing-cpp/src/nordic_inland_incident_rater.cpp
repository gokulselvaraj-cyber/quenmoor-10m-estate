// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_inland_incident_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicInlandIncidentRater::NordicInlandIncidentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic inland incident");
    }
}

double NordicInlandIncidentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicInlandIncidentRater::baseRate(const NordicInlandIncidentInput& in) const {
    const double rate = lookup("NORDIC_INLAND_INCIDENT.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> NordicInlandIncidentRater::validate(const NordicInlandIncidentInput& in) const {
    std::vector<std::string> problems;
    if (in.incident_no.empty()) problems.emplace_back("incident no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    return problems;
}

double NordicInlandIncidentRater::rateExcessForTerm(const NordicInlandIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_INCIDENT.EXCESSFORTERM", 0.95);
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

double NordicInlandIncidentRater::rateCommissionByAge(const NordicInlandIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_INCIDENT.COMMISSIONBYAGE", 0.85);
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

double NordicInlandIncidentRater::rateLoading(const NordicInlandIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_INCIDENT.LOADING", 0.95);
    if (in.container_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandIncidentRater::rateLevyByClass(const NordicInlandIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_INCIDENT.LEVYBYCLASS", 0.95);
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

double NordicInlandIncidentRater::rateDiscountByRoute(const NordicInlandIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_INCIDENT.DISCOUNTBYROUTE", 1.10);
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

double NordicInlandIncidentRater::rateCommissionByClass(const NordicInlandIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_INCIDENT.COMMISSIONBYCLASS", 0.95);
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

double NordicInlandIncidentRater::rateReserveForTerm(const NordicInlandIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_INCIDENT.RESERVEFORTERM", 1.10);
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

double NordicInlandIncidentRater::rateSurcharge(const NordicInlandIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_INCIDENT.SURCHARGE", 1.10);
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

double NordicInlandIncidentRater::rateDiscountForPeril(const NordicInlandIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_INCIDENT.DISCOUNTFORPERIL", 0.85);
    if (in.line_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandIncidentRater::rateCommissionByRoute(const NordicInlandIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_INCIDENT.COMMISSIONBYROUTE", 0.95);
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

double NordicInlandIncidentRater::rateSurchargeForTerm(const NordicInlandIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_INCIDENT.SURCHARGEFORTERM", 0.85);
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

double NordicInlandIncidentRater::rateBrokerageByRoute(const NordicInlandIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_INCIDENT.BROKERAGEBYROUTE", 1.10);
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

}  // namespace qnm::pricing
