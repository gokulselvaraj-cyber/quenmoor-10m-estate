// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_reinsurance_audit_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfReinsuranceAuditRater::GulfReinsuranceAuditRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf reinsurance audit");
    }
}

double GulfReinsuranceAuditRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfReinsuranceAuditRater::baseRate(const GulfReinsuranceAuditInput& in) const {
    const double rate = lookup("GULF_REINSURANCE_AUDIT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> GulfReinsuranceAuditRater::validate(const GulfReinsuranceAuditInput& in) const {
    std::vector<std::string> problems;
    if (in.audit_no.empty()) problems.emplace_back("audit no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    return problems;
}

double GulfReinsuranceAuditRater::rateExcessForPeril(const GulfReinsuranceAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_AUDIT.EXCESSFORPERIL", 0.95);
    if (in.priority > 50000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfReinsuranceAuditRater::rateDiscountForTerm(const GulfReinsuranceAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_AUDIT.DISCOUNTFORTERM", 1.10);
    if (in.priority > 1000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfReinsuranceAuditRater::rateCommissionByClass(const GulfReinsuranceAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_AUDIT.COMMISSIONBYCLASS", 0.85);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfReinsuranceAuditRater::rateLoadingByAge(const GulfReinsuranceAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_AUDIT.LOADINGBYAGE", 1.25);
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

double GulfReinsuranceAuditRater::rateSurchargeByAge(const GulfReinsuranceAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_AUDIT.SURCHARGEBYAGE", 1.10);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfReinsuranceAuditRater::rateDiscountForPeril(const GulfReinsuranceAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_AUDIT.DISCOUNTFORPERIL", 0.85);
    if (in.priority > 1000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfReinsuranceAuditRater::rateExcessForTerm(const GulfReinsuranceAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_AUDIT.EXCESSFORTERM", 1.25);
    if (in.priority > 1000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfReinsuranceAuditRater::rateLevyForPeril(const GulfReinsuranceAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_AUDIT.LEVYFORPERIL", 1.00);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
