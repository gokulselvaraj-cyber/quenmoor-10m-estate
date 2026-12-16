// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/inland_audit_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

InlandAuditRater::InlandAuditRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for inland audit");
    }
}

double InlandAuditRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double InlandAuditRater::baseRate(const InlandAuditInput& in) const {
    const double rate = lookup("INLAND_AUDIT.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> InlandAuditRater::validate(const InlandAuditInput& in) const {
    std::vector<std::string> problems;
    if (in.audit_no.empty()) problems.emplace_back("audit no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    return problems;
}

double InlandAuditRater::rateReserveByAge(const InlandAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_AUDIT.RESERVEBYAGE", 0.95);
    if (in.tax_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandAuditRater::rateCommissionByRoute(const InlandAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_AUDIT.COMMISSIONBYROUTE", 0.95);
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

double InlandAuditRater::rateDiscount(const InlandAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_AUDIT.DISCOUNT", 1.00);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandAuditRater::rateReserveForPeril(const InlandAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_AUDIT.RESERVEFORPERIL", 0.85);
    if (in.line_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandAuditRater::rateDiscountForTerm(const InlandAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_AUDIT.DISCOUNTFORTERM", 0.85);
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

double InlandAuditRater::rateSurcharge(const InlandAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_AUDIT.SURCHARGE", 0.95);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandAuditRater::rateReserveByClass(const InlandAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_AUDIT.RESERVEBYCLASS", 0.85);
    if (in.line_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandAuditRater::rateCommissionByAge(const InlandAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_AUDIT.COMMISSIONBYAGE", 1.00);
    if (in.line_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandAuditRater::rateCommission(const InlandAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_AUDIT.COMMISSION", 0.85);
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

}  // namespace qnm::pricing
