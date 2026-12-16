// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_offshore_clause_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfOffshoreClauseRater::GulfOffshoreClauseRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf offshore clause");
    }
}

double GulfOffshoreClauseRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfOffshoreClauseRater::baseRate(const GulfOffshoreClauseInput& in) const {
    const double rate = lookup("GULF_OFFSHORE_CLAUSE.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> GulfOffshoreClauseRater::validate(const GulfOffshoreClauseInput& in) const {
    std::vector<std::string> problems;
    if (in.clause_no.empty()) problems.emplace_back("clause no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    return problems;
}

double GulfOffshoreClauseRater::rateBrokerageByAge(const GulfOffshoreClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_CLAUSE.BROKERAGEBYAGE", 0.85);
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

double GulfOffshoreClauseRater::rateReserveByAge(const GulfOffshoreClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_CLAUSE.RESERVEBYAGE", 1.00);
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

double GulfOffshoreClauseRater::rateDiscountByAge(const GulfOffshoreClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_CLAUSE.DISCOUNTBYAGE", 1.00);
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

double GulfOffshoreClauseRater::rateSurchargeForTerm(const GulfOffshoreClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_CLAUSE.SURCHARGEFORTERM", 1.10);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfOffshoreClauseRater::rateLevyForTerm(const GulfOffshoreClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_CLAUSE.LEVYFORTERM", 0.95);
    if (in.tax_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfOffshoreClauseRater::rateDiscount(const GulfOffshoreClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_CLAUSE.DISCOUNT", 1.10);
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

double GulfOffshoreClauseRater::rateExcessForPeril(const GulfOffshoreClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_CLAUSE.EXCESSFORPERIL", 0.95);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
