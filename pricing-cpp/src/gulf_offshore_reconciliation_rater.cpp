// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_offshore_reconciliation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfOffshoreReconciliationRater::GulfOffshoreReconciliationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf offshore reconciliation");
    }
}

double GulfOffshoreReconciliationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfOffshoreReconciliationRater::baseRate(const GulfOffshoreReconciliationInput& in) const {
    const double rate = lookup("GULF_OFFSHORE_RECONCILIATION.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.exposure_amount)) * rate;
}

std::vector<std::string> GulfOffshoreReconciliationRater::validate(const GulfOffshoreReconciliationInput& in) const {
    std::vector<std::string> problems;
    if (in.reconciliation_no.empty()) problems.emplace_back("reconciliation no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    return problems;
}

double GulfOffshoreReconciliationRater::rateReserveByClass(const GulfOffshoreReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_RECONCILIATION.RESERVEBYCLASS", 1.25);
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

double GulfOffshoreReconciliationRater::rateCommissionByClass(const GulfOffshoreReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_RECONCILIATION.COMMISSIONBYCLASS", 0.85);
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

double GulfOffshoreReconciliationRater::rateDiscountForTerm(const GulfOffshoreReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_RECONCILIATION.DISCOUNTFORTERM", 1.00);
    if (in.exposure_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfOffshoreReconciliationRater::rateReserve(const GulfOffshoreReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_RECONCILIATION.RESERVE", 1.10);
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

double GulfOffshoreReconciliationRater::rateExcessByClass(const GulfOffshoreReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_RECONCILIATION.EXCESSBYCLASS", 1.25);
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

double GulfOffshoreReconciliationRater::rateDiscountByRoute(const GulfOffshoreReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_RECONCILIATION.DISCOUNTBYROUTE", 1.00);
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

double GulfOffshoreReconciliationRater::rateSurchargeByRoute(const GulfOffshoreReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_RECONCILIATION.SURCHARGEBYROUTE", 1.25);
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

double GulfOffshoreReconciliationRater::rateExcessByAge(const GulfOffshoreReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_RECONCILIATION.EXCESSBYAGE", 1.25);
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

}  // namespace qnm::pricing
