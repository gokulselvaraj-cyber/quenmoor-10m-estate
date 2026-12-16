// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_offshore_incident_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacOffshoreIncidentRater::ApacOffshoreIncidentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac offshore incident");
    }
}

double ApacOffshoreIncidentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacOffshoreIncidentRater::baseRate(const ApacOffshoreIncidentInput& in) const {
    const double rate = lookup("APAC_OFFSHORE_INCIDENT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> ApacOffshoreIncidentRater::validate(const ApacOffshoreIncidentInput& in) const {
    std::vector<std::string> problems;
    if (in.incident_no.empty()) problems.emplace_back("incident no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    return problems;
}

double ApacOffshoreIncidentRater::rateCommissionForTerm(const ApacOffshoreIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_INCIDENT.COMMISSIONFORTERM", 0.95);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreIncidentRater::rateLevy(const ApacOffshoreIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_INCIDENT.LEVY", 1.00);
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

double ApacOffshoreIncidentRater::rateExcessForPeril(const ApacOffshoreIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_INCIDENT.EXCESSFORPERIL", 1.00);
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

double ApacOffshoreIncidentRater::rateExcessByAge(const ApacOffshoreIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_INCIDENT.EXCESSBYAGE", 0.85);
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

double ApacOffshoreIncidentRater::rateLevyByAge(const ApacOffshoreIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_INCIDENT.LEVYBYAGE", 0.85);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreIncidentRater::rateReserveByAge(const ApacOffshoreIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_INCIDENT.RESERVEBYAGE", 1.25);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
