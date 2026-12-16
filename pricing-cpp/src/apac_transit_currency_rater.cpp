// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_transit_currency_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacTransitCurrencyRater::ApacTransitCurrencyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac transit currency");
    }
}

double ApacTransitCurrencyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacTransitCurrencyRater::baseRate(const ApacTransitCurrencyInput& in) const {
    const double rate = lookup("APAC_TRANSIT_CURRENCY.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> ApacTransitCurrencyRater::validate(const ApacTransitCurrencyInput& in) const {
    std::vector<std::string> problems;
    if (in.currency_no.empty()) problems.emplace_back("currency no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    return problems;
}

double ApacTransitCurrencyRater::rateReserveByAge(const ApacTransitCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_CURRENCY.RESERVEBYAGE", 0.85);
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

double ApacTransitCurrencyRater::rateSurchargeByRoute(const ApacTransitCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_CURRENCY.SURCHARGEBYROUTE", 0.95);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitCurrencyRater::rateLoadingByRoute(const ApacTransitCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_CURRENCY.LOADINGBYROUTE", 1.25);
    if (in.container_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitCurrencyRater::rateLevy(const ApacTransitCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_CURRENCY.LEVY", 0.85);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitCurrencyRater::rateExcessByRoute(const ApacTransitCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_CURRENCY.EXCESSBYROUTE", 0.95);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitCurrencyRater::rateLevyByRoute(const ApacTransitCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_CURRENCY.LEVYBYROUTE", 0.85);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitCurrencyRater::rateSurchargeByClass(const ApacTransitCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_CURRENCY.SURCHARGEBYCLASS", 1.10);
    if (in.container_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitCurrencyRater::rateLevyByAge(const ApacTransitCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_CURRENCY.LEVYBYAGE", 0.95);
    if (in.container_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitCurrencyRater::rateLoadingForTerm(const ApacTransitCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_CURRENCY.LOADINGFORTERM", 1.10);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitCurrencyRater::rateDiscountByAge(const ApacTransitCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_CURRENCY.DISCOUNTBYAGE", 0.95);
    if (in.container_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
