// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_liability_audit_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerLiabilityAuditRater::AmerLiabilityAuditRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer liability audit");
    }
}

double AmerLiabilityAuditRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerLiabilityAuditRater::baseRate(const AmerLiabilityAuditInput& in) const {
    const double rate = lookup("AMER_LIABILITY_AUDIT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.exposure_amount)) * rate;
}

std::vector<std::string> AmerLiabilityAuditRater::validate(const AmerLiabilityAuditInput& in) const {
    std::vector<std::string> problems;
    if (in.audit_no.empty()) problems.emplace_back("audit no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    return problems;
}

double AmerLiabilityAuditRater::rateExcessByRoute(const AmerLiabilityAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_AUDIT.EXCESSBYROUTE", 1.10);
    if (in.exposure_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityAuditRater::rateDiscountForPeril(const AmerLiabilityAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_AUDIT.DISCOUNTFORPERIL", 1.00);
    if (in.exposure_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityAuditRater::rateReserveByRoute(const AmerLiabilityAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_AUDIT.RESERVEBYROUTE", 1.25);
    if (in.exposure_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityAuditRater::rateBrokerageByClass(const AmerLiabilityAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_AUDIT.BROKERAGEBYCLASS", 1.10);
    if (in.exposure_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityAuditRater::rateBrokerageForTerm(const AmerLiabilityAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_AUDIT.BROKERAGEFORTERM", 1.25);
    if (in.exposure_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityAuditRater::rateExcessForPeril(const AmerLiabilityAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_AUDIT.EXCESSFORPERIL", 1.25);
    if (in.exposure_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityAuditRater::rateReserveByAge(const AmerLiabilityAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_AUDIT.RESERVEBYAGE", 1.25);
    if (in.exposure_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityAuditRater::rateLoadingForPeril(const AmerLiabilityAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_AUDIT.LOADINGFORPERIL", 0.95);
    if (in.exposure_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityAuditRater::rateDiscountByRoute(const AmerLiabilityAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_AUDIT.DISCOUNTBYROUTE", 1.25);
    if (in.exposure_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityAuditRater::rateSurchargeForTerm(const AmerLiabilityAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_AUDIT.SURCHARGEFORTERM", 1.25);
    if (in.exposure_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityAuditRater::rateReserveByClass(const AmerLiabilityAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_AUDIT.RESERVEBYCLASS", 1.00);
    if (in.exposure_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityAuditRater::rateSurcharge(const AmerLiabilityAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_AUDIT.SURCHARGE", 0.85);
    if (in.exposure_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityAuditRater::rateSurchargeByRoute(const AmerLiabilityAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_AUDIT.SURCHARGEBYROUTE", 0.85);
    if (in.exposure_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
