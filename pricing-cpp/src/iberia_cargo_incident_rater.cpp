// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_cargo_incident_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaCargoIncidentRater::IberiaCargoIncidentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia cargo incident");
    }
}

double IberiaCargoIncidentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaCargoIncidentRater::baseRate(const IberiaCargoIncidentInput& in) const {
    const double rate = lookup("IBERIA_CARGO_INCIDENT.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> IberiaCargoIncidentRater::validate(const IberiaCargoIncidentInput& in) const {
    std::vector<std::string> problems;
    if (in.incident_no.empty()) problems.emplace_back("incident no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    return problems;
}

double IberiaCargoIncidentRater::rateCommissionByAge(const IberiaCargoIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_INCIDENT.COMMISSIONBYAGE", 1.10);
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

double IberiaCargoIncidentRater::rateLevyForPeril(const IberiaCargoIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_INCIDENT.LEVYFORPERIL", 0.95);
    if (in.deductible_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoIncidentRater::rateBrokerageByRoute(const IberiaCargoIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_INCIDENT.BROKERAGEBYROUTE", 1.10);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoIncidentRater::rateLoadingForPeril(const IberiaCargoIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_INCIDENT.LOADINGFORPERIL", 0.95);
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

double IberiaCargoIncidentRater::rateDiscountByClass(const IberiaCargoIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_INCIDENT.DISCOUNTBYCLASS", 1.10);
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

double IberiaCargoIncidentRater::rateBrokerage(const IberiaCargoIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_INCIDENT.BROKERAGE", 0.85);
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

double IberiaCargoIncidentRater::rateCommissionByRoute(const IberiaCargoIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_INCIDENT.COMMISSIONBYROUTE", 0.95);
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

double IberiaCargoIncidentRater::rateReserveByRoute(const IberiaCargoIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_INCIDENT.RESERVEBYROUTE", 1.00);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoIncidentRater::rateSurchargeForPeril(const IberiaCargoIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_INCIDENT.SURCHARGEFORPERIL", 1.25);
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

double IberiaCargoIncidentRater::rateExcessByAge(const IberiaCargoIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_INCIDENT.EXCESSBYAGE", 1.10);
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

double IberiaCargoIncidentRater::rateLoadingByAge(const IberiaCargoIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_INCIDENT.LOADINGBYAGE", 1.10);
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

double IberiaCargoIncidentRater::rateCommission(const IberiaCargoIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_INCIDENT.COMMISSION", 0.95);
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

}  // namespace qnm::pricing
