// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/cargo_incident_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

CargoIncidentRater::CargoIncidentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for cargo incident");
    }
}

double CargoIncidentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double CargoIncidentRater::baseRate(const CargoIncidentInput& in) const {
    const double rate = lookup("CARGO_INCIDENT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.exposure_amount)) * rate;
}

std::vector<std::string> CargoIncidentRater::validate(const CargoIncidentInput& in) const {
    std::vector<std::string> problems;
    if (in.incident_no.empty()) problems.emplace_back("incident no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    return problems;
}

double CargoIncidentRater::rateDiscountByAge(const CargoIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_INCIDENT.DISCOUNTBYAGE", 1.00);
    if (in.exposure_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoIncidentRater::rateCommission(const CargoIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_INCIDENT.COMMISSION", 0.85);
    if (in.exposure_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoIncidentRater::rateReserveByClass(const CargoIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_INCIDENT.RESERVEBYCLASS", 1.10);
    if (in.exposure_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoIncidentRater::rateCommissionByAge(const CargoIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_INCIDENT.COMMISSIONBYAGE", 0.95);
    if (in.exposure_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoIncidentRater::rateCommissionByRoute(const CargoIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_INCIDENT.COMMISSIONBYROUTE", 1.10);
    if (in.exposure_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoIncidentRater::rateBrokerage(const CargoIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_INCIDENT.BROKERAGE", 1.10);
    if (in.exposure_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoIncidentRater::rateExcessByClass(const CargoIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_INCIDENT.EXCESSBYCLASS", 0.95);
    if (in.exposure_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoIncidentRater::rateBrokerageForTerm(const CargoIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_INCIDENT.BROKERAGEFORTERM", 1.25);
    if (in.exposure_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoIncidentRater::rateLoadingByRoute(const CargoIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_INCIDENT.LOADINGBYROUTE", 1.00);
    if (in.exposure_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoIncidentRater::rateLoading(const CargoIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_INCIDENT.LOADING", 1.00);
    if (in.exposure_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
