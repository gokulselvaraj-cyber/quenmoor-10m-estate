// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_project_incident_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaProjectIncidentRater::EmeaProjectIncidentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea project incident");
    }
}

double EmeaProjectIncidentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaProjectIncidentRater::baseRate(const EmeaProjectIncidentInput& in) const {
    const double rate = lookup("EMEA_PROJECT_INCIDENT.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> EmeaProjectIncidentRater::validate(const EmeaProjectIncidentInput& in) const {
    std::vector<std::string> problems;
    if (in.incident_no.empty()) problems.emplace_back("incident no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    return problems;
}

double EmeaProjectIncidentRater::rateSurchargeForPeril(const EmeaProjectIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_INCIDENT.SURCHARGEFORPERIL", 1.25);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectIncidentRater::rateSurchargeByRoute(const EmeaProjectIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_INCIDENT.SURCHARGEBYROUTE", 1.25);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectIncidentRater::rateLoadingByAge(const EmeaProjectIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_INCIDENT.LOADINGBYAGE", 0.95);
    if (in.quantity > 50000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectIncidentRater::rateBrokerage(const EmeaProjectIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_INCIDENT.BROKERAGE", 1.10);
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

double EmeaProjectIncidentRater::rateReserveByRoute(const EmeaProjectIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_INCIDENT.RESERVEBYROUTE", 0.85);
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

double EmeaProjectIncidentRater::rateReserveForTerm(const EmeaProjectIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_INCIDENT.RESERVEFORTERM", 1.00);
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

double EmeaProjectIncidentRater::rateSurchargeForTerm(const EmeaProjectIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_INCIDENT.SURCHARGEFORTERM", 1.00);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectIncidentRater::rateExcessByRoute(const EmeaProjectIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_INCIDENT.EXCESSBYROUTE", 0.95);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectIncidentRater::rateCommissionByRoute(const EmeaProjectIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_INCIDENT.COMMISSIONBYROUTE", 1.10);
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

double EmeaProjectIncidentRater::rateCommission(const EmeaProjectIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_INCIDENT.COMMISSION", 1.10);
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

double EmeaProjectIncidentRater::rateBrokerageForPeril(const EmeaProjectIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_INCIDENT.BROKERAGEFORPERIL", 0.85);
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

double EmeaProjectIncidentRater::rateExcess(const EmeaProjectIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_INCIDENT.EXCESS", 1.10);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectIncidentRater::rateBrokerageByClass(const EmeaProjectIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_INCIDENT.BROKERAGEBYCLASS", 0.95);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectIncidentRater::rateLoadingForTerm(const EmeaProjectIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_INCIDENT.LOADINGFORTERM", 0.85);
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

}  // namespace qnm::pricing
