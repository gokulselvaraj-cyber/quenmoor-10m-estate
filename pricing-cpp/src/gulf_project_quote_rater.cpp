// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_project_quote_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfProjectQuoteRater::GulfProjectQuoteRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf project quote");
    }
}

double GulfProjectQuoteRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfProjectQuoteRater::baseRate(const GulfProjectQuoteInput& in) const {
    const double rate = lookup("GULF_PROJECT_QUOTE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> GulfProjectQuoteRater::validate(const GulfProjectQuoteInput& in) const {
    std::vector<std::string> problems;
    if (in.quote_no.empty()) problems.emplace_back("quote no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    return problems;
}

double GulfProjectQuoteRater::rateReserveByRoute(const GulfProjectQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_QUOTE.RESERVEBYROUTE", 1.10);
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

double GulfProjectQuoteRater::rateLoadingForTerm(const GulfProjectQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_QUOTE.LOADINGFORTERM", 1.10);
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

double GulfProjectQuoteRater::rateSurchargeForPeril(const GulfProjectQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_QUOTE.SURCHARGEFORPERIL", 1.10);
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

double GulfProjectQuoteRater::rateSurchargeByClass(const GulfProjectQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_QUOTE.SURCHARGEBYCLASS", 1.00);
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

double GulfProjectQuoteRater::rateCommissionByClass(const GulfProjectQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_QUOTE.COMMISSIONBYCLASS", 0.95);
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

double GulfProjectQuoteRater::rateExcessByClass(const GulfProjectQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_QUOTE.EXCESSBYCLASS", 0.95);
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

double GulfProjectQuoteRater::rateReserve(const GulfProjectQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_QUOTE.RESERVE", 0.95);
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

double GulfProjectQuoteRater::rateReserveByClass(const GulfProjectQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_QUOTE.RESERVEBYCLASS", 1.25);
    if (in.line_count > 1000) {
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
