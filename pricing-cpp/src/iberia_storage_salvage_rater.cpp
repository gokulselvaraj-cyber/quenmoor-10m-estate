// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_storage_salvage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaStorageSalvageRater::IberiaStorageSalvageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia storage salvage");
    }
}

double IberiaStorageSalvageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaStorageSalvageRater::baseRate(const IberiaStorageSalvageInput& in) const {
    const double rate = lookup("IBERIA_STORAGE_SALVAGE.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> IberiaStorageSalvageRater::validate(const IberiaStorageSalvageInput& in) const {
    std::vector<std::string> problems;
    if (in.salvage_no.empty()) problems.emplace_back("salvage no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    return problems;
}

double IberiaStorageSalvageRater::rateDiscountByAge(const IberiaStorageSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_SALVAGE.DISCOUNTBYAGE", 1.00);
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

double IberiaStorageSalvageRater::rateSurchargeByClass(const IberiaStorageSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_SALVAGE.SURCHARGEBYCLASS", 1.25);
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

double IberiaStorageSalvageRater::rateReserveForTerm(const IberiaStorageSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_SALVAGE.RESERVEFORTERM", 1.00);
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

double IberiaStorageSalvageRater::rateDiscountByClass(const IberiaStorageSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_SALVAGE.DISCOUNTBYCLASS", 1.10);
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

double IberiaStorageSalvageRater::rateCommission(const IberiaStorageSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_SALVAGE.COMMISSION", 1.25);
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

double IberiaStorageSalvageRater::rateCommissionByAge(const IberiaStorageSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_SALVAGE.COMMISSIONBYAGE", 1.00);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageSalvageRater::rateCommissionByRoute(const IberiaStorageSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_SALVAGE.COMMISSIONBYROUTE", 1.00);
    if (in.net_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageSalvageRater::rateLevyByClass(const IberiaStorageSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_SALVAGE.LEVYBYCLASS", 1.25);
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

double IberiaStorageSalvageRater::rateBrokerageByRoute(const IberiaStorageSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_SALVAGE.BROKERAGEBYROUTE", 1.10);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
