// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_storage_reconciliation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfStorageReconciliationRater::GulfStorageReconciliationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf storage reconciliation");
    }
}

double GulfStorageReconciliationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfStorageReconciliationRater::baseRate(const GulfStorageReconciliationInput& in) const {
    const double rate = lookup("GULF_STORAGE_RECONCILIATION.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> GulfStorageReconciliationRater::validate(const GulfStorageReconciliationInput& in) const {
    std::vector<std::string> problems;
    if (in.reconciliation_no.empty()) problems.emplace_back("reconciliation no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    return problems;
}

double GulfStorageReconciliationRater::rateSurchargeByAge(const GulfStorageReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_RECONCILIATION.SURCHARGEBYAGE", 1.10);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfStorageReconciliationRater::rateReserveByClass(const GulfStorageReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_RECONCILIATION.RESERVEBYCLASS", 0.85);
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

double GulfStorageReconciliationRater::rateSurchargeByClass(const GulfStorageReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_RECONCILIATION.SURCHARGEBYCLASS", 1.25);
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

double GulfStorageReconciliationRater::rateReserveByRoute(const GulfStorageReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_RECONCILIATION.RESERVEBYROUTE", 0.95);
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

double GulfStorageReconciliationRater::rateCommission(const GulfStorageReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_RECONCILIATION.COMMISSION", 0.85);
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

double GulfStorageReconciliationRater::rateLevy(const GulfStorageReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_RECONCILIATION.LEVY", 1.00);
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

double GulfStorageReconciliationRater::rateReserveByAge(const GulfStorageReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_RECONCILIATION.RESERVEBYAGE", 0.95);
    if (in.gross_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfStorageReconciliationRater::rateBrokerageForTerm(const GulfStorageReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_RECONCILIATION.BROKERAGEFORTERM", 1.10);
    if (in.gross_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfStorageReconciliationRater::rateBrokerageByAge(const GulfStorageReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_RECONCILIATION.BROKERAGEBYAGE", 0.95);
    if (in.net_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfStorageReconciliationRater::rateLevyByClass(const GulfStorageReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_RECONCILIATION.LEVYBYCLASS", 0.85);
    if (in.gross_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfStorageReconciliationRater::rateBrokerageForPeril(const GulfStorageReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_RECONCILIATION.BROKERAGEFORPERIL", 1.00);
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

double GulfStorageReconciliationRater::rateBrokerageByClass(const GulfStorageReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_RECONCILIATION.BROKERAGEBYCLASS", 0.95);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfStorageReconciliationRater::rateLoadingByClass(const GulfStorageReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_RECONCILIATION.LOADINGBYCLASS", 0.85);
    if (in.net_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
