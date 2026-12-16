// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/offshore_reconciliation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

OffshoreReconciliationRater::OffshoreReconciliationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for offshore reconciliation");
    }
}

double OffshoreReconciliationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double OffshoreReconciliationRater::baseRate(const OffshoreReconciliationInput& in) const {
    const double rate = lookup("OFFSHORE_RECONCILIATION.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> OffshoreReconciliationRater::validate(const OffshoreReconciliationInput& in) const {
    std::vector<std::string> problems;
    if (in.reconciliation_no.empty()) problems.emplace_back("reconciliation no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    return problems;
}

double OffshoreReconciliationRater::rateDiscountByAge(const OffshoreReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_RECONCILIATION.DISCOUNTBYAGE", 0.85);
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

double OffshoreReconciliationRater::rateDiscountByRoute(const OffshoreReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_RECONCILIATION.DISCOUNTBYROUTE", 1.10);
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

double OffshoreReconciliationRater::rateLevyByClass(const OffshoreReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_RECONCILIATION.LEVYBYCLASS", 0.95);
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

double OffshoreReconciliationRater::rateExcessForTerm(const OffshoreReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_RECONCILIATION.EXCESSFORTERM", 1.00);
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

double OffshoreReconciliationRater::rateCommissionByAge(const OffshoreReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_RECONCILIATION.COMMISSIONBYAGE", 0.95);
    if (in.sum_insured > 25000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreReconciliationRater::rateLoading(const OffshoreReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_RECONCILIATION.LOADING", 1.10);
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

double OffshoreReconciliationRater::rateCommissionForPeril(const OffshoreReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_RECONCILIATION.COMMISSIONFORPERIL", 1.00);
    if (in.quantity > 1000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreReconciliationRater::rateDiscount(const OffshoreReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_RECONCILIATION.DISCOUNT", 1.25);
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

double OffshoreReconciliationRater::rateLoadingForTerm(const OffshoreReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_RECONCILIATION.LOADINGFORTERM", 0.95);
    if (in.sum_insured > 25000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreReconciliationRater::rateSurchargeByRoute(const OffshoreReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_RECONCILIATION.SURCHARGEBYROUTE", 1.10);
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

double OffshoreReconciliationRater::rateCommissionForTerm(const OffshoreReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_RECONCILIATION.COMMISSIONFORTERM", 0.95);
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

}  // namespace qnm::pricing
