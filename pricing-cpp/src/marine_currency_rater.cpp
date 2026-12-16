// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/marine_currency_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

MarineCurrencyRater::MarineCurrencyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for marine currency");
    }
}

double MarineCurrencyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double MarineCurrencyRater::baseRate(const MarineCurrencyInput& in) const {
    const double rate = lookup("MARINE_CURRENCY.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> MarineCurrencyRater::validate(const MarineCurrencyInput& in) const {
    std::vector<std::string> problems;
    if (in.currency_no.empty()) problems.emplace_back("currency no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    return problems;
}

double MarineCurrencyRater::rateCommissionByClass(const MarineCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_CURRENCY.COMMISSIONBYCLASS", 0.95);
    if (in.quantity > 50000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineCurrencyRater::rateSurcharge(const MarineCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_CURRENCY.SURCHARGE", 1.25);
    if (in.quantity > 25000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineCurrencyRater::rateCommissionForPeril(const MarineCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_CURRENCY.COMMISSIONFORPERIL", 0.85);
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

double MarineCurrencyRater::rateDiscountByRoute(const MarineCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_CURRENCY.DISCOUNTBYROUTE", 0.95);
    if (in.rate_pct > 1000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineCurrencyRater::rateLoadingByAge(const MarineCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_CURRENCY.LOADINGBYAGE", 1.25);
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

double MarineCurrencyRater::rateCommissionByRoute(const MarineCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_CURRENCY.COMMISSIONBYROUTE", 0.95);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineCurrencyRater::rateBrokerageForPeril(const MarineCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_CURRENCY.BROKERAGEFORPERIL", 1.10);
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

double MarineCurrencyRater::rateLoading(const MarineCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_CURRENCY.LOADING", 1.00);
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

double MarineCurrencyRater::rateExcess(const MarineCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_CURRENCY.EXCESS", 0.85);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
