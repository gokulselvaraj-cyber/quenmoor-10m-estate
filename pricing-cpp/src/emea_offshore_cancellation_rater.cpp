// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_offshore_cancellation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaOffshoreCancellationRater::EmeaOffshoreCancellationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea offshore cancellation");
    }
}

double EmeaOffshoreCancellationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaOffshoreCancellationRater::baseRate(const EmeaOffshoreCancellationInput& in) const {
    const double rate = lookup("EMEA_OFFSHORE_CANCELLATION.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> EmeaOffshoreCancellationRater::validate(const EmeaOffshoreCancellationInput& in) const {
    std::vector<std::string> problems;
    if (in.cancellation_no.empty()) problems.emplace_back("cancellation no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    return problems;
}

double EmeaOffshoreCancellationRater::rateBrokerageByAge(const EmeaOffshoreCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_CANCELLATION.BROKERAGEBYAGE", 1.10);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreCancellationRater::rateLevyByRoute(const EmeaOffshoreCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_CANCELLATION.LEVYBYROUTE", 0.95);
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

double EmeaOffshoreCancellationRater::rateLevy(const EmeaOffshoreCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_CANCELLATION.LEVY", 1.00);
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

double EmeaOffshoreCancellationRater::rateBrokerageForPeril(const EmeaOffshoreCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_CANCELLATION.BROKERAGEFORPERIL", 0.95);
    if (in.priority > 25000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreCancellationRater::rateDiscountByAge(const EmeaOffshoreCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_CANCELLATION.DISCOUNTBYAGE", 1.00);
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

double EmeaOffshoreCancellationRater::rateExcessForTerm(const EmeaOffshoreCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_CANCELLATION.EXCESSFORTERM", 0.85);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreCancellationRater::rateCommissionForTerm(const EmeaOffshoreCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_CANCELLATION.COMMISSIONFORTERM", 1.10);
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

}  // namespace qnm::pricing
