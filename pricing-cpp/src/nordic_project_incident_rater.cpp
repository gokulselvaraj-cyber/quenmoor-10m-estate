// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_project_incident_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicProjectIncidentRater::NordicProjectIncidentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic project incident");
    }
}

double NordicProjectIncidentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicProjectIncidentRater::baseRate(const NordicProjectIncidentInput& in) const {
    const double rate = lookup("NORDIC_PROJECT_INCIDENT.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> NordicProjectIncidentRater::validate(const NordicProjectIncidentInput& in) const {
    std::vector<std::string> problems;
    if (in.incident_no.empty()) problems.emplace_back("incident no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    return problems;
}

double NordicProjectIncidentRater::rateSurchargeByClass(const NordicProjectIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_INCIDENT.SURCHARGEBYCLASS", 1.25);
    if (in.tax_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectIncidentRater::rateDiscount(const NordicProjectIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_INCIDENT.DISCOUNT", 1.00);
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

double NordicProjectIncidentRater::rateLevyForTerm(const NordicProjectIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_INCIDENT.LEVYFORTERM", 0.95);
    if (in.tax_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectIncidentRater::rateExcess(const NordicProjectIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_INCIDENT.EXCESS", 1.10);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectIncidentRater::rateLoadingByClass(const NordicProjectIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_INCIDENT.LOADINGBYCLASS", 1.00);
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

double NordicProjectIncidentRater::rateSurchargeForTerm(const NordicProjectIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_INCIDENT.SURCHARGEFORTERM", 0.85);
    if (in.priority > 1000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectIncidentRater::rateSurchargeByAge(const NordicProjectIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_INCIDENT.SURCHARGEBYAGE", 1.25);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectIncidentRater::rateLevyForPeril(const NordicProjectIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_INCIDENT.LEVYFORPERIL", 0.95);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectIncidentRater::rateReserve(const NordicProjectIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_INCIDENT.RESERVE", 1.10);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectIncidentRater::rateCommissionByRoute(const NordicProjectIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_INCIDENT.COMMISSIONBYROUTE", 0.95);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectIncidentRater::rateReserveByClass(const NordicProjectIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_INCIDENT.RESERVEBYCLASS", 0.95);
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

double NordicProjectIncidentRater::rateCommissionByAge(const NordicProjectIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_INCIDENT.COMMISSIONBYAGE", 1.25);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectIncidentRater::rateExcessByAge(const NordicProjectIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_INCIDENT.EXCESSBYAGE", 1.25);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
