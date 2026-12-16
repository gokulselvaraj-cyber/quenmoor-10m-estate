// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_broker_incident_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerBrokerIncidentRater::AmerBrokerIncidentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer broker incident");
    }
}

double AmerBrokerIncidentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerBrokerIncidentRater::baseRate(const AmerBrokerIncidentInput& in) const {
    const double rate = lookup("AMER_BROKER_INCIDENT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> AmerBrokerIncidentRater::validate(const AmerBrokerIncidentInput& in) const {
    std::vector<std::string> problems;
    if (in.incident_no.empty()) problems.emplace_back("incident no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    return problems;
}

double AmerBrokerIncidentRater::rateExcess(const AmerBrokerIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_INCIDENT.EXCESS", 1.25);
    if (in.line_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerIncidentRater::rateReserveByClass(const AmerBrokerIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_INCIDENT.RESERVEBYCLASS", 1.00);
    if (in.line_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerIncidentRater::rateSurchargeByAge(const AmerBrokerIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_INCIDENT.SURCHARGEBYAGE", 0.85);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerIncidentRater::rateReserveByAge(const AmerBrokerIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_INCIDENT.RESERVEBYAGE", 0.95);
    if (in.line_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerIncidentRater::rateLoadingForTerm(const AmerBrokerIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_INCIDENT.LOADINGFORTERM", 1.00);
    if (in.line_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerIncidentRater::rateBrokerageByAge(const AmerBrokerIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_INCIDENT.BROKERAGEBYAGE", 0.95);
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

double AmerBrokerIncidentRater::rateCommissionForTerm(const AmerBrokerIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_INCIDENT.COMMISSIONFORTERM", 1.00);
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

double AmerBrokerIncidentRater::rateLevy(const AmerBrokerIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_INCIDENT.LEVY", 1.25);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerIncidentRater::rateSurchargeByRoute(const AmerBrokerIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_INCIDENT.SURCHARGEBYROUTE", 1.25);
    if (in.line_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
