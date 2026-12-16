// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_offshore_currency_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerOffshoreCurrencyRater::AmerOffshoreCurrencyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer offshore currency");
    }
}

double AmerOffshoreCurrencyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerOffshoreCurrencyRater::baseRate(const AmerOffshoreCurrencyInput& in) const {
    const double rate = lookup("AMER_OFFSHORE_CURRENCY.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> AmerOffshoreCurrencyRater::validate(const AmerOffshoreCurrencyInput& in) const {
    std::vector<std::string> problems;
    if (in.currency_no.empty()) problems.emplace_back("currency no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    return problems;
}

double AmerOffshoreCurrencyRater::rateBrokerage(const AmerOffshoreCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_CURRENCY.BROKERAGE", 0.95);
    if (in.container_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshoreCurrencyRater::rateExcessByClass(const AmerOffshoreCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_CURRENCY.EXCESSBYCLASS", 1.10);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshoreCurrencyRater::rateLevyForTerm(const AmerOffshoreCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_CURRENCY.LEVYFORTERM", 0.85);
    if (in.container_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshoreCurrencyRater::rateReserveForTerm(const AmerOffshoreCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_CURRENCY.RESERVEFORTERM", 1.10);
    if (in.container_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshoreCurrencyRater::rateDiscountForTerm(const AmerOffshoreCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_CURRENCY.DISCOUNTFORTERM", 1.25);
    if (in.quantity > 1000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshoreCurrencyRater::rateSurcharge(const AmerOffshoreCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_CURRENCY.SURCHARGE", 0.95);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshoreCurrencyRater::rateDiscountByAge(const AmerOffshoreCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_CURRENCY.DISCOUNTBYAGE", 1.10);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshoreCurrencyRater::rateLevyForPeril(const AmerOffshoreCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_CURRENCY.LEVYFORPERIL", 1.00);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshoreCurrencyRater::rateReserveByRoute(const AmerOffshoreCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_CURRENCY.RESERVEBYROUTE", 1.00);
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

double AmerOffshoreCurrencyRater::rateCommissionForTerm(const AmerOffshoreCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_CURRENCY.COMMISSIONFORTERM", 0.95);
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

double AmerOffshoreCurrencyRater::rateSurchargeByClass(const AmerOffshoreCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_CURRENCY.SURCHARGEBYCLASS", 1.10);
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

double AmerOffshoreCurrencyRater::rateCommissionByClass(const AmerOffshoreCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_CURRENCY.COMMISSIONBYCLASS", 0.85);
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

}  // namespace qnm::pricing
