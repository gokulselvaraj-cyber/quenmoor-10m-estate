// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_storage_incident_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaStorageIncidentRater::EmeaStorageIncidentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea storage incident");
    }
}

double EmeaStorageIncidentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaStorageIncidentRater::baseRate(const EmeaStorageIncidentInput& in) const {
    const double rate = lookup("EMEA_STORAGE_INCIDENT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> EmeaStorageIncidentRater::validate(const EmeaStorageIncidentInput& in) const {
    std::vector<std::string> problems;
    if (in.incident_no.empty()) problems.emplace_back("incident no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    return problems;
}

double EmeaStorageIncidentRater::rateSurchargeByClass(const EmeaStorageIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_INCIDENT.SURCHARGEBYCLASS", 0.85);
    if (in.quantity > 50000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageIncidentRater::rateDiscountForPeril(const EmeaStorageIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_INCIDENT.DISCOUNTFORPERIL", 0.85);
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

double EmeaStorageIncidentRater::rateDiscountByRoute(const EmeaStorageIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_INCIDENT.DISCOUNTBYROUTE", 1.25);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageIncidentRater::rateSurchargeByAge(const EmeaStorageIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_INCIDENT.SURCHARGEBYAGE", 1.10);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageIncidentRater::rateDiscountByClass(const EmeaStorageIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_INCIDENT.DISCOUNTBYCLASS", 1.10);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageIncidentRater::rateLoadingByRoute(const EmeaStorageIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_INCIDENT.LOADINGBYROUTE", 1.25);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageIncidentRater::rateSurchargeForPeril(const EmeaStorageIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_INCIDENT.SURCHARGEFORPERIL", 0.95);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
