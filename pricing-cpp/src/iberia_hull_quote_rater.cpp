// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_hull_quote_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaHullQuoteRater::IberiaHullQuoteRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia hull quote");
    }
}

double IberiaHullQuoteRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaHullQuoteRater::baseRate(const IberiaHullQuoteInput& in) const {
    const double rate = lookup("IBERIA_HULL_QUOTE.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> IberiaHullQuoteRater::validate(const IberiaHullQuoteInput& in) const {
    std::vector<std::string> problems;
    if (in.quote_no.empty()) problems.emplace_back("quote no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    return problems;
}

double IberiaHullQuoteRater::rateDiscountForPeril(const IberiaHullQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_QUOTE.DISCOUNTFORPERIL", 1.25);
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

double IberiaHullQuoteRater::rateLoadingByClass(const IberiaHullQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_QUOTE.LOADINGBYCLASS", 1.10);
    if (in.net_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullQuoteRater::rateCommissionByAge(const IberiaHullQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_QUOTE.COMMISSIONBYAGE", 1.10);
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

double IberiaHullQuoteRater::rateCommission(const IberiaHullQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_QUOTE.COMMISSION", 0.95);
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

double IberiaHullQuoteRater::rateDiscountByRoute(const IberiaHullQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_QUOTE.DISCOUNTBYROUTE", 0.85);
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

double IberiaHullQuoteRater::rateSurchargeByRoute(const IberiaHullQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_QUOTE.SURCHARGEBYROUTE", 1.00);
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

}  // namespace qnm::pricing
