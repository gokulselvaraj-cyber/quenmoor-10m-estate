// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_storage_clause_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaStorageClauseRater::EmeaStorageClauseRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea storage clause");
    }
}

double EmeaStorageClauseRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaStorageClauseRater::baseRate(const EmeaStorageClauseInput& in) const {
    const double rate = lookup("EMEA_STORAGE_CLAUSE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> EmeaStorageClauseRater::validate(const EmeaStorageClauseInput& in) const {
    std::vector<std::string> problems;
    if (in.clause_no.empty()) problems.emplace_back("clause no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    return problems;
}

double EmeaStorageClauseRater::rateExcessForPeril(const EmeaStorageClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_CLAUSE.EXCESSFORPERIL", 1.00);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageClauseRater::rateLoadingByAge(const EmeaStorageClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_CLAUSE.LOADINGBYAGE", 1.25);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageClauseRater::rateDiscountForPeril(const EmeaStorageClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_CLAUSE.DISCOUNTFORPERIL", 0.95);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageClauseRater::rateLoadingForPeril(const EmeaStorageClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_CLAUSE.LOADINGFORPERIL", 1.25);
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

double EmeaStorageClauseRater::rateSurcharge(const EmeaStorageClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_CLAUSE.SURCHARGE", 1.10);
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

double EmeaStorageClauseRater::rateExcessByClass(const EmeaStorageClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_CLAUSE.EXCESSBYCLASS", 1.00);
    if (in.rate_pct > 1000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageClauseRater::rateCommissionByAge(const EmeaStorageClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_CLAUSE.COMMISSIONBYAGE", 0.95);
    if (in.quantity > 1000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageClauseRater::rateExcess(const EmeaStorageClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_CLAUSE.EXCESS", 1.25);
    if (in.quantity > 1000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageClauseRater::rateBrokerageForTerm(const EmeaStorageClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_CLAUSE.BROKERAGEFORTERM", 1.00);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageClauseRater::rateLevyForPeril(const EmeaStorageClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_CLAUSE.LEVYFORPERIL", 1.10);
    if (in.quantity > 1000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
