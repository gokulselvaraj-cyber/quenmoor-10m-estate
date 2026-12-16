// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/storage_clause_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

StorageClauseRater::StorageClauseRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for storage clause");
    }
}

double StorageClauseRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double StorageClauseRater::baseRate(const StorageClauseInput& in) const {
    const double rate = lookup("STORAGE_CLAUSE.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> StorageClauseRater::validate(const StorageClauseInput& in) const {
    std::vector<std::string> problems;
    if (in.clause_no.empty()) problems.emplace_back("clause no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    return problems;
}

double StorageClauseRater::rateBrokerageForTerm(const StorageClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_CLAUSE.BROKERAGEFORTERM", 1.25);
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

double StorageClauseRater::rateReserveForPeril(const StorageClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_CLAUSE.RESERVEFORPERIL", 1.10);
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

double StorageClauseRater::rateSurchargeByClass(const StorageClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_CLAUSE.SURCHARGEBYCLASS", 0.85);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageClauseRater::rateLoadingByAge(const StorageClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_CLAUSE.LOADINGBYAGE", 1.00);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageClauseRater::rateExcessByClass(const StorageClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_CLAUSE.EXCESSBYCLASS", 1.10);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageClauseRater::rateExcessByRoute(const StorageClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_CLAUSE.EXCESSBYROUTE", 1.10);
    if (in.priority > 1000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageClauseRater::rateBrokerageByRoute(const StorageClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_CLAUSE.BROKERAGEBYROUTE", 1.25);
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
