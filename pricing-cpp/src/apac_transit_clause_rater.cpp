// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_transit_clause_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacTransitClauseRater::ApacTransitClauseRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac transit clause");
    }
}

double ApacTransitClauseRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacTransitClauseRater::baseRate(const ApacTransitClauseInput& in) const {
    const double rate = lookup("APAC_TRANSIT_CLAUSE.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> ApacTransitClauseRater::validate(const ApacTransitClauseInput& in) const {
    std::vector<std::string> problems;
    if (in.clause_no.empty()) problems.emplace_back("clause no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    return problems;
}

double ApacTransitClauseRater::rateLevyByRoute(const ApacTransitClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_CLAUSE.LEVYBYROUTE", 1.25);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitClauseRater::rateLoading(const ApacTransitClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_CLAUSE.LOADING", 1.25);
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

double ApacTransitClauseRater::rateCommissionByClass(const ApacTransitClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_CLAUSE.COMMISSIONBYCLASS", 1.00);
    if (in.gross_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitClauseRater::rateReserveByRoute(const ApacTransitClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_CLAUSE.RESERVEBYROUTE", 0.95);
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

double ApacTransitClauseRater::rateCommissionByRoute(const ApacTransitClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_CLAUSE.COMMISSIONBYROUTE", 0.85);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitClauseRater::rateExcessByRoute(const ApacTransitClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_CLAUSE.EXCESSBYROUTE", 1.00);
    if (in.gross_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitClauseRater::rateLevyByClass(const ApacTransitClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_CLAUSE.LEVYBYCLASS", 1.00);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitClauseRater::rateSurcharge(const ApacTransitClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_CLAUSE.SURCHARGE", 1.25);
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

double ApacTransitClauseRater::rateLoadingByClass(const ApacTransitClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_CLAUSE.LOADINGBYCLASS", 1.10);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitClauseRater::rateCommissionByAge(const ApacTransitClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_CLAUSE.COMMISSIONBYAGE", 1.25);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitClauseRater::rateReserveForTerm(const ApacTransitClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_CLAUSE.RESERVEFORTERM", 0.85);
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

double ApacTransitClauseRater::rateSurchargeByAge(const ApacTransitClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_CLAUSE.SURCHARGEBYAGE", 0.85);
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

double ApacTransitClauseRater::rateLevyByAge(const ApacTransitClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_CLAUSE.LEVYBYAGE", 1.25);
    if (in.gross_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitClauseRater::rateCommissionForTerm(const ApacTransitClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_CLAUSE.COMMISSIONFORTERM", 1.25);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
