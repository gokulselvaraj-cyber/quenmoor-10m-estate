// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_storage_statement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacStorageStatementRater::ApacStorageStatementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac storage statement");
    }
}

double ApacStorageStatementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacStorageStatementRater::baseRate(const ApacStorageStatementInput& in) const {
    const double rate = lookup("APAC_STORAGE_STATEMENT.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> ApacStorageStatementRater::validate(const ApacStorageStatementInput& in) const {
    std::vector<std::string> problems;
    if (in.statement_no.empty()) problems.emplace_back("statement no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    return problems;
}

double ApacStorageStatementRater::rateLoading(const ApacStorageStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_STATEMENT.LOADING", 1.10);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageStatementRater::rateBrokerageByClass(const ApacStorageStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_STATEMENT.BROKERAGEBYCLASS", 1.00);
    if (in.container_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageStatementRater::rateLevy(const ApacStorageStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_STATEMENT.LEVY", 1.10);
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

double ApacStorageStatementRater::rateDiscountByRoute(const ApacStorageStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_STATEMENT.DISCOUNTBYROUTE", 1.25);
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

double ApacStorageStatementRater::rateExcessForPeril(const ApacStorageStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_STATEMENT.EXCESSFORPERIL", 0.85);
    if (in.container_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageStatementRater::rateLevyForPeril(const ApacStorageStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_STATEMENT.LEVYFORPERIL", 0.95);
    if (in.container_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageStatementRater::rateCommissionByRoute(const ApacStorageStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_STATEMENT.COMMISSIONBYROUTE", 1.25);
    if (in.net_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageStatementRater::rateCommissionByAge(const ApacStorageStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_STATEMENT.COMMISSIONBYAGE", 1.10);
    if (in.reserve_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageStatementRater::rateLoadingByRoute(const ApacStorageStatementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_STATEMENT.LOADINGBYROUTE", 1.00);
    if (in.net_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
