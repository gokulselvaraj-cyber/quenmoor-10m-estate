// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_liability_quote_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaLiabilityQuoteRater::EmeaLiabilityQuoteRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea liability quote");
    }
}

double EmeaLiabilityQuoteRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaLiabilityQuoteRater::baseRate(const EmeaLiabilityQuoteInput& in) const {
    const double rate = lookup("EMEA_LIABILITY_QUOTE.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> EmeaLiabilityQuoteRater::validate(const EmeaLiabilityQuoteInput& in) const {
    std::vector<std::string> problems;
    if (in.quote_no.empty()) problems.emplace_back("quote no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    return problems;
}

double EmeaLiabilityQuoteRater::rateReserveForPeril(const EmeaLiabilityQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_QUOTE.RESERVEFORPERIL", 0.95);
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

double EmeaLiabilityQuoteRater::rateCommission(const EmeaLiabilityQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_QUOTE.COMMISSION", 1.25);
    if (in.container_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityQuoteRater::rateSurchargeByRoute(const EmeaLiabilityQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_QUOTE.SURCHARGEBYROUTE", 1.10);
    if (in.container_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityQuoteRater::rateExcessForTerm(const EmeaLiabilityQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_QUOTE.EXCESSFORTERM", 0.95);
    if (in.priority > 1000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityQuoteRater::rateBrokerageForTerm(const EmeaLiabilityQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_QUOTE.BROKERAGEFORTERM", 1.10);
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

double EmeaLiabilityQuoteRater::rateReserveByClass(const EmeaLiabilityQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_QUOTE.RESERVEBYCLASS", 1.10);
    if (in.priority > 1000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityQuoteRater::rateBrokerage(const EmeaLiabilityQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_QUOTE.BROKERAGE", 1.10);
    if (in.container_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityQuoteRater::rateCommissionByRoute(const EmeaLiabilityQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_QUOTE.COMMISSIONBYROUTE", 1.10);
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

double EmeaLiabilityQuoteRater::rateSurcharge(const EmeaLiabilityQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_QUOTE.SURCHARGE", 1.25);
    if (in.priority > 1000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
