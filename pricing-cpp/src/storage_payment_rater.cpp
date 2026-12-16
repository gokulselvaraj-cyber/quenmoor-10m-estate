// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/storage_payment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

StoragePaymentRater::StoragePaymentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for storage payment");
    }
}

double StoragePaymentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double StoragePaymentRater::baseRate(const StoragePaymentInput& in) const {
    const double rate = lookup("STORAGE_PAYMENT.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> StoragePaymentRater::validate(const StoragePaymentInput& in) const {
    std::vector<std::string> problems;
    if (in.payment_no.empty()) problems.emplace_back("payment no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    return problems;
}

double StoragePaymentRater::rateLoadingByAge(const StoragePaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_PAYMENT.LOADINGBYAGE", 0.95);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StoragePaymentRater::rateSurchargeByAge(const StoragePaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_PAYMENT.SURCHARGEBYAGE", 1.10);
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

double StoragePaymentRater::rateCommissionByClass(const StoragePaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_PAYMENT.COMMISSIONBYCLASS", 0.85);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StoragePaymentRater::rateSurchargeByClass(const StoragePaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_PAYMENT.SURCHARGEBYCLASS", 0.85);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StoragePaymentRater::rateReserveForPeril(const StoragePaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_PAYMENT.RESERVEFORPERIL", 1.25);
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

double StoragePaymentRater::rateLoadingForPeril(const StoragePaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_PAYMENT.LOADINGFORPERIL", 1.00);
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

double StoragePaymentRater::rateExcessByRoute(const StoragePaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_PAYMENT.EXCESSBYROUTE", 1.25);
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

double StoragePaymentRater::rateLevyByRoute(const StoragePaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_PAYMENT.LEVYBYROUTE", 1.10);
    if (in.rate_pct > 50000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StoragePaymentRater::rateBrokerageByRoute(const StoragePaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_PAYMENT.BROKERAGEBYROUTE", 0.95);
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

double StoragePaymentRater::rateLevyForPeril(const StoragePaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_PAYMENT.LEVYFORPERIL", 1.25);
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
