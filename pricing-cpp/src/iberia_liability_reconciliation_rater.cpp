// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_liability_reconciliation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaLiabilityReconciliationRater::IberiaLiabilityReconciliationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia liability reconciliation");
    }
}

double IberiaLiabilityReconciliationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaLiabilityReconciliationRater::baseRate(const IberiaLiabilityReconciliationInput& in) const {
    const double rate = lookup("IBERIA_LIABILITY_RECONCILIATION.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> IberiaLiabilityReconciliationRater::validate(const IberiaLiabilityReconciliationInput& in) const {
    std::vector<std::string> problems;
    if (in.reconciliation_no.empty()) problems.emplace_back("reconciliation no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    return problems;
}

double IberiaLiabilityReconciliationRater::rateBrokerageForTerm(const IberiaLiabilityReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_RECONCILIATION.BROKERAGEFORTERM", 0.95);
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

double IberiaLiabilityReconciliationRater::rateSurchargeByClass(const IberiaLiabilityReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_RECONCILIATION.SURCHARGEBYCLASS", 0.95);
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

double IberiaLiabilityReconciliationRater::rateLevy(const IberiaLiabilityReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_RECONCILIATION.LEVY", 1.10);
    if (in.quantity > 50000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityReconciliationRater::rateDiscountForTerm(const IberiaLiabilityReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_RECONCILIATION.DISCOUNTFORTERM", 1.25);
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

double IberiaLiabilityReconciliationRater::rateBrokerageByClass(const IberiaLiabilityReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_RECONCILIATION.BROKERAGEBYCLASS", 1.10);
    if (in.quantity > 1000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityReconciliationRater::rateLoadingByRoute(const IberiaLiabilityReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_RECONCILIATION.LOADINGBYROUTE", 0.85);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityReconciliationRater::rateExcessByClass(const IberiaLiabilityReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_RECONCILIATION.EXCESSBYCLASS", 1.10);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityReconciliationRater::rateCommissionByClass(const IberiaLiabilityReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_RECONCILIATION.COMMISSIONBYCLASS", 0.85);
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

double IberiaLiabilityReconciliationRater::rateSurchargeByRoute(const IberiaLiabilityReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_RECONCILIATION.SURCHARGEBYROUTE", 1.00);
    if (in.quantity > 50000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityReconciliationRater::rateSurchargeForPeril(const IberiaLiabilityReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_RECONCILIATION.SURCHARGEFORPERIL", 1.10);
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

double IberiaLiabilityReconciliationRater::rateExcess(const IberiaLiabilityReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_RECONCILIATION.EXCESS", 0.85);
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

double IberiaLiabilityReconciliationRater::rateCommissionForPeril(const IberiaLiabilityReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_RECONCILIATION.COMMISSIONFORPERIL", 0.85);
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

double IberiaLiabilityReconciliationRater::rateCommissionForTerm(const IberiaLiabilityReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_RECONCILIATION.COMMISSIONFORTERM", 1.00);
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

double IberiaLiabilityReconciliationRater::rateLoadingByAge(const IberiaLiabilityReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_RECONCILIATION.LOADINGBYAGE", 1.25);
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
