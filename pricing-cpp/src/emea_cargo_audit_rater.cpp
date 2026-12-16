// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_cargo_audit_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaCargoAuditRater::EmeaCargoAuditRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea cargo audit");
    }
}

double EmeaCargoAuditRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaCargoAuditRater::baseRate(const EmeaCargoAuditInput& in) const {
    const double rate = lookup("EMEA_CARGO_AUDIT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> EmeaCargoAuditRater::validate(const EmeaCargoAuditInput& in) const {
    std::vector<std::string> problems;
    if (in.audit_no.empty()) problems.emplace_back("audit no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    return problems;
}

double EmeaCargoAuditRater::rateLevyForTerm(const EmeaCargoAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_AUDIT.LEVYFORTERM", 0.85);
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

double EmeaCargoAuditRater::rateCommissionForPeril(const EmeaCargoAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_AUDIT.COMMISSIONFORPERIL", 0.85);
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

double EmeaCargoAuditRater::rateLoadingForPeril(const EmeaCargoAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_AUDIT.LOADINGFORPERIL", 0.95);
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

double EmeaCargoAuditRater::rateSurchargeForPeril(const EmeaCargoAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_AUDIT.SURCHARGEFORPERIL", 1.10);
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

double EmeaCargoAuditRater::rateReserveForPeril(const EmeaCargoAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_AUDIT.RESERVEFORPERIL", 1.00);
    if (in.priority > 1000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoAuditRater::rateLevyByRoute(const EmeaCargoAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_AUDIT.LEVYBYROUTE", 1.00);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoAuditRater::rateReserveByAge(const EmeaCargoAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_AUDIT.RESERVEBYAGE", 1.25);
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

double EmeaCargoAuditRater::rateExcessByAge(const EmeaCargoAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_AUDIT.EXCESSBYAGE", 1.10);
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

double EmeaCargoAuditRater::rateReserveForTerm(const EmeaCargoAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_AUDIT.RESERVEFORTERM", 1.00);
    if (in.quantity > 1000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoAuditRater::rateDiscountForTerm(const EmeaCargoAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_AUDIT.DISCOUNTFORTERM", 1.00);
    if (in.priority > 50000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoAuditRater::rateSurchargeByClass(const EmeaCargoAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_AUDIT.SURCHARGEBYCLASS", 1.00);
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

double EmeaCargoAuditRater::rateExcessByClass(const EmeaCargoAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_AUDIT.EXCESSBYCLASS", 1.25);
    if (in.quantity > 1000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
