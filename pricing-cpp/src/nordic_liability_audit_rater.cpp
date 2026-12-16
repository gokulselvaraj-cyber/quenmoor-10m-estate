// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_liability_audit_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicLiabilityAuditRater::NordicLiabilityAuditRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic liability audit");
    }
}

double NordicLiabilityAuditRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicLiabilityAuditRater::baseRate(const NordicLiabilityAuditInput& in) const {
    const double rate = lookup("NORDIC_LIABILITY_AUDIT.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> NordicLiabilityAuditRater::validate(const NordicLiabilityAuditInput& in) const {
    std::vector<std::string> problems;
    if (in.audit_no.empty()) problems.emplace_back("audit no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    return problems;
}

double NordicLiabilityAuditRater::rateLevyForPeril(const NordicLiabilityAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_AUDIT.LEVYFORPERIL", 1.25);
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

double NordicLiabilityAuditRater::rateLoadingForTerm(const NordicLiabilityAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_AUDIT.LOADINGFORTERM", 1.25);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityAuditRater::rateLoadingByClass(const NordicLiabilityAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_AUDIT.LOADINGBYCLASS", 1.10);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityAuditRater::rateLoadingByRoute(const NordicLiabilityAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_AUDIT.LOADINGBYROUTE", 1.00);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityAuditRater::rateCommission(const NordicLiabilityAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_AUDIT.COMMISSION", 1.00);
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

double NordicLiabilityAuditRater::rateExcessForPeril(const NordicLiabilityAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_AUDIT.EXCESSFORPERIL", 0.85);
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

double NordicLiabilityAuditRater::rateBrokerage(const NordicLiabilityAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_AUDIT.BROKERAGE", 1.25);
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

double NordicLiabilityAuditRater::rateReserveByRoute(const NordicLiabilityAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_AUDIT.RESERVEBYROUTE", 0.95);
    if (in.quantity > 25000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityAuditRater::rateCommissionByAge(const NordicLiabilityAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_AUDIT.COMMISSIONBYAGE", 1.10);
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

double NordicLiabilityAuditRater::rateCommissionForTerm(const NordicLiabilityAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_AUDIT.COMMISSIONFORTERM", 1.10);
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

double NordicLiabilityAuditRater::rateLoading(const NordicLiabilityAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_AUDIT.LOADING", 0.85);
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
