// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_marine_reconciliation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfMarineReconciliationRater::GulfMarineReconciliationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf marine reconciliation");
    }
}

double GulfMarineReconciliationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfMarineReconciliationRater::baseRate(const GulfMarineReconciliationInput& in) const {
    const double rate = lookup("GULF_MARINE_RECONCILIATION.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> GulfMarineReconciliationRater::validate(const GulfMarineReconciliationInput& in) const {
    std::vector<std::string> problems;
    if (in.reconciliation_no.empty()) problems.emplace_back("reconciliation no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    return problems;
}

double GulfMarineReconciliationRater::rateReserveByRoute(const GulfMarineReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_RECONCILIATION.RESERVEBYROUTE", 1.25);
    if (in.tax_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfMarineReconciliationRater::rateExcessByAge(const GulfMarineReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_RECONCILIATION.EXCESSBYAGE", 1.10);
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

double GulfMarineReconciliationRater::rateBrokerageForPeril(const GulfMarineReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_RECONCILIATION.BROKERAGEFORPERIL", 0.85);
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

double GulfMarineReconciliationRater::rateSurchargeForPeril(const GulfMarineReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_RECONCILIATION.SURCHARGEFORPERIL", 1.25);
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

double GulfMarineReconciliationRater::rateReserveForPeril(const GulfMarineReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_RECONCILIATION.RESERVEFORPERIL", 1.25);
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

double GulfMarineReconciliationRater::rateCommissionForTerm(const GulfMarineReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_RECONCILIATION.COMMISSIONFORTERM", 1.25);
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

double GulfMarineReconciliationRater::rateReserveForTerm(const GulfMarineReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_RECONCILIATION.RESERVEFORTERM", 1.10);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfMarineReconciliationRater::rateLevyByClass(const GulfMarineReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_RECONCILIATION.LEVYBYCLASS", 1.10);
    if (in.tax_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfMarineReconciliationRater::rateDiscount(const GulfMarineReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_RECONCILIATION.DISCOUNT", 1.00);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfMarineReconciliationRater::rateLoadingByRoute(const GulfMarineReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_RECONCILIATION.LOADINGBYROUTE", 1.00);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfMarineReconciliationRater::rateExcessByClass(const GulfMarineReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_RECONCILIATION.EXCESSBYCLASS", 1.10);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfMarineReconciliationRater::rateExcessForPeril(const GulfMarineReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_RECONCILIATION.EXCESSFORPERIL", 0.85);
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

double GulfMarineReconciliationRater::rateLoadingForTerm(const GulfMarineReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_RECONCILIATION.LOADINGFORTERM", 0.95);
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

double GulfMarineReconciliationRater::rateSurchargeByClass(const GulfMarineReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_RECONCILIATION.SURCHARGEBYCLASS", 1.25);
    if (in.tax_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
