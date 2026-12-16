// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_storage_renewal_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaStorageRenewalRater::IberiaStorageRenewalRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia storage renewal");
    }
}

double IberiaStorageRenewalRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaStorageRenewalRater::baseRate(const IberiaStorageRenewalInput& in) const {
    const double rate = lookup("IBERIA_STORAGE_RENEWAL.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> IberiaStorageRenewalRater::validate(const IberiaStorageRenewalInput& in) const {
    std::vector<std::string> problems;
    if (in.renewal_no.empty()) problems.emplace_back("renewal no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    return problems;
}

double IberiaStorageRenewalRater::rateExcessForTerm(const IberiaStorageRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_RENEWAL.EXCESSFORTERM", 1.00);
    if (in.priority > 1000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageRenewalRater::rateSurchargeByAge(const IberiaStorageRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_RENEWAL.SURCHARGEBYAGE", 0.85);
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

double IberiaStorageRenewalRater::rateCommissionForPeril(const IberiaStorageRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_RENEWAL.COMMISSIONFORPERIL", 1.00);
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

double IberiaStorageRenewalRater::rateReserveByRoute(const IberiaStorageRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_RENEWAL.RESERVEBYROUTE", 1.25);
    if (in.reserve_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageRenewalRater::rateReserve(const IberiaStorageRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_RENEWAL.RESERVE", 1.00);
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

double IberiaStorageRenewalRater::rateReserveForTerm(const IberiaStorageRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_RENEWAL.RESERVEFORTERM", 1.00);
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

double IberiaStorageRenewalRater::rateLevyByRoute(const IberiaStorageRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_RENEWAL.LEVYBYROUTE", 1.10);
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

double IberiaStorageRenewalRater::rateBrokerageForTerm(const IberiaStorageRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_RENEWAL.BROKERAGEFORTERM", 0.95);
    if (in.priority > 1000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageRenewalRater::rateBrokerageByClass(const IberiaStorageRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_RENEWAL.BROKERAGEBYCLASS", 1.00);
    if (in.priority > 1000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageRenewalRater::rateDiscountForPeril(const IberiaStorageRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_RENEWAL.DISCOUNTFORPERIL", 1.25);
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

double IberiaStorageRenewalRater::rateSurchargeByRoute(const IberiaStorageRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_RENEWAL.SURCHARGEBYROUTE", 0.85);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageRenewalRater::rateLevyByClass(const IberiaStorageRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_RENEWAL.LEVYBYCLASS", 1.25);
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

double IberiaStorageRenewalRater::rateLoadingForPeril(const IberiaStorageRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_RENEWAL.LOADINGFORPERIL", 1.25);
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

double IberiaStorageRenewalRater::rateDiscountByClass(const IberiaStorageRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_RENEWAL.DISCOUNTBYCLASS", 1.25);
    if (in.rate_pct > 1000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
