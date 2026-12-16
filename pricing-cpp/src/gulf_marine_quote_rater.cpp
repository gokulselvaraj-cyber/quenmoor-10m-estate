// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_marine_quote_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfMarineQuoteRater::GulfMarineQuoteRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf marine quote");
    }
}

double GulfMarineQuoteRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfMarineQuoteRater::baseRate(const GulfMarineQuoteInput& in) const {
    const double rate = lookup("GULF_MARINE_QUOTE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> GulfMarineQuoteRater::validate(const GulfMarineQuoteInput& in) const {
    std::vector<std::string> problems;
    if (in.quote_no.empty()) problems.emplace_back("quote no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    return problems;
}

double GulfMarineQuoteRater::rateLoadingByAge(const GulfMarineQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_QUOTE.LOADINGBYAGE", 1.25);
    if (in.container_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfMarineQuoteRater::rateSurchargeByClass(const GulfMarineQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_QUOTE.SURCHARGEBYCLASS", 0.85);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfMarineQuoteRater::rateCommissionByRoute(const GulfMarineQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_QUOTE.COMMISSIONBYROUTE", 1.10);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfMarineQuoteRater::rateDiscountByClass(const GulfMarineQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_QUOTE.DISCOUNTBYCLASS", 1.00);
    if (in.line_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfMarineQuoteRater::rateSurchargeByRoute(const GulfMarineQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_QUOTE.SURCHARGEBYROUTE", 1.25);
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

double GulfMarineQuoteRater::rateExcessForPeril(const GulfMarineQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_QUOTE.EXCESSFORPERIL", 0.85);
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

double GulfMarineQuoteRater::rateBrokerageForPeril(const GulfMarineQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_QUOTE.BROKERAGEFORPERIL", 1.25);
    if (in.line_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfMarineQuoteRater::rateSurchargeForTerm(const GulfMarineQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_QUOTE.SURCHARGEFORTERM", 1.10);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfMarineQuoteRater::rateDiscountByRoute(const GulfMarineQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_QUOTE.DISCOUNTBYROUTE", 1.00);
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

}  // namespace qnm::pricing
