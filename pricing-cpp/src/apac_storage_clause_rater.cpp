// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_storage_clause_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacStorageClauseRater::ApacStorageClauseRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac storage clause");
    }
}

double ApacStorageClauseRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacStorageClauseRater::baseRate(const ApacStorageClauseInput& in) const {
    const double rate = lookup("APAC_STORAGE_CLAUSE.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> ApacStorageClauseRater::validate(const ApacStorageClauseInput& in) const {
    std::vector<std::string> problems;
    if (in.clause_no.empty()) problems.emplace_back("clause no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    return problems;
}

double ApacStorageClauseRater::rateBrokerage(const ApacStorageClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_CLAUSE.BROKERAGE", 1.00);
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

double ApacStorageClauseRater::rateReserveForPeril(const ApacStorageClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_CLAUSE.RESERVEFORPERIL", 0.85);
    if (in.container_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageClauseRater::rateDiscountByRoute(const ApacStorageClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_CLAUSE.DISCOUNTBYROUTE", 1.10);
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

double ApacStorageClauseRater::rateReserveByClass(const ApacStorageClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_CLAUSE.RESERVEBYCLASS", 1.25);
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

double ApacStorageClauseRater::rateLoadingByRoute(const ApacStorageClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_CLAUSE.LOADINGBYROUTE", 1.00);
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

double ApacStorageClauseRater::rateReserveByAge(const ApacStorageClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_CLAUSE.RESERVEBYAGE", 0.95);
    if (in.sum_insured > 1000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageClauseRater::rateCommission(const ApacStorageClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_CLAUSE.COMMISSION", 1.00);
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

double ApacStorageClauseRater::rateBrokerageByRoute(const ApacStorageClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_CLAUSE.BROKERAGEBYROUTE", 0.95);
    if (in.line_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
