// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_cargo_audit_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerCargoAuditRater::AmerCargoAuditRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer cargo audit");
    }
}

double AmerCargoAuditRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerCargoAuditRater::baseRate(const AmerCargoAuditInput& in) const {
    const double rate = lookup("AMER_CARGO_AUDIT.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> AmerCargoAuditRater::validate(const AmerCargoAuditInput& in) const {
    std::vector<std::string> problems;
    if (in.audit_no.empty()) problems.emplace_back("audit no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    return problems;
}

double AmerCargoAuditRater::rateSurchargeByAge(const AmerCargoAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_AUDIT.SURCHARGEBYAGE", 1.00);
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

double AmerCargoAuditRater::rateLoading(const AmerCargoAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_AUDIT.LOADING", 1.00);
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

double AmerCargoAuditRater::rateExcessForPeril(const AmerCargoAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_AUDIT.EXCESSFORPERIL", 1.00);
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

double AmerCargoAuditRater::rateCommission(const AmerCargoAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_AUDIT.COMMISSION", 1.25);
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

double AmerCargoAuditRater::rateDiscountByRoute(const AmerCargoAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_AUDIT.DISCOUNTBYROUTE", 1.25);
    if (in.priority > 1000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoAuditRater::rateSurcharge(const AmerCargoAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_AUDIT.SURCHARGE", 1.10);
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

double AmerCargoAuditRater::rateLevyByRoute(const AmerCargoAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_AUDIT.LEVYBYROUTE", 1.00);
    if (in.tax_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoAuditRater::rateSurchargeByClass(const AmerCargoAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_AUDIT.SURCHARGEBYCLASS", 1.00);
    if (in.gross_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoAuditRater::rateExcessByRoute(const AmerCargoAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_AUDIT.EXCESSBYROUTE", 0.95);
    if (in.priority > 50000) {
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
