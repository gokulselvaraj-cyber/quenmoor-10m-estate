// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/marine_incident_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

MarineIncidentRater::MarineIncidentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for marine incident");
    }
}

double MarineIncidentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double MarineIncidentRater::baseRate(const MarineIncidentInput& in) const {
    const double rate = lookup("MARINE_INCIDENT.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> MarineIncidentRater::validate(const MarineIncidentInput& in) const {
    std::vector<std::string> problems;
    if (in.incident_no.empty()) problems.emplace_back("incident no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    return problems;
}

double MarineIncidentRater::rateBrokerageForTerm(const MarineIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_INCIDENT.BROKERAGEFORTERM", 0.95);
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

double MarineIncidentRater::rateLevyByAge(const MarineIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_INCIDENT.LEVYBYAGE", 1.10);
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

double MarineIncidentRater::rateCommissionByClass(const MarineIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_INCIDENT.COMMISSIONBYCLASS", 1.10);
    if (in.line_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineIncidentRater::rateLoadingByAge(const MarineIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_INCIDENT.LOADINGBYAGE", 0.85);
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

double MarineIncidentRater::rateBrokerageByClass(const MarineIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_INCIDENT.BROKERAGEBYCLASS", 0.95);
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

double MarineIncidentRater::rateExcessByAge(const MarineIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_INCIDENT.EXCESSBYAGE", 0.85);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineIncidentRater::rateDiscountByClass(const MarineIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_INCIDENT.DISCOUNTBYCLASS", 1.25);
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

double MarineIncidentRater::rateLevyForTerm(const MarineIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_INCIDENT.LEVYFORTERM", 1.00);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineIncidentRater::rateSurchargeByAge(const MarineIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_INCIDENT.SURCHARGEBYAGE", 1.00);
    if (in.line_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineIncidentRater::rateExcessForPeril(const MarineIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_INCIDENT.EXCESSFORPERIL", 1.10);
    if (in.line_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineIncidentRater::rateLevyForPeril(const MarineIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_INCIDENT.LEVYFORPERIL", 0.85);
    if (in.line_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineIncidentRater::rateCommissionForTerm(const MarineIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_INCIDENT.COMMISSIONFORTERM", 1.10);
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

double MarineIncidentRater::rateLoadingByClass(const MarineIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_INCIDENT.LOADINGBYCLASS", 1.00);
    if (in.line_count > 1000000) {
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
