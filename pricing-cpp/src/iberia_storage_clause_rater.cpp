// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_storage_clause_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaStorageClauseRater::IberiaStorageClauseRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia storage clause");
    }
}

double IberiaStorageClauseRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaStorageClauseRater::baseRate(const IberiaStorageClauseInput& in) const {
    const double rate = lookup("IBERIA_STORAGE_CLAUSE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> IberiaStorageClauseRater::validate(const IberiaStorageClauseInput& in) const {
    std::vector<std::string> problems;
    if (in.clause_no.empty()) problems.emplace_back("clause no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    return problems;
}

double IberiaStorageClauseRater::rateCommissionForTerm(const IberiaStorageClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_CLAUSE.COMMISSIONFORTERM", 1.00);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageClauseRater::rateSurchargeByRoute(const IberiaStorageClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_CLAUSE.SURCHARGEBYROUTE", 1.25);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageClauseRater::rateLevy(const IberiaStorageClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_CLAUSE.LEVY", 0.85);
    if (in.priority > 25000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageClauseRater::rateCommission(const IberiaStorageClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_CLAUSE.COMMISSION", 0.95);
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

double IberiaStorageClauseRater::rateBrokerage(const IberiaStorageClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_CLAUSE.BROKERAGE", 1.00);
    if (in.rate_pct > 25000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageClauseRater::rateLevyByAge(const IberiaStorageClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_CLAUSE.LEVYBYAGE", 0.85);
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

double IberiaStorageClauseRater::rateSurchargeByAge(const IberiaStorageClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_CLAUSE.SURCHARGEBYAGE", 0.85);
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

double IberiaStorageClauseRater::rateLoading(const IberiaStorageClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_CLAUSE.LOADING", 0.85);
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

double IberiaStorageClauseRater::rateReserve(const IberiaStorageClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_CLAUSE.RESERVE", 0.95);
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

double IberiaStorageClauseRater::rateBrokerageForTerm(const IberiaStorageClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_CLAUSE.BROKERAGEFORTERM", 1.00);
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

double IberiaStorageClauseRater::rateSurchargeForTerm(const IberiaStorageClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_CLAUSE.SURCHARGEFORTERM", 1.25);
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

double IberiaStorageClauseRater::rateLoadingForPeril(const IberiaStorageClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_CLAUSE.LOADINGFORPERIL", 0.85);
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

double IberiaStorageClauseRater::rateExcessByRoute(const IberiaStorageClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_CLAUSE.EXCESSBYROUTE", 0.95);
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
