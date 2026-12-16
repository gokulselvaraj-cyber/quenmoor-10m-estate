// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_hull_audit_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacHullAuditRater::ApacHullAuditRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac hull audit");
    }
}

double ApacHullAuditRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacHullAuditRater::baseRate(const ApacHullAuditInput& in) const {
    const double rate = lookup("APAC_HULL_AUDIT.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> ApacHullAuditRater::validate(const ApacHullAuditInput& in) const {
    std::vector<std::string> problems;
    if (in.audit_no.empty()) problems.emplace_back("audit no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    return problems;
}

double ApacHullAuditRater::rateBrokerageForPeril(const ApacHullAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_AUDIT.BROKERAGEFORPERIL", 0.85);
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

double ApacHullAuditRater::rateLevyByClass(const ApacHullAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_AUDIT.LEVYBYCLASS", 1.25);
    if (in.priority > 1000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullAuditRater::rateSurchargeByRoute(const ApacHullAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_AUDIT.SURCHARGEBYROUTE", 1.10);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullAuditRater::rateSurchargeForPeril(const ApacHullAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_AUDIT.SURCHARGEFORPERIL", 1.00);
    if (in.net_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullAuditRater::rateLevy(const ApacHullAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_AUDIT.LEVY", 1.10);
    if (in.priority > 25000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullAuditRater::rateDiscountForTerm(const ApacHullAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_AUDIT.DISCOUNTFORTERM", 0.95);
    if (in.priority > 25000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullAuditRater::rateLevyForTerm(const ApacHullAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_AUDIT.LEVYFORTERM", 1.00);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullAuditRater::rateExcessByAge(const ApacHullAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_AUDIT.EXCESSBYAGE", 1.25);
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

double ApacHullAuditRater::rateCommissionByAge(const ApacHullAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_AUDIT.COMMISSIONBYAGE", 1.10);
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

}  // namespace qnm::pricing
