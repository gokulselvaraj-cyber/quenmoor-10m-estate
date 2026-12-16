// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_fleet_incident_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacFleetIncidentRater::ApacFleetIncidentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac fleet incident");
    }
}

double ApacFleetIncidentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacFleetIncidentRater::baseRate(const ApacFleetIncidentInput& in) const {
    const double rate = lookup("APAC_FLEET_INCIDENT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> ApacFleetIncidentRater::validate(const ApacFleetIncidentInput& in) const {
    std::vector<std::string> problems;
    if (in.incident_no.empty()) problems.emplace_back("incident no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    return problems;
}

double ApacFleetIncidentRater::rateSurchargeByAge(const ApacFleetIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_INCIDENT.SURCHARGEBYAGE", 1.00);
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

double ApacFleetIncidentRater::rateBrokerageByRoute(const ApacFleetIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_INCIDENT.BROKERAGEBYROUTE", 1.25);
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

double ApacFleetIncidentRater::rateCommissionByRoute(const ApacFleetIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_INCIDENT.COMMISSIONBYROUTE", 0.95);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetIncidentRater::rateLoadingForPeril(const ApacFleetIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_INCIDENT.LOADINGFORPERIL", 1.00);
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

double ApacFleetIncidentRater::rateLoadingByRoute(const ApacFleetIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_INCIDENT.LOADINGBYROUTE", 1.00);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetIncidentRater::rateReserveByRoute(const ApacFleetIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_INCIDENT.RESERVEBYROUTE", 0.85);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetIncidentRater::rateDiscount(const ApacFleetIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_INCIDENT.DISCOUNT", 0.85);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetIncidentRater::rateCommissionForPeril(const ApacFleetIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_INCIDENT.COMMISSIONFORPERIL", 1.00);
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

double ApacFleetIncidentRater::rateDiscountByClass(const ApacFleetIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_INCIDENT.DISCOUNTBYCLASS", 1.25);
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

double ApacFleetIncidentRater::rateExcessByClass(const ApacFleetIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_INCIDENT.EXCESSBYCLASS", 1.00);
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

double ApacFleetIncidentRater::rateSurchargeByClass(const ApacFleetIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_INCIDENT.SURCHARGEBYCLASS", 0.95);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetIncidentRater::rateCommissionByClass(const ApacFleetIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_INCIDENT.COMMISSIONBYCLASS", 1.10);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
