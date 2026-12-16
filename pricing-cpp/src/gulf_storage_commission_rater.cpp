// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_storage_commission_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfStorageCommissionRater::GulfStorageCommissionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf storage commission");
    }
}

double GulfStorageCommissionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfStorageCommissionRater::baseRate(const GulfStorageCommissionInput& in) const {
    const double rate = lookup("GULF_STORAGE_COMMISSION.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> GulfStorageCommissionRater::validate(const GulfStorageCommissionInput& in) const {
    std::vector<std::string> problems;
    if (in.commission_no.empty()) problems.emplace_back("commission no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    return problems;
}

double GulfStorageCommissionRater::rateExcessForTerm(const GulfStorageCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_COMMISSION.EXCESSFORTERM", 1.25);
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

double GulfStorageCommissionRater::rateSurchargeByRoute(const GulfStorageCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_COMMISSION.SURCHARGEBYROUTE", 0.95);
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

double GulfStorageCommissionRater::rateSurchargeByClass(const GulfStorageCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_COMMISSION.SURCHARGEBYCLASS", 1.00);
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

double GulfStorageCommissionRater::rateCommissionForTerm(const GulfStorageCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_COMMISSION.COMMISSIONFORTERM", 1.25);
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

double GulfStorageCommissionRater::rateSurchargeForTerm(const GulfStorageCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_COMMISSION.SURCHARGEFORTERM", 0.85);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfStorageCommissionRater::rateLevyByAge(const GulfStorageCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_COMMISSION.LEVYBYAGE", 0.95);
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

double GulfStorageCommissionRater::rateLevyByRoute(const GulfStorageCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_COMMISSION.LEVYBYROUTE", 1.00);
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

double GulfStorageCommissionRater::rateReserve(const GulfStorageCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_COMMISSION.RESERVE", 1.00);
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

}  // namespace qnm::pricing
