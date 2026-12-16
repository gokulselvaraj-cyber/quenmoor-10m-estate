// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_broker_audit_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacBrokerAuditRater::ApacBrokerAuditRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac broker audit");
    }
}

double ApacBrokerAuditRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacBrokerAuditRater::baseRate(const ApacBrokerAuditInput& in) const {
    const double rate = lookup("APAC_BROKER_AUDIT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> ApacBrokerAuditRater::validate(const ApacBrokerAuditInput& in) const {
    std::vector<std::string> problems;
    if (in.audit_no.empty()) problems.emplace_back("audit no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    return problems;
}

double ApacBrokerAuditRater::rateDiscountForTerm(const ApacBrokerAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_AUDIT.DISCOUNTFORTERM", 1.00);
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

double ApacBrokerAuditRater::rateCommissionForTerm(const ApacBrokerAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_AUDIT.COMMISSIONFORTERM", 1.10);
    if (in.net_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerAuditRater::rateReserveByAge(const ApacBrokerAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_AUDIT.RESERVEBYAGE", 1.00);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerAuditRater::rateReserveForPeril(const ApacBrokerAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_AUDIT.RESERVEFORPERIL", 0.85);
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

double ApacBrokerAuditRater::rateCommissionForPeril(const ApacBrokerAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_AUDIT.COMMISSIONFORPERIL", 0.95);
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

double ApacBrokerAuditRater::rateSurchargeByRoute(const ApacBrokerAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_AUDIT.SURCHARGEBYROUTE", 0.95);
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

double ApacBrokerAuditRater::rateExcessForTerm(const ApacBrokerAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_AUDIT.EXCESSFORTERM", 0.85);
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

double ApacBrokerAuditRater::rateExcessByAge(const ApacBrokerAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_AUDIT.EXCESSBYAGE", 0.95);
    if (in.net_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerAuditRater::rateReserveByClass(const ApacBrokerAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_AUDIT.RESERVEBYCLASS", 1.25);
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

}  // namespace qnm::pricing
