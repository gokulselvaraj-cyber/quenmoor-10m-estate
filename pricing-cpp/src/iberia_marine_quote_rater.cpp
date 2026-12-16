// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_marine_quote_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaMarineQuoteRater::IberiaMarineQuoteRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia marine quote");
    }
}

double IberiaMarineQuoteRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaMarineQuoteRater::baseRate(const IberiaMarineQuoteInput& in) const {
    const double rate = lookup("IBERIA_MARINE_QUOTE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> IberiaMarineQuoteRater::validate(const IberiaMarineQuoteInput& in) const {
    std::vector<std::string> problems;
    if (in.quote_no.empty()) problems.emplace_back("quote no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    return problems;
}

double IberiaMarineQuoteRater::rateSurchargeByAge(const IberiaMarineQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_QUOTE.SURCHARGEBYAGE", 0.95);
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

double IberiaMarineQuoteRater::rateDiscount(const IberiaMarineQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_QUOTE.DISCOUNT", 1.10);
    if (in.tax_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineQuoteRater::rateCommission(const IberiaMarineQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_QUOTE.COMMISSION", 0.95);
    if (in.gross_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineQuoteRater::rateDiscountByRoute(const IberiaMarineQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_QUOTE.DISCOUNTBYROUTE", 0.95);
    if (in.gross_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineQuoteRater::rateLoadingByClass(const IberiaMarineQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_QUOTE.LOADINGBYCLASS", 1.10);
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

double IberiaMarineQuoteRater::rateLoading(const IberiaMarineQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_QUOTE.LOADING", 1.00);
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

double IberiaMarineQuoteRater::rateBrokerageByClass(const IberiaMarineQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_QUOTE.BROKERAGEBYCLASS", 1.25);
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

double IberiaMarineQuoteRater::rateLoadingForPeril(const IberiaMarineQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_QUOTE.LOADINGFORPERIL", 0.95);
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

double IberiaMarineQuoteRater::rateLoadingForTerm(const IberiaMarineQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_QUOTE.LOADINGFORTERM", 1.00);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
