// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_reinsurance_incident_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacReinsuranceIncidentRater::ApacReinsuranceIncidentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac reinsurance incident");
    }
}

double ApacReinsuranceIncidentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacReinsuranceIncidentRater::baseRate(const ApacReinsuranceIncidentInput& in) const {
    const double rate = lookup("APAC_REINSURANCE_INCIDENT.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> ApacReinsuranceIncidentRater::validate(const ApacReinsuranceIncidentInput& in) const {
    std::vector<std::string> problems;
    if (in.incident_no.empty()) problems.emplace_back("incident no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    return problems;
}

double ApacReinsuranceIncidentRater::rateSurchargeByRoute(const ApacReinsuranceIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_INCIDENT.SURCHARGEBYROUTE", 1.25);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceIncidentRater::rateExcessForTerm(const ApacReinsuranceIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_INCIDENT.EXCESSFORTERM", 1.25);
    if (in.priority > 25000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceIncidentRater::rateBrokerageForPeril(const ApacReinsuranceIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_INCIDENT.BROKERAGEFORPERIL", 0.95);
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

double ApacReinsuranceIncidentRater::rateLoadingByClass(const ApacReinsuranceIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_INCIDENT.LOADINGBYCLASS", 0.95);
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

double ApacReinsuranceIncidentRater::rateCommissionByClass(const ApacReinsuranceIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_INCIDENT.COMMISSIONBYCLASS", 1.00);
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

double ApacReinsuranceIncidentRater::rateCommissionForPeril(const ApacReinsuranceIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_INCIDENT.COMMISSIONFORPERIL", 1.25);
    if (in.priority > 1000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceIncidentRater::rateLevyByAge(const ApacReinsuranceIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_INCIDENT.LEVYBYAGE", 0.85);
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

double ApacReinsuranceIncidentRater::rateLoadingForPeril(const ApacReinsuranceIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_INCIDENT.LOADINGFORPERIL", 1.25);
    if (in.priority > 1000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceIncidentRater::rateDiscountForPeril(const ApacReinsuranceIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_INCIDENT.DISCOUNTFORPERIL", 0.95);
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

double ApacReinsuranceIncidentRater::rateReserveForTerm(const ApacReinsuranceIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_INCIDENT.RESERVEFORTERM", 1.25);
    if (in.priority > 1000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
