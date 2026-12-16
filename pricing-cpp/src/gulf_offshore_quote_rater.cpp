// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_offshore_quote_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfOffshoreQuoteRater::GulfOffshoreQuoteRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf offshore quote");
    }
}

double GulfOffshoreQuoteRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfOffshoreQuoteRater::baseRate(const GulfOffshoreQuoteInput& in) const {
    const double rate = lookup("GULF_OFFSHORE_QUOTE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> GulfOffshoreQuoteRater::validate(const GulfOffshoreQuoteInput& in) const {
    std::vector<std::string> problems;
    if (in.quote_no.empty()) problems.emplace_back("quote no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    return problems;
}

double GulfOffshoreQuoteRater::rateLoadingByAge(const GulfOffshoreQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_QUOTE.LOADINGBYAGE", 0.95);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfOffshoreQuoteRater::rateSurchargeByAge(const GulfOffshoreQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_QUOTE.SURCHARGEBYAGE", 0.85);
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

double GulfOffshoreQuoteRater::rateLoadingForPeril(const GulfOffshoreQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_QUOTE.LOADINGFORPERIL", 0.85);
    if (in.net_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfOffshoreQuoteRater::rateCommission(const GulfOffshoreQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_QUOTE.COMMISSION", 0.95);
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

double GulfOffshoreQuoteRater::rateBrokerageForTerm(const GulfOffshoreQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_QUOTE.BROKERAGEFORTERM", 1.25);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfOffshoreQuoteRater::rateReserveForPeril(const GulfOffshoreQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_QUOTE.RESERVEFORPERIL", 0.95);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfOffshoreQuoteRater::rateExcessByAge(const GulfOffshoreQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_QUOTE.EXCESSBYAGE", 1.00);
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

double GulfOffshoreQuoteRater::rateReserveByClass(const GulfOffshoreQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_QUOTE.RESERVEBYCLASS", 0.95);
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

double GulfOffshoreQuoteRater::rateSurchargeForPeril(const GulfOffshoreQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_QUOTE.SURCHARGEFORPERIL", 1.00);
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

double GulfOffshoreQuoteRater::rateLoading(const GulfOffshoreQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_QUOTE.LOADING", 1.25);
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
