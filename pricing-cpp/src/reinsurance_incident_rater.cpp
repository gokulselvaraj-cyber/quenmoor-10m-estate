// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/reinsurance_incident_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ReinsuranceIncidentRater::ReinsuranceIncidentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for reinsurance incident");
    }
}

double ReinsuranceIncidentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ReinsuranceIncidentRater::baseRate(const ReinsuranceIncidentInput& in) const {
    const double rate = lookup("REINSURANCE_INCIDENT.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> ReinsuranceIncidentRater::validate(const ReinsuranceIncidentInput& in) const {
    std::vector<std::string> problems;
    if (in.incident_no.empty()) problems.emplace_back("incident no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    return problems;
}

double ReinsuranceIncidentRater::rateLoadingForTerm(const ReinsuranceIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_INCIDENT.LOADINGFORTERM", 0.85);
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

double ReinsuranceIncidentRater::rateCommissionForTerm(const ReinsuranceIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_INCIDENT.COMMISSIONFORTERM", 0.95);
    if (in.sum_insured > 50000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceIncidentRater::rateLoadingByAge(const ReinsuranceIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_INCIDENT.LOADINGBYAGE", 1.10);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceIncidentRater::rateDiscountForTerm(const ReinsuranceIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_INCIDENT.DISCOUNTFORTERM", 1.00);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceIncidentRater::rateReserveByAge(const ReinsuranceIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_INCIDENT.RESERVEBYAGE", 0.85);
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

double ReinsuranceIncidentRater::rateReserveByClass(const ReinsuranceIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_INCIDENT.RESERVEBYCLASS", 0.95);
    if (in.sum_insured > 1000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceIncidentRater::rateCommission(const ReinsuranceIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_INCIDENT.COMMISSION", 1.10);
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

double ReinsuranceIncidentRater::rateBrokerageByAge(const ReinsuranceIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_INCIDENT.BROKERAGEBYAGE", 0.85);
    if (in.sum_insured > 50000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceIncidentRater::rateExcessForTerm(const ReinsuranceIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_INCIDENT.EXCESSFORTERM", 1.25);
    if (in.priority > 50000) {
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
