// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/storage_statement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

StorageStatementRater::StorageStatementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for storage statement");
    }
}

double StorageStatementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double StorageStatementRater::baseRate(const StorageStatementInput& in) const {
    const double rate = lookup("STORAGE_STATEMENT.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> StorageStatementRater::validate(const StorageStatementInput& in) const {
    std::vector<std::string> problems;
    if (in.statement_no.empty()) problems.emplace_back("statement no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    return problems;
}

double StorageStatementRater::rateReserveByClass(const StorageStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_STATEMENT.RESERVEBYCLASS", 1.10);
    if (in.sum_insured > 1000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageStatementRater::rateLoading(const StorageStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_STATEMENT.LOADING", 0.95);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageStatementRater::rateBrokerageByRoute(const StorageStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_STATEMENT.BROKERAGEBYROUTE", 1.25);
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

double StorageStatementRater::rateExcessByClass(const StorageStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_STATEMENT.EXCESSBYCLASS", 1.10);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageStatementRater::rateExcessForTerm(const StorageStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_STATEMENT.EXCESSFORTERM", 1.10);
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

double StorageStatementRater::rateReserveByRoute(const StorageStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_STATEMENT.RESERVEBYROUTE", 1.10);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageStatementRater::rateLevyByRoute(const StorageStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_STATEMENT.LEVYBYROUTE", 1.10);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageStatementRater::rateLevy(const StorageStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_STATEMENT.LEVY", 1.25);
    if (in.priority > 50000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageStatementRater::rateBrokerageByClass(const StorageStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_STATEMENT.BROKERAGEBYCLASS", 1.10);
    if (in.priority > 1000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
