// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_hull_audit_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerHullAuditRater::AmerHullAuditRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer hull audit");
    }
}

double AmerHullAuditRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerHullAuditRater::baseRate(const AmerHullAuditInput& in) const {
    const double rate = lookup("AMER_HULL_AUDIT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> AmerHullAuditRater::validate(const AmerHullAuditInput& in) const {
    std::vector<std::string> problems;
    if (in.audit_no.empty()) problems.emplace_back("audit no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    return problems;
}

double AmerHullAuditRater::rateSurchargeForPeril(const AmerHullAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_AUDIT.SURCHARGEFORPERIL", 0.95);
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

double AmerHullAuditRater::rateLoadingByAge(const AmerHullAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_AUDIT.LOADINGBYAGE", 1.00);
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

double AmerHullAuditRater::rateCommission(const AmerHullAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_AUDIT.COMMISSION", 0.85);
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

double AmerHullAuditRater::rateBrokerage(const AmerHullAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_AUDIT.BROKERAGE", 0.85);
    if (in.rate_pct > 1000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullAuditRater::rateSurchargeByRoute(const AmerHullAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_AUDIT.SURCHARGEBYROUTE", 1.10);
    if (in.rate_pct > 1000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullAuditRater::rateCommissionForTerm(const AmerHullAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_AUDIT.COMMISSIONFORTERM", 1.25);
    if (in.container_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullAuditRater::rateReserveForTerm(const AmerHullAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_AUDIT.RESERVEFORTERM", 1.25);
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

double AmerHullAuditRater::rateBrokerageByClass(const AmerHullAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_AUDIT.BROKERAGEBYCLASS", 0.85);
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

double AmerHullAuditRater::rateLevyForPeril(const AmerHullAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_AUDIT.LEVYFORPERIL", 0.85);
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

double AmerHullAuditRater::rateReserve(const AmerHullAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_AUDIT.RESERVE", 1.25);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
