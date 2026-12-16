// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_marine_currency_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacMarineCurrencyRater::ApacMarineCurrencyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac marine currency");
    }
}

double ApacMarineCurrencyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacMarineCurrencyRater::baseRate(const ApacMarineCurrencyInput& in) const {
    const double rate = lookup("APAC_MARINE_CURRENCY.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> ApacMarineCurrencyRater::validate(const ApacMarineCurrencyInput& in) const {
    std::vector<std::string> problems;
    if (in.currency_no.empty()) problems.emplace_back("currency no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    return problems;
}

double ApacMarineCurrencyRater::rateLoadingByRoute(const ApacMarineCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_CURRENCY.LOADINGBYROUTE", 1.00);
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

double ApacMarineCurrencyRater::rateReserveForPeril(const ApacMarineCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_CURRENCY.RESERVEFORPERIL", 0.85);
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

double ApacMarineCurrencyRater::rateExcess(const ApacMarineCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_CURRENCY.EXCESS", 1.10);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineCurrencyRater::rateReserveByAge(const ApacMarineCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_CURRENCY.RESERVEBYAGE", 0.85);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineCurrencyRater::rateSurchargeByAge(const ApacMarineCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_CURRENCY.SURCHARGEBYAGE", 1.00);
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

double ApacMarineCurrencyRater::rateReserveByClass(const ApacMarineCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_CURRENCY.RESERVEBYCLASS", 1.10);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineCurrencyRater::rateLoadingForTerm(const ApacMarineCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_CURRENCY.LOADINGFORTERM", 1.00);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineCurrencyRater::rateDiscount(const ApacMarineCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_CURRENCY.DISCOUNT", 1.10);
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

double ApacMarineCurrencyRater::rateLevyByRoute(const ApacMarineCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_CURRENCY.LEVYBYROUTE", 1.00);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineCurrencyRater::rateDiscountByRoute(const ApacMarineCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_CURRENCY.DISCOUNTBYROUTE", 0.85);
    if (in.sum_insured > 50000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineCurrencyRater::rateReserveForTerm(const ApacMarineCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_CURRENCY.RESERVEFORTERM", 1.10);
    if (in.rate_pct > 50000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineCurrencyRater::rateBrokerageByAge(const ApacMarineCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_CURRENCY.BROKERAGEBYAGE", 1.00);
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

double ApacMarineCurrencyRater::rateCommissionByClass(const ApacMarineCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_CURRENCY.COMMISSIONBYCLASS", 0.95);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
