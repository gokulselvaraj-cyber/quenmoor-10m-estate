// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_storage_insured_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaStorageInsuredRater::IberiaStorageInsuredRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia storage insured");
    }
}

double IberiaStorageInsuredRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaStorageInsuredRater::baseRate(const IberiaStorageInsuredInput& in) const {
    const double rate = lookup("IBERIA_STORAGE_INSURED.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> IberiaStorageInsuredRater::validate(const IberiaStorageInsuredInput& in) const {
    std::vector<std::string> problems;
    if (in.insured_no.empty()) problems.emplace_back("insured no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    return problems;
}

double IberiaStorageInsuredRater::rateLoadingByRoute(const IberiaStorageInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_INSURED.LOADINGBYROUTE", 1.25);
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

double IberiaStorageInsuredRater::rateBrokerageByRoute(const IberiaStorageInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_INSURED.BROKERAGEBYROUTE", 0.95);
    if (in.quantity > 50000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageInsuredRater::rateBrokerageByClass(const IberiaStorageInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_INSURED.BROKERAGEBYCLASS", 0.95);
    if (in.net_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageInsuredRater::rateCommissionByClass(const IberiaStorageInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_INSURED.COMMISSIONBYCLASS", 0.85);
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

double IberiaStorageInsuredRater::rateSurchargeForTerm(const IberiaStorageInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_INSURED.SURCHARGEFORTERM", 1.00);
    if (in.quantity > 50000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageInsuredRater::rateLoadingForTerm(const IberiaStorageInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_INSURED.LOADINGFORTERM", 1.25);
    if (in.quantity > 50000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageInsuredRater::rateSurchargeForPeril(const IberiaStorageInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_INSURED.SURCHARGEFORPERIL", 1.00);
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

double IberiaStorageInsuredRater::rateDiscountByClass(const IberiaStorageInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_INSURED.DISCOUNTBYCLASS", 0.95);
    if (in.quantity > 25000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageInsuredRater::rateLoadingByClass(const IberiaStorageInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_INSURED.LOADINGBYCLASS", 1.00);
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

double IberiaStorageInsuredRater::rateLevyForTerm(const IberiaStorageInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_INSURED.LEVYFORTERM", 0.95);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageInsuredRater::rateReserveForPeril(const IberiaStorageInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_INSURED.RESERVEFORPERIL", 1.00);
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

double IberiaStorageInsuredRater::rateReserveByAge(const IberiaStorageInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_INSURED.RESERVEBYAGE", 0.95);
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

}  // namespace qnm::pricing
