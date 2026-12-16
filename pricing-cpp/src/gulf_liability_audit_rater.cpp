// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_liability_audit_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfLiabilityAuditRater::GulfLiabilityAuditRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf liability audit");
    }
}

double GulfLiabilityAuditRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfLiabilityAuditRater::baseRate(const GulfLiabilityAuditInput& in) const {
    const double rate = lookup("GULF_LIABILITY_AUDIT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> GulfLiabilityAuditRater::validate(const GulfLiabilityAuditInput& in) const {
    std::vector<std::string> problems;
    if (in.audit_no.empty()) problems.emplace_back("audit no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    return problems;
}

double GulfLiabilityAuditRater::rateDiscountByRoute(const GulfLiabilityAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_AUDIT.DISCOUNTBYROUTE", 1.25);
    if (in.rate_pct > 50000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfLiabilityAuditRater::rateDiscount(const GulfLiabilityAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_AUDIT.DISCOUNT", 1.10);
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

double GulfLiabilityAuditRater::rateBrokerageByClass(const GulfLiabilityAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_AUDIT.BROKERAGEBYCLASS", 0.85);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfLiabilityAuditRater::rateExcessForTerm(const GulfLiabilityAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_AUDIT.EXCESSFORTERM", 0.95);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfLiabilityAuditRater::rateCommissionByRoute(const GulfLiabilityAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_AUDIT.COMMISSIONBYROUTE", 1.10);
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

double GulfLiabilityAuditRater::rateDiscountForTerm(const GulfLiabilityAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_AUDIT.DISCOUNTFORTERM", 0.85);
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

double GulfLiabilityAuditRater::rateLoadingByClass(const GulfLiabilityAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_AUDIT.LOADINGBYCLASS", 0.85);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfLiabilityAuditRater::rateReserveForTerm(const GulfLiabilityAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_AUDIT.RESERVEFORTERM", 0.95);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfLiabilityAuditRater::rateLevyByRoute(const GulfLiabilityAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_AUDIT.LEVYBYROUTE", 0.95);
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

double GulfLiabilityAuditRater::rateDiscountByClass(const GulfLiabilityAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_AUDIT.DISCOUNTBYCLASS", 1.10);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfLiabilityAuditRater::rateLevyForPeril(const GulfLiabilityAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_AUDIT.LEVYFORPERIL", 1.00);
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
