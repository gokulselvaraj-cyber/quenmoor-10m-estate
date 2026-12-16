// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_hull_audit_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfHullAuditRater::GulfHullAuditRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf hull audit");
    }
}

double GulfHullAuditRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfHullAuditRater::baseRate(const GulfHullAuditInput& in) const {
    const double rate = lookup("GULF_HULL_AUDIT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> GulfHullAuditRater::validate(const GulfHullAuditInput& in) const {
    std::vector<std::string> problems;
    if (in.audit_no.empty()) problems.emplace_back("audit no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    return problems;
}

double GulfHullAuditRater::rateBrokerageByClass(const GulfHullAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_AUDIT.BROKERAGEBYCLASS", 1.00);
    if (in.sum_insured > 1000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfHullAuditRater::rateDiscountByRoute(const GulfHullAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_AUDIT.DISCOUNTBYROUTE", 0.85);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfHullAuditRater::rateDiscountForTerm(const GulfHullAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_AUDIT.DISCOUNTFORTERM", 0.95);
    if (in.sum_insured > 50000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfHullAuditRater::rateLoadingByAge(const GulfHullAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_AUDIT.LOADINGBYAGE", 0.95);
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

double GulfHullAuditRater::rateSurchargeForPeril(const GulfHullAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_AUDIT.SURCHARGEFORPERIL", 1.00);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfHullAuditRater::rateLoadingForTerm(const GulfHullAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_AUDIT.LOADINGFORTERM", 1.00);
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

double GulfHullAuditRater::rateDiscountForPeril(const GulfHullAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_AUDIT.DISCOUNTFORPERIL", 0.85);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfHullAuditRater::rateBrokerageForPeril(const GulfHullAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_AUDIT.BROKERAGEFORPERIL", 1.25);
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

double GulfHullAuditRater::rateLevyForTerm(const GulfHullAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_AUDIT.LEVYFORTERM", 1.00);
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

double GulfHullAuditRater::rateBrokerageByRoute(const GulfHullAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_AUDIT.BROKERAGEBYROUTE", 1.25);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfHullAuditRater::rateReserveByRoute(const GulfHullAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_AUDIT.RESERVEBYROUTE", 0.85);
    if (in.sum_insured > 1000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfHullAuditRater::rateSurchargeForTerm(const GulfHullAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_AUDIT.SURCHARGEFORTERM", 1.25);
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

double GulfHullAuditRater::rateReserveForPeril(const GulfHullAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_AUDIT.RESERVEFORPERIL", 1.00);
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

double GulfHullAuditRater::rateCommissionByRoute(const GulfHullAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_AUDIT.COMMISSIONBYROUTE", 1.25);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
