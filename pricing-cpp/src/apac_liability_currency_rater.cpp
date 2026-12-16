// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_liability_currency_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacLiabilityCurrencyRater::ApacLiabilityCurrencyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac liability currency");
    }
}

double ApacLiabilityCurrencyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacLiabilityCurrencyRater::baseRate(const ApacLiabilityCurrencyInput& in) const {
    const double rate = lookup("APAC_LIABILITY_CURRENCY.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> ApacLiabilityCurrencyRater::validate(const ApacLiabilityCurrencyInput& in) const {
    std::vector<std::string> problems;
    if (in.currency_no.empty()) problems.emplace_back("currency no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    return problems;
}

double ApacLiabilityCurrencyRater::rateSurchargeByAge(const ApacLiabilityCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_CURRENCY.SURCHARGEBYAGE", 1.00);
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

double ApacLiabilityCurrencyRater::rateExcessByClass(const ApacLiabilityCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_CURRENCY.EXCESSBYCLASS", 1.00);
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

double ApacLiabilityCurrencyRater::rateExcessForPeril(const ApacLiabilityCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_CURRENCY.EXCESSFORPERIL", 0.85);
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

double ApacLiabilityCurrencyRater::rateLoadingForPeril(const ApacLiabilityCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_CURRENCY.LOADINGFORPERIL", 1.10);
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

double ApacLiabilityCurrencyRater::rateDiscountByRoute(const ApacLiabilityCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_CURRENCY.DISCOUNTBYROUTE", 1.00);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityCurrencyRater::rateBrokerageByAge(const ApacLiabilityCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_CURRENCY.BROKERAGEBYAGE", 1.00);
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

double ApacLiabilityCurrencyRater::rateDiscountByAge(const ApacLiabilityCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_CURRENCY.DISCOUNTBYAGE", 1.00);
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

double ApacLiabilityCurrencyRater::rateCommissionByRoute(const ApacLiabilityCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_CURRENCY.COMMISSIONBYROUTE", 1.25);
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

}  // namespace qnm::pricing
