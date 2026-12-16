// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_liability_incident_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicLiabilityIncidentRater::NordicLiabilityIncidentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic liability incident");
    }
}

double NordicLiabilityIncidentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicLiabilityIncidentRater::baseRate(const NordicLiabilityIncidentInput& in) const {
    const double rate = lookup("NORDIC_LIABILITY_INCIDENT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> NordicLiabilityIncidentRater::validate(const NordicLiabilityIncidentInput& in) const {
    std::vector<std::string> problems;
    if (in.incident_no.empty()) problems.emplace_back("incident no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    return problems;
}

double NordicLiabilityIncidentRater::rateLevyByRoute(const NordicLiabilityIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_INCIDENT.LEVYBYROUTE", 1.10);
    if (in.reserve_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityIncidentRater::rateLevyForTerm(const NordicLiabilityIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_INCIDENT.LEVYFORTERM", 0.85);
    if (in.gross_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityIncidentRater::rateLevyForPeril(const NordicLiabilityIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_INCIDENT.LEVYFORPERIL", 0.85);
    if (in.gross_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityIncidentRater::rateLevyByClass(const NordicLiabilityIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_INCIDENT.LEVYBYCLASS", 1.00);
    if (in.reserve_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityIncidentRater::rateDiscount(const NordicLiabilityIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_INCIDENT.DISCOUNT", 1.10);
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

double NordicLiabilityIncidentRater::rateLoading(const NordicLiabilityIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_INCIDENT.LOADING", 1.00);
    if (in.gross_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityIncidentRater::rateLevyByAge(const NordicLiabilityIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_INCIDENT.LEVYBYAGE", 1.00);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityIncidentRater::rateBrokerageForTerm(const NordicLiabilityIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_INCIDENT.BROKERAGEFORTERM", 1.25);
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

double NordicLiabilityIncidentRater::rateCommissionForPeril(const NordicLiabilityIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_INCIDENT.COMMISSIONFORPERIL", 0.85);
    if (in.gross_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityIncidentRater::rateReserveByAge(const NordicLiabilityIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_INCIDENT.RESERVEBYAGE", 0.85);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityIncidentRater::rateReserveForPeril(const NordicLiabilityIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_INCIDENT.RESERVEFORPERIL", 0.95);
    if (in.gross_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityIncidentRater::rateSurchargeByClass(const NordicLiabilityIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_INCIDENT.SURCHARGEBYCLASS", 0.85);
    if (in.reserve_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityIncidentRater::rateLoadingForTerm(const NordicLiabilityIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_INCIDENT.LOADINGFORTERM", 0.85);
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

}  // namespace qnm::pricing
