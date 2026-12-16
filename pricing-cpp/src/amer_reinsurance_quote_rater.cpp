// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_reinsurance_quote_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerReinsuranceQuoteRater::AmerReinsuranceQuoteRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer reinsurance quote");
    }
}

double AmerReinsuranceQuoteRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerReinsuranceQuoteRater::baseRate(const AmerReinsuranceQuoteInput& in) const {
    const double rate = lookup("AMER_REINSURANCE_QUOTE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> AmerReinsuranceQuoteRater::validate(const AmerReinsuranceQuoteInput& in) const {
    std::vector<std::string> problems;
    if (in.quote_no.empty()) problems.emplace_back("quote no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    return problems;
}

double AmerReinsuranceQuoteRater::rateReserveForTerm(const AmerReinsuranceQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_QUOTE.RESERVEFORTERM", 0.95);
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

double AmerReinsuranceQuoteRater::rateExcessByAge(const AmerReinsuranceQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_QUOTE.EXCESSBYAGE", 1.25);
    if (in.rate_pct > 1000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceQuoteRater::rateLoading(const AmerReinsuranceQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_QUOTE.LOADING", 0.85);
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

double AmerReinsuranceQuoteRater::rateBrokerageByRoute(const AmerReinsuranceQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_QUOTE.BROKERAGEBYROUTE", 1.25);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceQuoteRater::rateExcessForPeril(const AmerReinsuranceQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_QUOTE.EXCESSFORPERIL", 0.85);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceQuoteRater::rateExcessByRoute(const AmerReinsuranceQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_QUOTE.EXCESSBYROUTE", 0.95);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceQuoteRater::rateExcessByClass(const AmerReinsuranceQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_QUOTE.EXCESSBYCLASS", 0.95);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceQuoteRater::rateExcessForTerm(const AmerReinsuranceQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_QUOTE.EXCESSFORTERM", 0.95);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceQuoteRater::rateLoadingByAge(const AmerReinsuranceQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_QUOTE.LOADINGBYAGE", 1.25);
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

double AmerReinsuranceQuoteRater::rateSurchargeByRoute(const AmerReinsuranceQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_QUOTE.SURCHARGEBYROUTE", 1.10);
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

double AmerReinsuranceQuoteRater::rateSurchargeForTerm(const AmerReinsuranceQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_QUOTE.SURCHARGEFORTERM", 1.10);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceQuoteRater::rateLevy(const AmerReinsuranceQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_QUOTE.LEVY", 1.00);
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

double AmerReinsuranceQuoteRater::rateDiscountByRoute(const AmerReinsuranceQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_QUOTE.DISCOUNTBYROUTE", 0.95);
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

}  // namespace qnm::pricing
