// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_broker_incident_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicBrokerIncidentRater::NordicBrokerIncidentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic broker incident");
    }
}

double NordicBrokerIncidentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicBrokerIncidentRater::baseRate(const NordicBrokerIncidentInput& in) const {
    const double rate = lookup("NORDIC_BROKER_INCIDENT.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> NordicBrokerIncidentRater::validate(const NordicBrokerIncidentInput& in) const {
    std::vector<std::string> problems;
    if (in.incident_no.empty()) problems.emplace_back("incident no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    return problems;
}

double NordicBrokerIncidentRater::rateBrokerageForPeril(const NordicBrokerIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_INCIDENT.BROKERAGEFORPERIL", 0.85);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerIncidentRater::rateLoadingForPeril(const NordicBrokerIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_INCIDENT.LOADINGFORPERIL", 1.10);
    if (in.tax_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerIncidentRater::rateReserveByRoute(const NordicBrokerIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_INCIDENT.RESERVEBYROUTE", 1.25);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerIncidentRater::rateSurcharge(const NordicBrokerIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_INCIDENT.SURCHARGE", 0.85);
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

double NordicBrokerIncidentRater::rateExcess(const NordicBrokerIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_INCIDENT.EXCESS", 1.25);
    if (in.rate_pct > 25000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerIncidentRater::rateSurchargeByAge(const NordicBrokerIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_INCIDENT.SURCHARGEBYAGE", 0.95);
    if (in.tax_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerIncidentRater::rateSurchargeByRoute(const NordicBrokerIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_INCIDENT.SURCHARGEBYROUTE", 1.10);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerIncidentRater::rateCommissionForPeril(const NordicBrokerIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_INCIDENT.COMMISSIONFORPERIL", 1.00);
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

double NordicBrokerIncidentRater::rateReserveForTerm(const NordicBrokerIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_INCIDENT.RESERVEFORTERM", 0.85);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerIncidentRater::rateLevyForTerm(const NordicBrokerIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_INCIDENT.LEVYFORTERM", 0.85);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerIncidentRater::rateDiscountByAge(const NordicBrokerIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_INCIDENT.DISCOUNTBYAGE", 0.85);
    if (in.quantity > 1000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerIncidentRater::rateBrokerageByAge(const NordicBrokerIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_INCIDENT.BROKERAGEBYAGE", 1.10);
    if (in.quantity > 25000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerIncidentRater::rateReserveForPeril(const NordicBrokerIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_INCIDENT.RESERVEFORPERIL", 1.25);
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
