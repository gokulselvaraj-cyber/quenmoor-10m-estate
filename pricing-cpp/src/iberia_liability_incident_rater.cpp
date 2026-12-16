// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_liability_incident_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaLiabilityIncidentRater::IberiaLiabilityIncidentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia liability incident");
    }
}

double IberiaLiabilityIncidentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaLiabilityIncidentRater::baseRate(const IberiaLiabilityIncidentInput& in) const {
    const double rate = lookup("IBERIA_LIABILITY_INCIDENT.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> IberiaLiabilityIncidentRater::validate(const IberiaLiabilityIncidentInput& in) const {
    std::vector<std::string> problems;
    if (in.incident_no.empty()) problems.emplace_back("incident no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    return problems;
}

double IberiaLiabilityIncidentRater::rateCommissionByClass(const IberiaLiabilityIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_INCIDENT.COMMISSIONBYCLASS", 0.85);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityIncidentRater::rateLevyByAge(const IberiaLiabilityIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_INCIDENT.LEVYBYAGE", 1.25);
    if (in.container_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityIncidentRater::rateReserve(const IberiaLiabilityIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_INCIDENT.RESERVE", 0.85);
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

double IberiaLiabilityIncidentRater::rateLevyByRoute(const IberiaLiabilityIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_INCIDENT.LEVYBYROUTE", 0.85);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityIncidentRater::rateLoading(const IberiaLiabilityIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_INCIDENT.LOADING", 0.85);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityIncidentRater::rateSurchargeByRoute(const IberiaLiabilityIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_INCIDENT.SURCHARGEBYROUTE", 1.10);
    if (in.net_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityIncidentRater::rateBrokerageForPeril(const IberiaLiabilityIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_INCIDENT.BROKERAGEFORPERIL", 0.95);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
