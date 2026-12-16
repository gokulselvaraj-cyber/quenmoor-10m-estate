// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_offshore_quote_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaOffshoreQuoteRater::EmeaOffshoreQuoteRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea offshore quote");
    }
}

double EmeaOffshoreQuoteRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaOffshoreQuoteRater::baseRate(const EmeaOffshoreQuoteInput& in) const {
    const double rate = lookup("EMEA_OFFSHORE_QUOTE.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> EmeaOffshoreQuoteRater::validate(const EmeaOffshoreQuoteInput& in) const {
    std::vector<std::string> problems;
    if (in.quote_no.empty()) problems.emplace_back("quote no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    return problems;
}

double EmeaOffshoreQuoteRater::rateBrokerageByClass(const EmeaOffshoreQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_QUOTE.BROKERAGEBYCLASS", 0.85);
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

double EmeaOffshoreQuoteRater::rateLevyForPeril(const EmeaOffshoreQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_QUOTE.LEVYFORPERIL", 0.95);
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

double EmeaOffshoreQuoteRater::rateCommissionByClass(const EmeaOffshoreQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_QUOTE.COMMISSIONBYCLASS", 1.10);
    if (in.quantity > 1000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreQuoteRater::rateLoadingByClass(const EmeaOffshoreQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_QUOTE.LOADINGBYCLASS", 0.95);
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

double EmeaOffshoreQuoteRater::rateBrokerageByRoute(const EmeaOffshoreQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_QUOTE.BROKERAGEBYROUTE", 1.10);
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

double EmeaOffshoreQuoteRater::rateSurchargeForPeril(const EmeaOffshoreQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_QUOTE.SURCHARGEFORPERIL", 1.10);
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

double EmeaOffshoreQuoteRater::rateCommission(const EmeaOffshoreQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_QUOTE.COMMISSION", 0.85);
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

}  // namespace qnm::pricing
