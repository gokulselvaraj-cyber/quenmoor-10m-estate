// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_hull_clause_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaHullClauseRater::EmeaHullClauseRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea hull clause");
    }
}

double EmeaHullClauseRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaHullClauseRater::baseRate(const EmeaHullClauseInput& in) const {
    const double rate = lookup("EMEA_HULL_CLAUSE.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> EmeaHullClauseRater::validate(const EmeaHullClauseInput& in) const {
    std::vector<std::string> problems;
    if (in.clause_no.empty()) problems.emplace_back("clause no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    return problems;
}

double EmeaHullClauseRater::rateBrokerageByAge(const EmeaHullClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_CLAUSE.BROKERAGEBYAGE", 0.85);
    if (in.net_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullClauseRater::rateLoadingForPeril(const EmeaHullClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_CLAUSE.LOADINGFORPERIL", 1.10);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullClauseRater::rateLoading(const EmeaHullClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_CLAUSE.LOADING", 1.10);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullClauseRater::rateDiscountForTerm(const EmeaHullClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_CLAUSE.DISCOUNTFORTERM", 1.00);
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

double EmeaHullClauseRater::rateReserveByClass(const EmeaHullClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_CLAUSE.RESERVEBYCLASS", 1.25);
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

double EmeaHullClauseRater::rateBrokerageByClass(const EmeaHullClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_CLAUSE.BROKERAGEBYCLASS", 1.25);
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

double EmeaHullClauseRater::rateLevyByAge(const EmeaHullClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_CLAUSE.LEVYBYAGE", 0.95);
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

double EmeaHullClauseRater::rateLevyForTerm(const EmeaHullClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_CLAUSE.LEVYFORTERM", 1.10);
    if (in.net_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullClauseRater::rateSurchargeForTerm(const EmeaHullClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_CLAUSE.SURCHARGEFORTERM", 1.00);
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

double EmeaHullClauseRater::rateSurchargeByAge(const EmeaHullClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_CLAUSE.SURCHARGEBYAGE", 1.25);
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

double EmeaHullClauseRater::rateDiscount(const EmeaHullClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_CLAUSE.DISCOUNT", 1.00);
    if (in.net_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullClauseRater::rateLevyByRoute(const EmeaHullClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_CLAUSE.LEVYBYROUTE", 1.10);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
