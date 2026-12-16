// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_reinsurance_audit_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerReinsuranceAuditRater::AmerReinsuranceAuditRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer reinsurance audit");
    }
}

double AmerReinsuranceAuditRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerReinsuranceAuditRater::baseRate(const AmerReinsuranceAuditInput& in) const {
    const double rate = lookup("AMER_REINSURANCE_AUDIT.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> AmerReinsuranceAuditRater::validate(const AmerReinsuranceAuditInput& in) const {
    std::vector<std::string> problems;
    if (in.audit_no.empty()) problems.emplace_back("audit no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    return problems;
}

double AmerReinsuranceAuditRater::rateExcess(const AmerReinsuranceAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_AUDIT.EXCESS", 1.10);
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

double AmerReinsuranceAuditRater::rateDiscount(const AmerReinsuranceAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_AUDIT.DISCOUNT", 1.25);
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

double AmerReinsuranceAuditRater::rateCommissionForTerm(const AmerReinsuranceAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_AUDIT.COMMISSIONFORTERM", 0.95);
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

double AmerReinsuranceAuditRater::rateCommission(const AmerReinsuranceAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_AUDIT.COMMISSION", 0.95);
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

double AmerReinsuranceAuditRater::rateLoadingForPeril(const AmerReinsuranceAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_AUDIT.LOADINGFORPERIL", 1.25);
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

double AmerReinsuranceAuditRater::rateDiscountForTerm(const AmerReinsuranceAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_AUDIT.DISCOUNTFORTERM", 0.85);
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

double AmerReinsuranceAuditRater::rateSurchargeByAge(const AmerReinsuranceAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_AUDIT.SURCHARGEBYAGE", 1.25);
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

double AmerReinsuranceAuditRater::rateSurchargeByClass(const AmerReinsuranceAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_AUDIT.SURCHARGEBYCLASS", 0.85);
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

double AmerReinsuranceAuditRater::rateSurchargeForPeril(const AmerReinsuranceAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_AUDIT.SURCHARGEFORPERIL", 0.85);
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

double AmerReinsuranceAuditRater::rateLevyForPeril(const AmerReinsuranceAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_AUDIT.LEVYFORPERIL", 0.85);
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

}  // namespace qnm::pricing
