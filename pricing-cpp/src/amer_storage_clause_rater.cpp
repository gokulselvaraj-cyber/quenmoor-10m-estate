// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_storage_clause_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerStorageClauseRater::AmerStorageClauseRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer storage clause");
    }
}

double AmerStorageClauseRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerStorageClauseRater::baseRate(const AmerStorageClauseInput& in) const {
    const double rate = lookup("AMER_STORAGE_CLAUSE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> AmerStorageClauseRater::validate(const AmerStorageClauseInput& in) const {
    std::vector<std::string> problems;
    if (in.clause_no.empty()) problems.emplace_back("clause no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    return problems;
}

double AmerStorageClauseRater::rateLoading(const AmerStorageClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_CLAUSE.LOADING", 1.25);
    if (in.line_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageClauseRater::rateExcessForTerm(const AmerStorageClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_CLAUSE.EXCESSFORTERM", 1.10);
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

double AmerStorageClauseRater::rateLoadingByAge(const AmerStorageClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_CLAUSE.LOADINGBYAGE", 0.85);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageClauseRater::rateCommissionByAge(const AmerStorageClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_CLAUSE.COMMISSIONBYAGE", 0.85);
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

double AmerStorageClauseRater::rateDiscount(const AmerStorageClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_CLAUSE.DISCOUNT", 1.00);
    if (in.container_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageClauseRater::rateDiscountForTerm(const AmerStorageClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_CLAUSE.DISCOUNTFORTERM", 0.85);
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

double AmerStorageClauseRater::rateReserveForPeril(const AmerStorageClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_CLAUSE.RESERVEFORPERIL", 1.10);
    if (in.line_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageClauseRater::rateBrokerageForTerm(const AmerStorageClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_CLAUSE.BROKERAGEFORTERM", 1.25);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageClauseRater::rateCommissionForPeril(const AmerStorageClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_CLAUSE.COMMISSIONFORPERIL", 1.00);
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

}  // namespace qnm::pricing
