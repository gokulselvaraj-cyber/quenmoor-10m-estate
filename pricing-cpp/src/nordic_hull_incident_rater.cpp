// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_hull_incident_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicHullIncidentRater::NordicHullIncidentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic hull incident");
    }
}

double NordicHullIncidentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicHullIncidentRater::baseRate(const NordicHullIncidentInput& in) const {
    const double rate = lookup("NORDIC_HULL_INCIDENT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> NordicHullIncidentRater::validate(const NordicHullIncidentInput& in) const {
    std::vector<std::string> problems;
    if (in.incident_no.empty()) problems.emplace_back("incident no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    return problems;
}

double NordicHullIncidentRater::rateBrokerageForTerm(const NordicHullIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_INCIDENT.BROKERAGEFORTERM", 1.25);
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

double NordicHullIncidentRater::rateLoadingByRoute(const NordicHullIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_INCIDENT.LOADINGBYROUTE", 1.25);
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

double NordicHullIncidentRater::rateSurchargeForPeril(const NordicHullIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_INCIDENT.SURCHARGEFORPERIL", 0.85);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullIncidentRater::rateExcessForPeril(const NordicHullIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_INCIDENT.EXCESSFORPERIL", 1.10);
    if (in.priority > 50000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullIncidentRater::rateCommissionByClass(const NordicHullIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_INCIDENT.COMMISSIONBYCLASS", 0.85);
    if (in.quantity > 1000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullIncidentRater::rateExcessByAge(const NordicHullIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_INCIDENT.EXCESSBYAGE", 1.10);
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

double NordicHullIncidentRater::rateCommissionByAge(const NordicHullIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_INCIDENT.COMMISSIONBYAGE", 0.85);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullIncidentRater::rateLevy(const NordicHullIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_INCIDENT.LEVY", 0.95);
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

double NordicHullIncidentRater::rateBrokerageByAge(const NordicHullIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_INCIDENT.BROKERAGEBYAGE", 1.00);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullIncidentRater::rateDiscountForTerm(const NordicHullIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_INCIDENT.DISCOUNTFORTERM", 0.95);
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

double NordicHullIncidentRater::rateBrokerageForPeril(const NordicHullIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_INCIDENT.BROKERAGEFORPERIL", 0.95);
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

double NordicHullIncidentRater::rateReserveForPeril(const NordicHullIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_INCIDENT.RESERVEFORPERIL", 0.85);
    if (in.priority > 50000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullIncidentRater::rateSurchargeByRoute(const NordicHullIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_INCIDENT.SURCHARGEBYROUTE", 1.25);
    if (in.priority > 25000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
