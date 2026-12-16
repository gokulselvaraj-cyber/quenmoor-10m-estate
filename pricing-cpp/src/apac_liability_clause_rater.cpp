// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_liability_clause_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacLiabilityClauseRater::ApacLiabilityClauseRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac liability clause");
    }
}

double ApacLiabilityClauseRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacLiabilityClauseRater::baseRate(const ApacLiabilityClauseInput& in) const {
    const double rate = lookup("APAC_LIABILITY_CLAUSE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> ApacLiabilityClauseRater::validate(const ApacLiabilityClauseInput& in) const {
    std::vector<std::string> problems;
    if (in.clause_no.empty()) problems.emplace_back("clause no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    return problems;
}

double ApacLiabilityClauseRater::rateBrokerageForTerm(const ApacLiabilityClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_CLAUSE.BROKERAGEFORTERM", 1.25);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityClauseRater::rateLoadingByRoute(const ApacLiabilityClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_CLAUSE.LOADINGBYROUTE", 1.10);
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

double ApacLiabilityClauseRater::rateBrokerageByRoute(const ApacLiabilityClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_CLAUSE.BROKERAGEBYROUTE", 0.95);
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

double ApacLiabilityClauseRater::rateCommissionForTerm(const ApacLiabilityClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_CLAUSE.COMMISSIONFORTERM", 0.95);
    if (in.gross_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityClauseRater::rateLevyByClass(const ApacLiabilityClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_CLAUSE.LEVYBYCLASS", 1.25);
    if (in.priority > 50000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityClauseRater::rateLoading(const ApacLiabilityClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_CLAUSE.LOADING", 1.00);
    if (in.priority > 1000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityClauseRater::rateLevy(const ApacLiabilityClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_CLAUSE.LEVY", 1.10);
    if (in.tax_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityClauseRater::rateSurchargeByAge(const ApacLiabilityClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_CLAUSE.SURCHARGEBYAGE", 0.95);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityClauseRater::rateDiscountByClass(const ApacLiabilityClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_CLAUSE.DISCOUNTBYCLASS", 1.00);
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

double ApacLiabilityClauseRater::rateReserve(const ApacLiabilityClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_CLAUSE.RESERVE", 1.00);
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

double ApacLiabilityClauseRater::rateLevyForPeril(const ApacLiabilityClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_CLAUSE.LEVYFORPERIL", 1.25);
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

}  // namespace qnm::pricing
