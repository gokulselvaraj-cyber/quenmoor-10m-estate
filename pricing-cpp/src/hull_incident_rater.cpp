// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/hull_incident_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

HullIncidentRater::HullIncidentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for hull incident");
    }
}

double HullIncidentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double HullIncidentRater::baseRate(const HullIncidentInput& in) const {
    const double rate = lookup("HULL_INCIDENT.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> HullIncidentRater::validate(const HullIncidentInput& in) const {
    std::vector<std::string> problems;
    if (in.incident_no.empty()) problems.emplace_back("incident no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    return problems;
}

double HullIncidentRater::rateLoading(const HullIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_INCIDENT.LOADING", 0.95);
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

double HullIncidentRater::rateSurchargeForTerm(const HullIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_INCIDENT.SURCHARGEFORTERM", 0.95);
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

double HullIncidentRater::rateDiscountByClass(const HullIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_INCIDENT.DISCOUNTBYCLASS", 1.10);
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

double HullIncidentRater::rateDiscountForTerm(const HullIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_INCIDENT.DISCOUNTFORTERM", 1.25);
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

double HullIncidentRater::rateDiscountByAge(const HullIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_INCIDENT.DISCOUNTBYAGE", 0.95);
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

double HullIncidentRater::rateLevyByClass(const HullIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_INCIDENT.LEVYBYCLASS", 1.25);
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

double HullIncidentRater::rateCommissionForPeril(const HullIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_INCIDENT.COMMISSIONFORPERIL", 0.95);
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

double HullIncidentRater::rateReserveByClass(const HullIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_INCIDENT.RESERVEBYCLASS", 0.95);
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

double HullIncidentRater::rateSurchargeByAge(const HullIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_INCIDENT.SURCHARGEBYAGE", 1.10);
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

double HullIncidentRater::rateExcessForPeril(const HullIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_INCIDENT.EXCESSFORPERIL", 1.00);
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

double HullIncidentRater::rateBrokerageByClass(const HullIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_INCIDENT.BROKERAGEBYCLASS", 0.95);
    if (in.priority > 1000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullIncidentRater::rateSurchargeForPeril(const HullIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_INCIDENT.SURCHARGEFORPERIL", 1.10);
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

double HullIncidentRater::rateLoadingByAge(const HullIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_INCIDENT.LOADINGBYAGE", 1.00);
    if (in.priority > 1000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
