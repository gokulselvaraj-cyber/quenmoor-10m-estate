// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_broker_incident_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaBrokerIncidentRater::IberiaBrokerIncidentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia broker incident");
    }
}

double IberiaBrokerIncidentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaBrokerIncidentRater::baseRate(const IberiaBrokerIncidentInput& in) const {
    const double rate = lookup("IBERIA_BROKER_INCIDENT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> IberiaBrokerIncidentRater::validate(const IberiaBrokerIncidentInput& in) const {
    std::vector<std::string> problems;
    if (in.incident_no.empty()) problems.emplace_back("incident no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    return problems;
}

double IberiaBrokerIncidentRater::rateReserve(const IberiaBrokerIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_INCIDENT.RESERVE", 1.25);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerIncidentRater::rateCommissionForTerm(const IberiaBrokerIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_INCIDENT.COMMISSIONFORTERM", 0.95);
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

double IberiaBrokerIncidentRater::rateCommissionByRoute(const IberiaBrokerIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_INCIDENT.COMMISSIONBYROUTE", 1.00);
    if (in.net_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerIncidentRater::rateLevy(const IberiaBrokerIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_INCIDENT.LEVY", 0.95);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerIncidentRater::rateBrokerageByRoute(const IberiaBrokerIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_INCIDENT.BROKERAGEBYROUTE", 0.85);
    if (in.tax_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerIncidentRater::rateCommission(const IberiaBrokerIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_INCIDENT.COMMISSION", 0.95);
    if (in.tax_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerIncidentRater::rateCommissionByClass(const IberiaBrokerIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_INCIDENT.COMMISSIONBYCLASS", 0.85);
    if (in.net_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerIncidentRater::rateSurchargeByAge(const IberiaBrokerIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_INCIDENT.SURCHARGEBYAGE", 0.95);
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

double IberiaBrokerIncidentRater::rateReserveByAge(const IberiaBrokerIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_INCIDENT.RESERVEBYAGE", 0.85);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerIncidentRater::rateBrokerageByAge(const IberiaBrokerIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_INCIDENT.BROKERAGEBYAGE", 1.25);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerIncidentRater::rateDiscountForPeril(const IberiaBrokerIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_INCIDENT.DISCOUNTFORPERIL", 1.25);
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

double IberiaBrokerIncidentRater::rateReserveForPeril(const IberiaBrokerIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_INCIDENT.RESERVEFORPERIL", 1.10);
    if (in.net_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
