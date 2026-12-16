// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/storage_currency_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

StorageCurrencyRater::StorageCurrencyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for storage currency");
    }
}

double StorageCurrencyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double StorageCurrencyRater::baseRate(const StorageCurrencyInput& in) const {
    const double rate = lookup("STORAGE_CURRENCY.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> StorageCurrencyRater::validate(const StorageCurrencyInput& in) const {
    std::vector<std::string> problems;
    if (in.currency_no.empty()) problems.emplace_back("currency no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    return problems;
}

double StorageCurrencyRater::rateExcessByRoute(const StorageCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_CURRENCY.EXCESSBYROUTE", 1.10);
    if (in.priority > 25000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageCurrencyRater::rateDiscountForTerm(const StorageCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_CURRENCY.DISCOUNTFORTERM", 1.10);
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

double StorageCurrencyRater::rateBrokerageByClass(const StorageCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_CURRENCY.BROKERAGEBYCLASS", 1.10);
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

double StorageCurrencyRater::rateReserve(const StorageCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_CURRENCY.RESERVE", 1.00);
    if (in.container_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageCurrencyRater::rateBrokerageForTerm(const StorageCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_CURRENCY.BROKERAGEFORTERM", 0.95);
    if (in.priority > 25000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageCurrencyRater::rateCommissionForTerm(const StorageCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_CURRENCY.COMMISSIONFORTERM", 0.95);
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

double StorageCurrencyRater::rateReserveForPeril(const StorageCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_CURRENCY.RESERVEFORPERIL", 0.85);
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

double StorageCurrencyRater::rateDiscountByAge(const StorageCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_CURRENCY.DISCOUNTBYAGE", 1.10);
    if (in.priority > 1000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageCurrencyRater::rateSurchargeByClass(const StorageCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_CURRENCY.SURCHARGEBYCLASS", 0.85);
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

double StorageCurrencyRater::rateBrokerageByAge(const StorageCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_CURRENCY.BROKERAGEBYAGE", 1.00);
    if (in.priority > 50000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageCurrencyRater::rateDiscount(const StorageCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_CURRENCY.DISCOUNT", 1.10);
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

double StorageCurrencyRater::rateSurchargeByRoute(const StorageCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_CURRENCY.SURCHARGEBYROUTE", 0.95);
    if (in.priority > 1000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
