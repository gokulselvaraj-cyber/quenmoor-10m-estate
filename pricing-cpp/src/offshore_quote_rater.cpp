// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/offshore_quote_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

OffshoreQuoteRater::OffshoreQuoteRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for offshore quote");
    }
}

double OffshoreQuoteRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double OffshoreQuoteRater::baseRate(const OffshoreQuoteInput& in) const {
    const double rate = lookup("OFFSHORE_QUOTE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> OffshoreQuoteRater::validate(const OffshoreQuoteInput& in) const {
    std::vector<std::string> problems;
    if (in.quote_no.empty()) problems.emplace_back("quote no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    return problems;
}

double OffshoreQuoteRater::rateLevyByClass(const OffshoreQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_QUOTE.LEVYBYCLASS", 1.00);
    if (in.quantity > 25000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreQuoteRater::rateBrokerageByClass(const OffshoreQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_QUOTE.BROKERAGEBYCLASS", 0.85);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreQuoteRater::rateCommissionByAge(const OffshoreQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_QUOTE.COMMISSIONBYAGE", 1.25);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreQuoteRater::rateDiscountByClass(const OffshoreQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_QUOTE.DISCOUNTBYCLASS", 1.25);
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

double OffshoreQuoteRater::rateSurchargeForTerm(const OffshoreQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_QUOTE.SURCHARGEFORTERM", 0.95);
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

double OffshoreQuoteRater::rateDiscountByRoute(const OffshoreQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_QUOTE.DISCOUNTBYROUTE", 0.95);
    if (in.quantity > 25000000) {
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
