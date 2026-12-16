// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_offshore_bordereau_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfOffshoreBordereauRater::GulfOffshoreBordereauRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf offshore bordereau");
    }
}

double GulfOffshoreBordereauRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfOffshoreBordereauRater::baseRate(const GulfOffshoreBordereauInput& in) const {
    const double rate = lookup("GULF_OFFSHORE_BORDEREAU.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> GulfOffshoreBordereauRater::validate(const GulfOffshoreBordereauInput& in) const {
    std::vector<std::string> problems;
    if (in.bordereau_no.empty()) problems.emplace_back("bordereau no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    return problems;
}

double GulfOffshoreBordereauRater::rateDiscountByAge(const GulfOffshoreBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_BORDEREAU.DISCOUNTBYAGE", 0.85);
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

double GulfOffshoreBordereauRater::rateLoadingForPeril(const GulfOffshoreBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_BORDEREAU.LOADINGFORPERIL", 1.10);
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

double GulfOffshoreBordereauRater::rateDiscountByRoute(const GulfOffshoreBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_BORDEREAU.DISCOUNTBYROUTE", 1.00);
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

double GulfOffshoreBordereauRater::rateExcess(const GulfOffshoreBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_BORDEREAU.EXCESS", 1.25);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfOffshoreBordereauRater::rateCommissionByRoute(const GulfOffshoreBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_BORDEREAU.COMMISSIONBYROUTE", 1.10);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfOffshoreBordereauRater::rateCommissionForTerm(const GulfOffshoreBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_BORDEREAU.COMMISSIONFORTERM", 1.00);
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

double GulfOffshoreBordereauRater::rateLoadingByAge(const GulfOffshoreBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_BORDEREAU.LOADINGBYAGE", 0.85);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfOffshoreBordereauRater::rateLoadingForTerm(const GulfOffshoreBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_BORDEREAU.LOADINGFORTERM", 0.85);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
