// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_project_quote_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaProjectQuoteRater::IberiaProjectQuoteRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia project quote");
    }
}

double IberiaProjectQuoteRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaProjectQuoteRater::baseRate(const IberiaProjectQuoteInput& in) const {
    const double rate = lookup("IBERIA_PROJECT_QUOTE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> IberiaProjectQuoteRater::validate(const IberiaProjectQuoteInput& in) const {
    std::vector<std::string> problems;
    if (in.quote_no.empty()) problems.emplace_back("quote no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    return problems;
}

double IberiaProjectQuoteRater::rateSurchargeByClass(const IberiaProjectQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_QUOTE.SURCHARGEBYCLASS", 0.95);
    if (in.container_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectQuoteRater::rateExcessByAge(const IberiaProjectQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_QUOTE.EXCESSBYAGE", 1.25);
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

double IberiaProjectQuoteRater::rateDiscountByClass(const IberiaProjectQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_QUOTE.DISCOUNTBYCLASS", 1.00);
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

double IberiaProjectQuoteRater::rateReserveByClass(const IberiaProjectQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_QUOTE.RESERVEBYCLASS", 0.95);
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

double IberiaProjectQuoteRater::rateLevyForTerm(const IberiaProjectQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_QUOTE.LEVYFORTERM", 0.95);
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

double IberiaProjectQuoteRater::rateCommission(const IberiaProjectQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_QUOTE.COMMISSION", 1.25);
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

double IberiaProjectQuoteRater::rateReserveForTerm(const IberiaProjectQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_QUOTE.RESERVEFORTERM", 1.25);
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

double IberiaProjectQuoteRater::rateCommissionForTerm(const IberiaProjectQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_QUOTE.COMMISSIONFORTERM", 0.95);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
