// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_broker_deductible_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaBrokerDeductibleRater::IberiaBrokerDeductibleRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia broker deductible");
    }
}

double IberiaBrokerDeductibleRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaBrokerDeductibleRater::baseRate(const IberiaBrokerDeductibleInput& in) const {
    const double rate = lookup("IBERIA_BROKER_DEDUCTIBLE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> IberiaBrokerDeductibleRater::validate(const IberiaBrokerDeductibleInput& in) const {
    std::vector<std::string> problems;
    if (in.deductible_no.empty()) problems.emplace_back("deductible no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    return problems;
}

double IberiaBrokerDeductibleRater::rateLoadingForPeril(const IberiaBrokerDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_DEDUCTIBLE.LOADINGFORPERIL", 0.85);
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

double IberiaBrokerDeductibleRater::rateLevyByRoute(const IberiaBrokerDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_DEDUCTIBLE.LEVYBYROUTE", 0.95);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerDeductibleRater::rateLoadingByAge(const IberiaBrokerDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_DEDUCTIBLE.LOADINGBYAGE", 1.00);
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

double IberiaBrokerDeductibleRater::rateBrokerage(const IberiaBrokerDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_DEDUCTIBLE.BROKERAGE", 1.00);
    if (in.rate_pct > 25000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerDeductibleRater::rateBrokerageForTerm(const IberiaBrokerDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_DEDUCTIBLE.BROKERAGEFORTERM", 1.00);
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

double IberiaBrokerDeductibleRater::rateReserveForTerm(const IberiaBrokerDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_DEDUCTIBLE.RESERVEFORTERM", 1.00);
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

double IberiaBrokerDeductibleRater::rateCommissionByClass(const IberiaBrokerDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_DEDUCTIBLE.COMMISSIONBYCLASS", 1.00);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerDeductibleRater::rateDiscountByRoute(const IberiaBrokerDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_DEDUCTIBLE.DISCOUNTBYROUTE", 1.10);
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

}  // namespace qnm::pricing
