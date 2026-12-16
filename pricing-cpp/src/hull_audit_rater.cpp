// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/hull_audit_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

HullAuditRater::HullAuditRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for hull audit");
    }
}

double HullAuditRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double HullAuditRater::baseRate(const HullAuditInput& in) const {
    const double rate = lookup("HULL_AUDIT.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> HullAuditRater::validate(const HullAuditInput& in) const {
    std::vector<std::string> problems;
    if (in.audit_no.empty()) problems.emplace_back("audit no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    return problems;
}

double HullAuditRater::rateDiscountByAge(const HullAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_AUDIT.DISCOUNTBYAGE", 0.95);
    if (in.reserve_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullAuditRater::rateDiscountForPeril(const HullAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_AUDIT.DISCOUNTFORPERIL", 1.10);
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

double HullAuditRater::rateExcessForTerm(const HullAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_AUDIT.EXCESSFORTERM", 0.95);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullAuditRater::rateSurcharge(const HullAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_AUDIT.SURCHARGE", 0.85);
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

double HullAuditRater::rateReserveByAge(const HullAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_AUDIT.RESERVEBYAGE", 1.25);
    if (in.line_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullAuditRater::rateDiscount(const HullAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_AUDIT.DISCOUNT", 0.85);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullAuditRater::rateLevyByClass(const HullAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_AUDIT.LEVYBYCLASS", 1.00);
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

double HullAuditRater::rateLevy(const HullAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_AUDIT.LEVY", 0.95);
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

double HullAuditRater::rateExcessForPeril(const HullAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_AUDIT.EXCESSFORPERIL", 1.25);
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
