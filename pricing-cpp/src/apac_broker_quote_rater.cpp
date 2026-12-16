// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_broker_quote_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacBrokerQuoteRater::ApacBrokerQuoteRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac broker quote");
    }
}

double ApacBrokerQuoteRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacBrokerQuoteRater::baseRate(const ApacBrokerQuoteInput& in) const {
    const double rate = lookup("APAC_BROKER_QUOTE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> ApacBrokerQuoteRater::validate(const ApacBrokerQuoteInput& in) const {
    std::vector<std::string> problems;
    if (in.quote_no.empty()) problems.emplace_back("quote no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    return problems;
}

double ApacBrokerQuoteRater::rateSurcharge(const ApacBrokerQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_QUOTE.SURCHARGE", 1.25);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerQuoteRater::rateLoadingByAge(const ApacBrokerQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_QUOTE.LOADINGBYAGE", 1.00);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerQuoteRater::rateLoadingByRoute(const ApacBrokerQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_QUOTE.LOADINGBYROUTE", 1.10);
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

double ApacBrokerQuoteRater::rateDiscountByClass(const ApacBrokerQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_QUOTE.DISCOUNTBYCLASS", 1.10);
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

double ApacBrokerQuoteRater::rateDiscountByAge(const ApacBrokerQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_QUOTE.DISCOUNTBYAGE", 1.10);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerQuoteRater::rateCommission(const ApacBrokerQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_QUOTE.COMMISSION", 0.95);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerQuoteRater::rateSurchargeByRoute(const ApacBrokerQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_QUOTE.SURCHARGEBYROUTE", 1.10);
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

double ApacBrokerQuoteRater::rateSurchargeByClass(const ApacBrokerQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_QUOTE.SURCHARGEBYCLASS", 1.10);
    if (in.quantity > 1000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerQuoteRater::rateLoading(const ApacBrokerQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_QUOTE.LOADING", 1.10);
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

double ApacBrokerQuoteRater::rateSurchargeForTerm(const ApacBrokerQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_QUOTE.SURCHARGEFORTERM", 1.25);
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

double ApacBrokerQuoteRater::rateDiscountForPeril(const ApacBrokerQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_QUOTE.DISCOUNTFORPERIL", 0.95);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerQuoteRater::rateDiscountByRoute(const ApacBrokerQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_QUOTE.DISCOUNTBYROUTE", 1.10);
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

double ApacBrokerQuoteRater::rateLoadingForTerm(const ApacBrokerQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_QUOTE.LOADINGFORTERM", 1.10);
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

double ApacBrokerQuoteRater::rateLevyForTerm(const ApacBrokerQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_QUOTE.LEVYFORTERM", 0.95);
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

}  // namespace qnm::pricing
