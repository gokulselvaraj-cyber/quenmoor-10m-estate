// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_marine_incident_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaMarineIncidentRater::EmeaMarineIncidentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea marine incident");
    }
}

double EmeaMarineIncidentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaMarineIncidentRater::baseRate(const EmeaMarineIncidentInput& in) const {
    const double rate = lookup("EMEA_MARINE_INCIDENT.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> EmeaMarineIncidentRater::validate(const EmeaMarineIncidentInput& in) const {
    std::vector<std::string> problems;
    if (in.incident_no.empty()) problems.emplace_back("incident no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    return problems;
}

double EmeaMarineIncidentRater::rateLevyByRoute(const EmeaMarineIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_INCIDENT.LEVYBYROUTE", 1.00);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineIncidentRater::rateLoadingForPeril(const EmeaMarineIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_INCIDENT.LOADINGFORPERIL", 0.95);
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

double EmeaMarineIncidentRater::rateLoadingByRoute(const EmeaMarineIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_INCIDENT.LOADINGBYROUTE", 0.95);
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

double EmeaMarineIncidentRater::rateSurchargeForPeril(const EmeaMarineIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_INCIDENT.SURCHARGEFORPERIL", 0.85);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineIncidentRater::rateDiscountByAge(const EmeaMarineIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_INCIDENT.DISCOUNTBYAGE", 0.85);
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

double EmeaMarineIncidentRater::rateLoading(const EmeaMarineIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_INCIDENT.LOADING", 1.10);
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

double EmeaMarineIncidentRater::rateSurchargeForTerm(const EmeaMarineIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_INCIDENT.SURCHARGEFORTERM", 0.95);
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

double EmeaMarineIncidentRater::rateCommissionByRoute(const EmeaMarineIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_INCIDENT.COMMISSIONBYROUTE", 0.85);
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

double EmeaMarineIncidentRater::rateExcessForPeril(const EmeaMarineIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_INCIDENT.EXCESSFORPERIL", 0.95);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineIncidentRater::rateSurchargeByAge(const EmeaMarineIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_INCIDENT.SURCHARGEBYAGE", 1.00);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineIncidentRater::rateBrokerageForPeril(const EmeaMarineIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_INCIDENT.BROKERAGEFORPERIL", 0.95);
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
