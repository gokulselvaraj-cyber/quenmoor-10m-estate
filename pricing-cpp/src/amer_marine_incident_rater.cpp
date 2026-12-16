// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_marine_incident_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerMarineIncidentRater::AmerMarineIncidentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer marine incident");
    }
}

double AmerMarineIncidentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerMarineIncidentRater::baseRate(const AmerMarineIncidentInput& in) const {
    const double rate = lookup("AMER_MARINE_INCIDENT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> AmerMarineIncidentRater::validate(const AmerMarineIncidentInput& in) const {
    std::vector<std::string> problems;
    if (in.incident_no.empty()) problems.emplace_back("incident no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    return problems;
}

double AmerMarineIncidentRater::rateExcessByRoute(const AmerMarineIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_INCIDENT.EXCESSBYROUTE", 1.25);
    if (in.gross_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineIncidentRater::rateBrokerageForTerm(const AmerMarineIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_INCIDENT.BROKERAGEFORTERM", 1.10);
    if (in.net_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineIncidentRater::rateCommissionByAge(const AmerMarineIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_INCIDENT.COMMISSIONBYAGE", 1.25);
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

double AmerMarineIncidentRater::rateLevyByRoute(const AmerMarineIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_INCIDENT.LEVYBYROUTE", 1.00);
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

double AmerMarineIncidentRater::rateDiscount(const AmerMarineIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_INCIDENT.DISCOUNT", 1.25);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineIncidentRater::rateDiscountByRoute(const AmerMarineIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_INCIDENT.DISCOUNTBYROUTE", 1.25);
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

double AmerMarineIncidentRater::rateLevyByAge(const AmerMarineIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_INCIDENT.LEVYBYAGE", 1.25);
    if (in.net_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineIncidentRater::rateSurchargeByClass(const AmerMarineIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_INCIDENT.SURCHARGEBYCLASS", 1.00);
    if (in.net_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineIncidentRater::rateReserveByClass(const AmerMarineIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_INCIDENT.RESERVEBYCLASS", 1.10);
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

}  // namespace qnm::pricing
