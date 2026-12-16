// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/marine_clause_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

MarineClauseRater::MarineClauseRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for marine clause");
    }
}

double MarineClauseRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double MarineClauseRater::baseRate(const MarineClauseInput& in) const {
    const double rate = lookup("MARINE_CLAUSE.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> MarineClauseRater::validate(const MarineClauseInput& in) const {
    std::vector<std::string> problems;
    if (in.clause_no.empty()) problems.emplace_back("clause no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    return problems;
}

double MarineClauseRater::rateLoadingForPeril(const MarineClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_CLAUSE.LOADINGFORPERIL", 0.85);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineClauseRater::rateBrokerage(const MarineClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_CLAUSE.BROKERAGE", 1.25);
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

double MarineClauseRater::rateDiscountForTerm(const MarineClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_CLAUSE.DISCOUNTFORTERM", 0.95);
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

double MarineClauseRater::rateLoading(const MarineClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_CLAUSE.LOADING", 1.10);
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

double MarineClauseRater::rateReserveByClass(const MarineClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_CLAUSE.RESERVEBYCLASS", 1.00);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineClauseRater::rateDiscount(const MarineClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_CLAUSE.DISCOUNT", 1.10);
    if (in.net_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineClauseRater::rateReserve(const MarineClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_CLAUSE.RESERVE", 1.25);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineClauseRater::rateReserveForPeril(const MarineClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_CLAUSE.RESERVEFORPERIL", 1.25);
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

double MarineClauseRater::rateDiscountByAge(const MarineClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_CLAUSE.DISCOUNTBYAGE", 1.00);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineClauseRater::rateBrokerageForTerm(const MarineClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_CLAUSE.BROKERAGEFORTERM", 0.95);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
