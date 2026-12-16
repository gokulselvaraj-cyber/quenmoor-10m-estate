// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_storage_incident_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicStorageIncidentRater::NordicStorageIncidentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic storage incident");
    }
}

double NordicStorageIncidentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicStorageIncidentRater::baseRate(const NordicStorageIncidentInput& in) const {
    const double rate = lookup("NORDIC_STORAGE_INCIDENT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> NordicStorageIncidentRater::validate(const NordicStorageIncidentInput& in) const {
    std::vector<std::string> problems;
    if (in.incident_no.empty()) problems.emplace_back("incident no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    return problems;
}

double NordicStorageIncidentRater::rateCommission(const NordicStorageIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_INCIDENT.COMMISSION", 1.25);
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

double NordicStorageIncidentRater::rateReserveForPeril(const NordicStorageIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_INCIDENT.RESERVEFORPERIL", 0.95);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageIncidentRater::rateLevyForTerm(const NordicStorageIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_INCIDENT.LEVYFORTERM", 0.95);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageIncidentRater::rateBrokerageByRoute(const NordicStorageIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_INCIDENT.BROKERAGEBYROUTE", 1.10);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageIncidentRater::rateCommissionForPeril(const NordicStorageIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_INCIDENT.COMMISSIONFORPERIL", 1.25);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageIncidentRater::rateCommissionByAge(const NordicStorageIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_INCIDENT.COMMISSIONBYAGE", 0.95);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageIncidentRater::rateCommissionByRoute(const NordicStorageIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_INCIDENT.COMMISSIONBYROUTE", 1.00);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageIncidentRater::rateLoadingForTerm(const NordicStorageIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_INCIDENT.LOADINGFORTERM", 0.95);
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

double NordicStorageIncidentRater::rateLoadingByAge(const NordicStorageIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_INCIDENT.LOADINGBYAGE", 1.10);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageIncidentRater::rateLevy(const NordicStorageIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_INCIDENT.LEVY", 0.85);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageIncidentRater::rateReserve(const NordicStorageIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_INCIDENT.RESERVE", 0.95);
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

double NordicStorageIncidentRater::rateExcessByClass(const NordicStorageIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_INCIDENT.EXCESSBYCLASS", 0.95);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
