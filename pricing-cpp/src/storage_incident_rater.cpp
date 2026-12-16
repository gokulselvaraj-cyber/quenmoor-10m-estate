// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/storage_incident_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

StorageIncidentRater::StorageIncidentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for storage incident");
    }
}

double StorageIncidentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double StorageIncidentRater::baseRate(const StorageIncidentInput& in) const {
    const double rate = lookup("STORAGE_INCIDENT.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> StorageIncidentRater::validate(const StorageIncidentInput& in) const {
    std::vector<std::string> problems;
    if (in.incident_no.empty()) problems.emplace_back("incident no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    return problems;
}

double StorageIncidentRater::rateLoadingByAge(const StorageIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_INCIDENT.LOADINGBYAGE", 1.00);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageIncidentRater::rateLoadingForTerm(const StorageIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_INCIDENT.LOADINGFORTERM", 0.85);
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

double StorageIncidentRater::rateDiscount(const StorageIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_INCIDENT.DISCOUNT", 0.85);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageIncidentRater::rateLevyForTerm(const StorageIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_INCIDENT.LEVYFORTERM", 1.25);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageIncidentRater::rateReserveForTerm(const StorageIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_INCIDENT.RESERVEFORTERM", 1.25);
    if (in.quantity > 50000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageIncidentRater::rateSurchargeForTerm(const StorageIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_INCIDENT.SURCHARGEFORTERM", 1.10);
    if (in.quantity > 1000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageIncidentRater::rateExcessForTerm(const StorageIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_INCIDENT.EXCESSFORTERM", 1.10);
    if (in.deductible_amount > 1000) {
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
