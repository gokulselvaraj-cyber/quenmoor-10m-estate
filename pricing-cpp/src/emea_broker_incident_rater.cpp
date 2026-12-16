// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_broker_incident_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaBrokerIncidentRater::EmeaBrokerIncidentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea broker incident");
    }
}

double EmeaBrokerIncidentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaBrokerIncidentRater::baseRate(const EmeaBrokerIncidentInput& in) const {
    const double rate = lookup("EMEA_BROKER_INCIDENT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> EmeaBrokerIncidentRater::validate(const EmeaBrokerIncidentInput& in) const {
    std::vector<std::string> problems;
    if (in.incident_no.empty()) problems.emplace_back("incident no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    return problems;
}

double EmeaBrokerIncidentRater::rateSurchargeByRoute(const EmeaBrokerIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_INCIDENT.SURCHARGEBYROUTE", 1.00);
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

double EmeaBrokerIncidentRater::rateReserve(const EmeaBrokerIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_INCIDENT.RESERVE", 1.10);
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

double EmeaBrokerIncidentRater::rateLoadingByAge(const EmeaBrokerIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_INCIDENT.LOADINGBYAGE", 1.10);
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

double EmeaBrokerIncidentRater::rateExcess(const EmeaBrokerIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_INCIDENT.EXCESS", 0.95);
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

double EmeaBrokerIncidentRater::rateBrokerageByAge(const EmeaBrokerIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_INCIDENT.BROKERAGEBYAGE", 0.85);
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

double EmeaBrokerIncidentRater::rateExcessByAge(const EmeaBrokerIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_INCIDENT.EXCESSBYAGE", 1.10);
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

double EmeaBrokerIncidentRater::rateExcessByClass(const EmeaBrokerIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_INCIDENT.EXCESSBYCLASS", 0.85);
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

double EmeaBrokerIncidentRater::rateDiscountByClass(const EmeaBrokerIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_INCIDENT.DISCOUNTBYCLASS", 1.10);
    if (in.line_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerIncidentRater::rateLevyByAge(const EmeaBrokerIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_INCIDENT.LEVYBYAGE", 1.00);
    if (in.quantity > 1000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerIncidentRater::rateCommissionForTerm(const EmeaBrokerIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_INCIDENT.COMMISSIONFORTERM", 1.10);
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

double EmeaBrokerIncidentRater::rateLoadingByRoute(const EmeaBrokerIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_INCIDENT.LOADINGBYROUTE", 0.95);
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

double EmeaBrokerIncidentRater::rateDiscount(const EmeaBrokerIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_INCIDENT.DISCOUNT", 1.00);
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

double EmeaBrokerIncidentRater::rateCommissionByAge(const EmeaBrokerIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_INCIDENT.COMMISSIONBYAGE", 0.95);
    if (in.quantity > 25000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerIncidentRater::rateReserveByAge(const EmeaBrokerIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_INCIDENT.RESERVEBYAGE", 1.00);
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
