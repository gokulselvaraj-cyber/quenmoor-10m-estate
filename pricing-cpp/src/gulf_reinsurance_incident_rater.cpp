// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_reinsurance_incident_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfReinsuranceIncidentRater::GulfReinsuranceIncidentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf reinsurance incident");
    }
}

double GulfReinsuranceIncidentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfReinsuranceIncidentRater::baseRate(const GulfReinsuranceIncidentInput& in) const {
    const double rate = lookup("GULF_REINSURANCE_INCIDENT.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> GulfReinsuranceIncidentRater::validate(const GulfReinsuranceIncidentInput& in) const {
    std::vector<std::string> problems;
    if (in.incident_no.empty()) problems.emplace_back("incident no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    return problems;
}

double GulfReinsuranceIncidentRater::rateDiscountForPeril(const GulfReinsuranceIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_INCIDENT.DISCOUNTFORPERIL", 1.10);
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

double GulfReinsuranceIncidentRater::rateReserveByAge(const GulfReinsuranceIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_INCIDENT.RESERVEBYAGE", 0.85);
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

double GulfReinsuranceIncidentRater::rateLevyByAge(const GulfReinsuranceIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_INCIDENT.LEVYBYAGE", 1.10);
    if (in.container_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfReinsuranceIncidentRater::rateDiscountByRoute(const GulfReinsuranceIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_INCIDENT.DISCOUNTBYROUTE", 0.85);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfReinsuranceIncidentRater::rateDiscountForTerm(const GulfReinsuranceIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_INCIDENT.DISCOUNTFORTERM", 0.85);
    if (in.container_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfReinsuranceIncidentRater::rateSurchargeByRoute(const GulfReinsuranceIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_INCIDENT.SURCHARGEBYROUTE", 0.85);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfReinsuranceIncidentRater::rateBrokerageForTerm(const GulfReinsuranceIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_INCIDENT.BROKERAGEFORTERM", 0.85);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfReinsuranceIncidentRater::rateCommission(const GulfReinsuranceIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_INCIDENT.COMMISSION", 1.25);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfReinsuranceIncidentRater::rateReserveForTerm(const GulfReinsuranceIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_INCIDENT.RESERVEFORTERM", 0.95);
    if (in.container_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfReinsuranceIncidentRater::rateSurchargeForTerm(const GulfReinsuranceIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_INCIDENT.SURCHARGEFORTERM", 1.00);
    if (in.container_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfReinsuranceIncidentRater::rateBrokerageByClass(const GulfReinsuranceIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_INCIDENT.BROKERAGEBYCLASS", 0.95);
    if (in.container_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfReinsuranceIncidentRater::rateLoadingByClass(const GulfReinsuranceIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_INCIDENT.LOADINGBYCLASS", 0.95);
    if (in.container_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
