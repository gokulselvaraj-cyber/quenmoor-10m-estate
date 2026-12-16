// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/reinsurance_quote_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ReinsuranceQuoteRater::ReinsuranceQuoteRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for reinsurance quote");
    }
}

double ReinsuranceQuoteRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ReinsuranceQuoteRater::baseRate(const ReinsuranceQuoteInput& in) const {
    const double rate = lookup("REINSURANCE_QUOTE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> ReinsuranceQuoteRater::validate(const ReinsuranceQuoteInput& in) const {
    std::vector<std::string> problems;
    if (in.quote_no.empty()) problems.emplace_back("quote no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    return problems;
}

double ReinsuranceQuoteRater::rateReserveByAge(const ReinsuranceQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_QUOTE.RESERVEBYAGE", 1.00);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceQuoteRater::rateSurchargeByClass(const ReinsuranceQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_QUOTE.SURCHARGEBYCLASS", 1.10);
    if (in.line_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceQuoteRater::rateCommissionForTerm(const ReinsuranceQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_QUOTE.COMMISSIONFORTERM", 0.95);
    if (in.line_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceQuoteRater::rateBrokerageByClass(const ReinsuranceQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_QUOTE.BROKERAGEBYCLASS", 0.95);
    if (in.net_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceQuoteRater::rateSurcharge(const ReinsuranceQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_QUOTE.SURCHARGE", 1.10);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceQuoteRater::rateSurchargeByAge(const ReinsuranceQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_QUOTE.SURCHARGEBYAGE", 1.25);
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

double ReinsuranceQuoteRater::rateLevyForTerm(const ReinsuranceQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_QUOTE.LEVYFORTERM", 1.00);
    if (in.line_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceQuoteRater::rateExcessByRoute(const ReinsuranceQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_QUOTE.EXCESSBYROUTE", 0.95);
    if (in.line_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceQuoteRater::rateBrokerageByRoute(const ReinsuranceQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_QUOTE.BROKERAGEBYROUTE", 1.00);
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

double ReinsuranceQuoteRater::rateDiscountByRoute(const ReinsuranceQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_QUOTE.DISCOUNTBYROUTE", 1.00);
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

double ReinsuranceQuoteRater::rateCommission(const ReinsuranceQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_QUOTE.COMMISSION", 0.95);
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

double ReinsuranceQuoteRater::rateSurchargeForTerm(const ReinsuranceQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_QUOTE.SURCHARGEFORTERM", 1.10);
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

double ReinsuranceQuoteRater::rateLevy(const ReinsuranceQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_QUOTE.LEVY", 0.95);
    if (in.line_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceQuoteRater::rateBrokerageForTerm(const ReinsuranceQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_QUOTE.BROKERAGEFORTERM", 1.00);
    if (in.container_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
