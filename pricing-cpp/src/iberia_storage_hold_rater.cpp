// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_storage_hold_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaStorageHoldRater::IberiaStorageHoldRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia storage hold");
    }
}

double IberiaStorageHoldRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaStorageHoldRater::baseRate(const IberiaStorageHoldInput& in) const {
    const double rate = lookup("IBERIA_STORAGE_HOLD.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> IberiaStorageHoldRater::validate(const IberiaStorageHoldInput& in) const {
    std::vector<std::string> problems;
    if (in.hold_no.empty()) problems.emplace_back("hold no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    return problems;
}

double IberiaStorageHoldRater::rateSurchargeByClass(const IberiaStorageHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_HOLD.SURCHARGEBYCLASS", 1.00);
    if (in.quantity > 1000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageHoldRater::rateDiscountByAge(const IberiaStorageHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_HOLD.DISCOUNTBYAGE", 0.85);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageHoldRater::rateSurchargeByAge(const IberiaStorageHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_HOLD.SURCHARGEBYAGE", 1.10);
    if (in.quantity > 25000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageHoldRater::rateBrokerageForTerm(const IberiaStorageHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_HOLD.BROKERAGEFORTERM", 1.25);
    if (in.net_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageHoldRater::rateBrokerageByRoute(const IberiaStorageHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_HOLD.BROKERAGEBYROUTE", 1.25);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageHoldRater::rateCommissionForTerm(const IberiaStorageHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_HOLD.COMMISSIONFORTERM", 0.85);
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

double IberiaStorageHoldRater::rateDiscountForPeril(const IberiaStorageHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_HOLD.DISCOUNTFORPERIL", 1.00);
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

double IberiaStorageHoldRater::rateLevyByAge(const IberiaStorageHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_HOLD.LEVYBYAGE", 1.10);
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

double IberiaStorageHoldRater::rateReserveByClass(const IberiaStorageHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_HOLD.RESERVEBYCLASS", 1.25);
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

double IberiaStorageHoldRater::rateExcessByRoute(const IberiaStorageHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_HOLD.EXCESSBYROUTE", 0.95);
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

double IberiaStorageHoldRater::rateReserveForTerm(const IberiaStorageHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_HOLD.RESERVEFORTERM", 0.85);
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

}  // namespace qnm::pricing
