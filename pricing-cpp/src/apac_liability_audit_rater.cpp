// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_liability_audit_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacLiabilityAuditRater::ApacLiabilityAuditRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac liability audit");
    }
}

double ApacLiabilityAuditRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacLiabilityAuditRater::baseRate(const ApacLiabilityAuditInput& in) const {
    const double rate = lookup("APAC_LIABILITY_AUDIT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> ApacLiabilityAuditRater::validate(const ApacLiabilityAuditInput& in) const {
    std::vector<std::string> problems;
    if (in.audit_no.empty()) problems.emplace_back("audit no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    return problems;
}

double ApacLiabilityAuditRater::rateBrokerage(const ApacLiabilityAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_AUDIT.BROKERAGE", 0.85);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityAuditRater::rateLevyByAge(const ApacLiabilityAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_AUDIT.LEVYBYAGE", 0.95);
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

double ApacLiabilityAuditRater::rateLoadingByRoute(const ApacLiabilityAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_AUDIT.LOADINGBYROUTE", 1.10);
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

double ApacLiabilityAuditRater::rateReserveByAge(const ApacLiabilityAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_AUDIT.RESERVEBYAGE", 1.00);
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

double ApacLiabilityAuditRater::rateSurchargeByClass(const ApacLiabilityAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_AUDIT.SURCHARGEBYCLASS", 1.25);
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

double ApacLiabilityAuditRater::rateLevyForTerm(const ApacLiabilityAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_AUDIT.LEVYFORTERM", 1.25);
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

double ApacLiabilityAuditRater::rateLoadingForTerm(const ApacLiabilityAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_AUDIT.LOADINGFORTERM", 1.10);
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

}  // namespace qnm::pricing
