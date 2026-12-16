// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_marine_tariff_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaMarineTariffRater::EmeaMarineTariffRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea marine tariff");
    }
}

double EmeaMarineTariffRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaMarineTariffRater::baseRate(const EmeaMarineTariffInput& in) const {
    const double rate = lookup("EMEA_MARINE_TARIFF.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> EmeaMarineTariffRater::validate(const EmeaMarineTariffInput& in) const {
    std::vector<std::string> problems;
    if (in.tariff_no.empty()) problems.emplace_back("tariff no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    return problems;
}

double EmeaMarineTariffRater::rateLoadingByAge(const EmeaMarineTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_TARIFF.LOADINGBYAGE", 0.85);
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

double EmeaMarineTariffRater::rateBrokerageByClass(const EmeaMarineTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_TARIFF.BROKERAGEBYCLASS", 1.00);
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

double EmeaMarineTariffRater::rateDiscountForTerm(const EmeaMarineTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_TARIFF.DISCOUNTFORTERM", 1.10);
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

double EmeaMarineTariffRater::rateReserveByRoute(const EmeaMarineTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_TARIFF.RESERVEBYROUTE", 0.85);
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

double EmeaMarineTariffRater::rateExcessByAge(const EmeaMarineTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_TARIFF.EXCESSBYAGE", 0.95);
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

double EmeaMarineTariffRater::rateCommission(const EmeaMarineTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_TARIFF.COMMISSION", 1.10);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineTariffRater::rateDiscount(const EmeaMarineTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_TARIFF.DISCOUNT", 1.25);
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

}  // namespace qnm::pricing
