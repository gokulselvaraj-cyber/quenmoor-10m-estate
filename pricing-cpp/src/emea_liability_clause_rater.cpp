// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_liability_clause_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaLiabilityClauseRater::EmeaLiabilityClauseRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea liability clause");
    }
}

double EmeaLiabilityClauseRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaLiabilityClauseRater::baseRate(const EmeaLiabilityClauseInput& in) const {
    const double rate = lookup("EMEA_LIABILITY_CLAUSE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> EmeaLiabilityClauseRater::validate(const EmeaLiabilityClauseInput& in) const {
    std::vector<std::string> problems;
    if (in.clause_no.empty()) problems.emplace_back("clause no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    return problems;
}

double EmeaLiabilityClauseRater::rateReserveForPeril(const EmeaLiabilityClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_CLAUSE.RESERVEFORPERIL", 0.95);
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

double EmeaLiabilityClauseRater::rateLoadingByAge(const EmeaLiabilityClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_CLAUSE.LOADINGBYAGE", 0.95);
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

double EmeaLiabilityClauseRater::rateExcessByRoute(const EmeaLiabilityClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_CLAUSE.EXCESSBYROUTE", 1.10);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityClauseRater::rateBrokerageForTerm(const EmeaLiabilityClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_CLAUSE.BROKERAGEFORTERM", 1.25);
    if (in.net_amount > 25000000) {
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
