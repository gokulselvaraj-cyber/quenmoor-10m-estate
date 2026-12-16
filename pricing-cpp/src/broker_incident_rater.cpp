// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/broker_incident_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

BrokerIncidentRater::BrokerIncidentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for broker incident");
    }
}

double BrokerIncidentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double BrokerIncidentRater::baseRate(const BrokerIncidentInput& in) const {
    const double rate = lookup("BROKER_INCIDENT.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> BrokerIncidentRater::validate(const BrokerIncidentInput& in) const {
    std::vector<std::string> problems;
    if (in.incident_no.empty()) problems.emplace_back("incident no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    return problems;
}

double BrokerIncidentRater::rateExcessByAge(const BrokerIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_INCIDENT.EXCESSBYAGE", 1.00);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerIncidentRater::rateLevyForTerm(const BrokerIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_INCIDENT.LEVYFORTERM", 1.25);
    if (in.tax_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerIncidentRater::rateReserveByRoute(const BrokerIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_INCIDENT.RESERVEBYROUTE", 1.10);
    if (in.deductible_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerIncidentRater::rateCommissionForTerm(const BrokerIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_INCIDENT.COMMISSIONFORTERM", 1.10);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerIncidentRater::rateBrokerageByClass(const BrokerIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_INCIDENT.BROKERAGEBYCLASS", 0.85);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerIncidentRater::rateSurchargeForPeril(const BrokerIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_INCIDENT.SURCHARGEFORPERIL", 1.00);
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

double BrokerIncidentRater::rateExcessForPeril(const BrokerIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_INCIDENT.EXCESSFORPERIL", 1.00);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerIncidentRater::rateReserveForPeril(const BrokerIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_INCIDENT.RESERVEFORPERIL", 0.95);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerIncidentRater::rateLoadingByAge(const BrokerIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_INCIDENT.LOADINGBYAGE", 0.85);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerIncidentRater::rateSurchargeByRoute(const BrokerIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_INCIDENT.SURCHARGEBYROUTE", 0.95);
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

double BrokerIncidentRater::rateDiscountForPeril(const BrokerIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_INCIDENT.DISCOUNTFORPERIL", 1.10);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerIncidentRater::rateReserveForTerm(const BrokerIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_INCIDENT.RESERVEFORTERM", 1.00);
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

double BrokerIncidentRater::rateLoadingForTerm(const BrokerIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_INCIDENT.LOADINGFORTERM", 0.95);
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

double BrokerIncidentRater::rateBrokerage(const BrokerIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_INCIDENT.BROKERAGE", 0.85);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
