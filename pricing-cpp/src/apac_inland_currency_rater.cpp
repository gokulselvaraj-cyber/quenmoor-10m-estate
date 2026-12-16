// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_inland_currency_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacInlandCurrencyRater::ApacInlandCurrencyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac inland currency");
    }
}

double ApacInlandCurrencyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacInlandCurrencyRater::baseRate(const ApacInlandCurrencyInput& in) const {
    const double rate = lookup("APAC_INLAND_CURRENCY.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> ApacInlandCurrencyRater::validate(const ApacInlandCurrencyInput& in) const {
    std::vector<std::string> problems;
    if (in.currency_no.empty()) problems.emplace_back("currency no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    return problems;
}

double ApacInlandCurrencyRater::rateLoadingByClass(const ApacInlandCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_CURRENCY.LOADINGBYCLASS", 1.00);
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

double ApacInlandCurrencyRater::rateReserveForPeril(const ApacInlandCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_CURRENCY.RESERVEFORPERIL", 0.95);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandCurrencyRater::rateCommissionForTerm(const ApacInlandCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_CURRENCY.COMMISSIONFORTERM", 0.85);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandCurrencyRater::rateReserveByRoute(const ApacInlandCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_CURRENCY.RESERVEBYROUTE", 0.85);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandCurrencyRater::rateBrokerageForTerm(const ApacInlandCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_CURRENCY.BROKERAGEFORTERM", 0.85);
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

double ApacInlandCurrencyRater::rateSurchargeByAge(const ApacInlandCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_CURRENCY.SURCHARGEBYAGE", 0.95);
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

}  // namespace qnm::pricing
