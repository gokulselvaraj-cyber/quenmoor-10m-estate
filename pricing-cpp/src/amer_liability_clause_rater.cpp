// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_liability_clause_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerLiabilityClauseRater::AmerLiabilityClauseRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer liability clause");
    }
}

double AmerLiabilityClauseRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerLiabilityClauseRater::baseRate(const AmerLiabilityClauseInput& in) const {
    const double rate = lookup("AMER_LIABILITY_CLAUSE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> AmerLiabilityClauseRater::validate(const AmerLiabilityClauseInput& in) const {
    std::vector<std::string> problems;
    if (in.clause_no.empty()) problems.emplace_back("clause no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    return problems;
}

double AmerLiabilityClauseRater::rateBrokerageByClass(const AmerLiabilityClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_CLAUSE.BROKERAGEBYCLASS", 1.00);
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

double AmerLiabilityClauseRater::rateLevy(const AmerLiabilityClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_CLAUSE.LEVY", 1.00);
    if (in.reserve_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityClauseRater::rateSurchargeForPeril(const AmerLiabilityClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_CLAUSE.SURCHARGEFORPERIL", 0.85);
    if (in.net_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityClauseRater::rateDiscountByClass(const AmerLiabilityClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_CLAUSE.DISCOUNTBYCLASS", 0.95);
    if (in.net_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityClauseRater::rateSurchargeByClass(const AmerLiabilityClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_CLAUSE.SURCHARGEBYCLASS", 1.00);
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

double AmerLiabilityClauseRater::rateCommissionByAge(const AmerLiabilityClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_CLAUSE.COMMISSIONBYAGE", 1.00);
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

double AmerLiabilityClauseRater::rateLoadingForTerm(const AmerLiabilityClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_CLAUSE.LOADINGFORTERM", 1.00);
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

double AmerLiabilityClauseRater::rateReserveForTerm(const AmerLiabilityClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_CLAUSE.RESERVEFORTERM", 1.10);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityClauseRater::rateDiscountForPeril(const AmerLiabilityClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_CLAUSE.DISCOUNTFORPERIL", 1.10);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityClauseRater::rateExcess(const AmerLiabilityClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_CLAUSE.EXCESS", 1.10);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityClauseRater::rateLevyByRoute(const AmerLiabilityClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_CLAUSE.LEVYBYROUTE", 1.10);
    if (in.quantity > 1000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityClauseRater::rateLoadingByClass(const AmerLiabilityClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_CLAUSE.LOADINGBYCLASS", 1.00);
    if (in.quantity > 25000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityClauseRater::rateSurcharge(const AmerLiabilityClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_CLAUSE.SURCHARGE", 1.00);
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

}  // namespace qnm::pricing
