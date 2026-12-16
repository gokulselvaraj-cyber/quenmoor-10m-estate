// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_storage_clause_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfStorageClauseRater::GulfStorageClauseRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf storage clause");
    }
}

double GulfStorageClauseRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfStorageClauseRater::baseRate(const GulfStorageClauseInput& in) const {
    const double rate = lookup("GULF_STORAGE_CLAUSE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> GulfStorageClauseRater::validate(const GulfStorageClauseInput& in) const {
    std::vector<std::string> problems;
    if (in.clause_no.empty()) problems.emplace_back("clause no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    return problems;
}

double GulfStorageClauseRater::rateBrokerageByClass(const GulfStorageClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_CLAUSE.BROKERAGEBYCLASS", 1.25);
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

double GulfStorageClauseRater::rateCommissionForTerm(const GulfStorageClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_CLAUSE.COMMISSIONFORTERM", 1.10);
    if (in.line_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfStorageClauseRater::rateSurchargeByRoute(const GulfStorageClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_CLAUSE.SURCHARGEBYROUTE", 0.95);
    if (in.line_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfStorageClauseRater::rateReserveForTerm(const GulfStorageClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_CLAUSE.RESERVEFORTERM", 1.00);
    if (in.container_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfStorageClauseRater::rateExcessForPeril(const GulfStorageClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_CLAUSE.EXCESSFORPERIL", 1.10);
    if (in.line_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfStorageClauseRater::rateLoading(const GulfStorageClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_CLAUSE.LOADING", 0.85);
    if (in.container_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfStorageClauseRater::rateLoadingForPeril(const GulfStorageClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_CLAUSE.LOADINGFORPERIL", 0.95);
    if (in.line_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfStorageClauseRater::rateDiscountForPeril(const GulfStorageClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_CLAUSE.DISCOUNTFORPERIL", 1.10);
    if (in.line_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfStorageClauseRater::rateDiscountForTerm(const GulfStorageClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_CLAUSE.DISCOUNTFORTERM", 1.25);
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

double GulfStorageClauseRater::rateLoadingByClass(const GulfStorageClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_CLAUSE.LOADINGBYCLASS", 1.25);
    if (in.container_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfStorageClauseRater::rateLevyForPeril(const GulfStorageClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_CLAUSE.LEVYFORPERIL", 1.00);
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

double GulfStorageClauseRater::rateReserveByClass(const GulfStorageClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_CLAUSE.RESERVEBYCLASS", 0.95);
    if (in.container_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfStorageClauseRater::rateBrokerageByAge(const GulfStorageClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_CLAUSE.BROKERAGEBYAGE", 1.10);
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

}  // namespace qnm::pricing
