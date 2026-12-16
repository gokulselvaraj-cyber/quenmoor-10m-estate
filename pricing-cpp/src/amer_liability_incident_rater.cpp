// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_liability_incident_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerLiabilityIncidentRater::AmerLiabilityIncidentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer liability incident");
    }
}

double AmerLiabilityIncidentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerLiabilityIncidentRater::baseRate(const AmerLiabilityIncidentInput& in) const {
    const double rate = lookup("AMER_LIABILITY_INCIDENT.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> AmerLiabilityIncidentRater::validate(const AmerLiabilityIncidentInput& in) const {
    std::vector<std::string> problems;
    if (in.incident_no.empty()) problems.emplace_back("incident no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    return problems;
}

double AmerLiabilityIncidentRater::rateSurchargeByAge(const AmerLiabilityIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_INCIDENT.SURCHARGEBYAGE", 1.10);
    if (in.tax_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityIncidentRater::rateExcessForPeril(const AmerLiabilityIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_INCIDENT.EXCESSFORPERIL", 1.00);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityIncidentRater::rateDiscountByAge(const AmerLiabilityIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_INCIDENT.DISCOUNTBYAGE", 1.10);
    if (in.rate_pct > 25000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityIncidentRater::rateReserveByRoute(const AmerLiabilityIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_INCIDENT.RESERVEBYROUTE", 0.85);
    if (in.quantity > 1000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityIncidentRater::rateCommissionByClass(const AmerLiabilityIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_INCIDENT.COMMISSIONBYCLASS", 1.00);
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

double AmerLiabilityIncidentRater::rateExcessForTerm(const AmerLiabilityIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_INCIDENT.EXCESSFORTERM", 0.95);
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

double AmerLiabilityIncidentRater::rateReserveForTerm(const AmerLiabilityIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_INCIDENT.RESERVEFORTERM", 0.85);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityIncidentRater::rateLoadingForTerm(const AmerLiabilityIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_INCIDENT.LOADINGFORTERM", 0.95);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityIncidentRater::rateCommission(const AmerLiabilityIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_INCIDENT.COMMISSION", 1.10);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityIncidentRater::rateLoadingByRoute(const AmerLiabilityIncidentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_INCIDENT.LOADINGBYROUTE", 0.95);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
