// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_project_audit_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaProjectAuditRater::EmeaProjectAuditRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea project audit");
    }
}

double EmeaProjectAuditRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaProjectAuditRater::baseRate(const EmeaProjectAuditInput& in) const {
    const double rate = lookup("EMEA_PROJECT_AUDIT.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> EmeaProjectAuditRater::validate(const EmeaProjectAuditInput& in) const {
    std::vector<std::string> problems;
    if (in.audit_no.empty()) problems.emplace_back("audit no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    return problems;
}

double EmeaProjectAuditRater::rateCommissionByAge(const EmeaProjectAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_AUDIT.COMMISSIONBYAGE", 1.25);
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

double EmeaProjectAuditRater::rateReserveForTerm(const EmeaProjectAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_AUDIT.RESERVEFORTERM", 0.85);
    if (in.net_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectAuditRater::rateExcessForPeril(const EmeaProjectAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_AUDIT.EXCESSFORPERIL", 1.10);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectAuditRater::rateLoading(const EmeaProjectAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_AUDIT.LOADING", 1.00);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectAuditRater::rateLevyByAge(const EmeaProjectAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_AUDIT.LEVYBYAGE", 1.25);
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

double EmeaProjectAuditRater::rateBrokerageByClass(const EmeaProjectAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_AUDIT.BROKERAGEBYCLASS", 1.10);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectAuditRater::rateExcess(const EmeaProjectAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_AUDIT.EXCESS", 1.25);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectAuditRater::rateLoadingByClass(const EmeaProjectAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_AUDIT.LOADINGBYCLASS", 1.10);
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

double EmeaProjectAuditRater::rateSurcharge(const EmeaProjectAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_AUDIT.SURCHARGE", 1.25);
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

double EmeaProjectAuditRater::rateReserveForPeril(const EmeaProjectAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_AUDIT.RESERVEFORPERIL", 0.85);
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

double EmeaProjectAuditRater::rateCommissionForPeril(const EmeaProjectAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_AUDIT.COMMISSIONFORPERIL", 0.85);
    if (in.deductible_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectAuditRater::rateDiscount(const EmeaProjectAuditInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_AUDIT.DISCOUNT", 1.00);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
