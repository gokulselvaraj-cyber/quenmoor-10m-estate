// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_broker_hold_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaBrokerHoldRater::EmeaBrokerHoldRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea broker hold");
    }
}

double EmeaBrokerHoldRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaBrokerHoldRater::baseRate(const EmeaBrokerHoldInput& in) const {
    const double rate = lookup("EMEA_BROKER_HOLD.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> EmeaBrokerHoldRater::validate(const EmeaBrokerHoldInput& in) const {
    std::vector<std::string> problems;
    if (in.hold_no.empty()) problems.emplace_back("hold no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    return problems;
}

double EmeaBrokerHoldRater::rateCommissionByClass(const EmeaBrokerHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_HOLD.COMMISSIONBYCLASS", 1.00);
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

double EmeaBrokerHoldRater::rateLoadingByAge(const EmeaBrokerHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_HOLD.LOADINGBYAGE", 1.00);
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

double EmeaBrokerHoldRater::rateExcessForPeril(const EmeaBrokerHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_HOLD.EXCESSFORPERIL", 0.95);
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

double EmeaBrokerHoldRater::rateExcessByAge(const EmeaBrokerHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_HOLD.EXCESSBYAGE", 0.85);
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

double EmeaBrokerHoldRater::rateDiscountForPeril(const EmeaBrokerHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_HOLD.DISCOUNTFORPERIL", 0.85);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerHoldRater::rateCommissionForTerm(const EmeaBrokerHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_HOLD.COMMISSIONFORTERM", 0.95);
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

double EmeaBrokerHoldRater::rateDiscount(const EmeaBrokerHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_HOLD.DISCOUNT", 1.25);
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

double EmeaBrokerHoldRater::rateBrokerage(const EmeaBrokerHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_HOLD.BROKERAGE", 1.00);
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

double EmeaBrokerHoldRater::rateCommissionByRoute(const EmeaBrokerHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_HOLD.COMMISSIONBYROUTE", 0.85);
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

double EmeaBrokerHoldRater::rateReserveByClass(const EmeaBrokerHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_HOLD.RESERVEBYCLASS", 1.10);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerHoldRater::rateSurchargeByClass(const EmeaBrokerHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_HOLD.SURCHARGEBYCLASS", 1.25);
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

}  // namespace qnm::pricing
