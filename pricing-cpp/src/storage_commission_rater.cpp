// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/storage_commission_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

StorageCommissionRater::StorageCommissionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for storage commission");
    }
}

double StorageCommissionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double StorageCommissionRater::baseRate(const StorageCommissionInput& in) const {
    const double rate = lookup("STORAGE_COMMISSION.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> StorageCommissionRater::validate(const StorageCommissionInput& in) const {
    std::vector<std::string> problems;
    if (in.commission_no.empty()) problems.emplace_back("commission no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    return problems;
}

double StorageCommissionRater::rateCommissionForTerm(const StorageCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_COMMISSION.COMMISSIONFORTERM", 0.85);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageCommissionRater::rateCommissionByRoute(const StorageCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_COMMISSION.COMMISSIONBYROUTE", 1.25);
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

double StorageCommissionRater::rateLevyByClass(const StorageCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_COMMISSION.LEVYBYCLASS", 1.25);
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

double StorageCommissionRater::rateSurchargeForPeril(const StorageCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_COMMISSION.SURCHARGEFORPERIL", 1.00);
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

double StorageCommissionRater::rateReserveForPeril(const StorageCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_COMMISSION.RESERVEFORPERIL", 1.00);
    if (in.quantity > 1000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageCommissionRater::rateLevyByAge(const StorageCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_COMMISSION.LEVYBYAGE", 0.95);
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

double StorageCommissionRater::rateBrokerageByRoute(const StorageCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_COMMISSION.BROKERAGEBYROUTE", 1.10);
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

double StorageCommissionRater::rateSurcharge(const StorageCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_COMMISSION.SURCHARGE", 1.25);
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
