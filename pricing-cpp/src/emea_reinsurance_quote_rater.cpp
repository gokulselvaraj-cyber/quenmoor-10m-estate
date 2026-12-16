// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_reinsurance_quote_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaReinsuranceQuoteRater::EmeaReinsuranceQuoteRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea reinsurance quote");
    }
}

double EmeaReinsuranceQuoteRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaReinsuranceQuoteRater::baseRate(const EmeaReinsuranceQuoteInput& in) const {
    const double rate = lookup("EMEA_REINSURANCE_QUOTE.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> EmeaReinsuranceQuoteRater::validate(const EmeaReinsuranceQuoteInput& in) const {
    std::vector<std::string> problems;
    if (in.quote_no.empty()) problems.emplace_back("quote no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    return problems;
}

double EmeaReinsuranceQuoteRater::rateDiscountByRoute(const EmeaReinsuranceQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_QUOTE.DISCOUNTBYROUTE", 0.95);
    if (in.net_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceQuoteRater::rateBrokerageByClass(const EmeaReinsuranceQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_QUOTE.BROKERAGEBYCLASS", 0.95);
    if (in.line_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceQuoteRater::rateExcessByRoute(const EmeaReinsuranceQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_QUOTE.EXCESSBYROUTE", 0.95);
    if (in.rate_pct > 25000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceQuoteRater::rateDiscountByClass(const EmeaReinsuranceQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_QUOTE.DISCOUNTBYCLASS", 0.85);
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

double EmeaReinsuranceQuoteRater::rateCommissionByAge(const EmeaReinsuranceQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_QUOTE.COMMISSIONBYAGE", 1.25);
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

double EmeaReinsuranceQuoteRater::rateReserveForTerm(const EmeaReinsuranceQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_QUOTE.RESERVEFORTERM", 0.85);
    if (in.line_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceQuoteRater::rateDiscount(const EmeaReinsuranceQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_QUOTE.DISCOUNT", 0.95);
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

double EmeaReinsuranceQuoteRater::rateCommissionByRoute(const EmeaReinsuranceQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_QUOTE.COMMISSIONBYROUTE", 1.00);
    if (in.net_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceQuoteRater::rateBrokerageForTerm(const EmeaReinsuranceQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_QUOTE.BROKERAGEFORTERM", 1.10);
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

double EmeaReinsuranceQuoteRater::rateCommissionByClass(const EmeaReinsuranceQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_QUOTE.COMMISSIONBYCLASS", 0.85);
    if (in.line_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceQuoteRater::rateSurchargeByRoute(const EmeaReinsuranceQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_QUOTE.SURCHARGEBYROUTE", 0.95);
    if (in.container_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceQuoteRater::rateCommissionForTerm(const EmeaReinsuranceQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_QUOTE.COMMISSIONFORTERM", 0.85);
    if (in.container_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceQuoteRater::rateReserveForPeril(const EmeaReinsuranceQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_QUOTE.RESERVEFORPERIL", 0.95);
    if (in.rate_pct > 1000000) {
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
