// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/project_quote_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ProjectQuoteRater::ProjectQuoteRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for project quote");
    }
}

double ProjectQuoteRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ProjectQuoteRater::baseRate(const ProjectQuoteInput& in) const {
    const double rate = lookup("PROJECT_QUOTE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> ProjectQuoteRater::validate(const ProjectQuoteInput& in) const {
    std::vector<std::string> problems;
    if (in.quote_no.empty()) problems.emplace_back("quote no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    return problems;
}

double ProjectQuoteRater::rateReserveByClass(const ProjectQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_QUOTE.RESERVEBYCLASS", 0.85);
    if (in.tax_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectQuoteRater::rateCommissionForTerm(const ProjectQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_QUOTE.COMMISSIONFORTERM", 1.10);
    if (in.quantity > 1000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectQuoteRater::rateSurchargeByAge(const ProjectQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_QUOTE.SURCHARGEBYAGE", 1.25);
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

double ProjectQuoteRater::rateDiscountForTerm(const ProjectQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_QUOTE.DISCOUNTFORTERM", 0.85);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectQuoteRater::rateCommissionByClass(const ProjectQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_QUOTE.COMMISSIONBYCLASS", 0.95);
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

double ProjectQuoteRater::rateLoadingByRoute(const ProjectQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_QUOTE.LOADINGBYROUTE", 1.00);
    if (in.tax_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
