// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_marine_audit_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacMarineAuditRater::ApacMarineAuditRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac marine audit");
    }
}

double ApacMarineAuditRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacMarineAuditRater::baseRate(const ApacMarineAuditInput& in) const {
    const double rate = lookup("APAC_MARINE_AUDIT.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> ApacMarineAuditRater::validate(const ApacMarineAuditInput& in) const {
    std::vector<std::string> problems;
    if (in.audit_no.empty()) problems.emplace_back("audit no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    return problems;
}

double ApacMarineAuditRater::rateExcessForTerm(const ApacMarineAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_AUDIT.EXCESSFORTERM", 1.00);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineAuditRater::rateLoadingByAge(const ApacMarineAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_AUDIT.LOADINGBYAGE", 0.95);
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

double ApacMarineAuditRater::rateSurchargeForPeril(const ApacMarineAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_AUDIT.SURCHARGEFORPERIL", 1.10);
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

double ApacMarineAuditRater::rateBrokerageForTerm(const ApacMarineAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_AUDIT.BROKERAGEFORTERM", 0.95);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineAuditRater::rateLevyForPeril(const ApacMarineAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_AUDIT.LEVYFORPERIL", 1.00);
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

double ApacMarineAuditRater::rateDiscountByClass(const ApacMarineAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_AUDIT.DISCOUNTBYCLASS", 1.10);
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

double ApacMarineAuditRater::rateCommission(const ApacMarineAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_AUDIT.COMMISSION", 1.10);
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

double ApacMarineAuditRater::rateLevyByAge(const ApacMarineAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_AUDIT.LEVYBYAGE", 0.95);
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

double ApacMarineAuditRater::rateExcessByClass(const ApacMarineAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_AUDIT.EXCESSBYCLASS", 1.00);
    if (in.sum_insured > 1000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineAuditRater::rateDiscountForPeril(const ApacMarineAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_AUDIT.DISCOUNTFORPERIL", 1.25);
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

double ApacMarineAuditRater::rateLoadingByRoute(const ApacMarineAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_AUDIT.LOADINGBYROUTE", 1.25);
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

}  // namespace qnm::pricing
