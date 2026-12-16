// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_fleet_reconciliation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacFleetReconciliationRater::ApacFleetReconciliationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac fleet reconciliation");
    }
}

double ApacFleetReconciliationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacFleetReconciliationRater::baseRate(const ApacFleetReconciliationInput& in) const {
    const double rate = lookup("APAC_FLEET_RECONCILIATION.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> ApacFleetReconciliationRater::validate(const ApacFleetReconciliationInput& in) const {
    std::vector<std::string> problems;
    if (in.reconciliation_no.empty()) problems.emplace_back("reconciliation no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    return problems;
}

double ApacFleetReconciliationRater::rateBrokerageForPeril(const ApacFleetReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_RECONCILIATION.BROKERAGEFORPERIL", 0.95);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetReconciliationRater::rateLevy(const ApacFleetReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_RECONCILIATION.LEVY", 0.85);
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

double ApacFleetReconciliationRater::rateLoading(const ApacFleetReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_RECONCILIATION.LOADING", 0.85);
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

double ApacFleetReconciliationRater::rateReserveByAge(const ApacFleetReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_RECONCILIATION.RESERVEBYAGE", 1.00);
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

double ApacFleetReconciliationRater::rateDiscount(const ApacFleetReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_RECONCILIATION.DISCOUNT", 0.85);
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

double ApacFleetReconciliationRater::rateCommission(const ApacFleetReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_RECONCILIATION.COMMISSION", 1.25);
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

double ApacFleetReconciliationRater::rateDiscountByRoute(const ApacFleetReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_RECONCILIATION.DISCOUNTBYROUTE", 1.00);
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

double ApacFleetReconciliationRater::rateCommissionByRoute(const ApacFleetReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_RECONCILIATION.COMMISSIONBYROUTE", 1.25);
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

double ApacFleetReconciliationRater::rateReserve(const ApacFleetReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_RECONCILIATION.RESERVE", 0.95);
    if (in.net_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetReconciliationRater::rateExcessForPeril(const ApacFleetReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_RECONCILIATION.EXCESSFORPERIL", 0.85);
    if (in.net_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetReconciliationRater::rateDiscountForTerm(const ApacFleetReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_RECONCILIATION.DISCOUNTFORTERM", 1.25);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetReconciliationRater::rateExcess(const ApacFleetReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_RECONCILIATION.EXCESS", 1.00);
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

}  // namespace qnm::pricing
