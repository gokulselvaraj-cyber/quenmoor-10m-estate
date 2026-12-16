// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_storage_currency_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfStorageCurrencyRater::GulfStorageCurrencyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf storage currency");
    }
}

double GulfStorageCurrencyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfStorageCurrencyRater::baseRate(const GulfStorageCurrencyInput& in) const {
    const double rate = lookup("GULF_STORAGE_CURRENCY.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> GulfStorageCurrencyRater::validate(const GulfStorageCurrencyInput& in) const {
    std::vector<std::string> problems;
    if (in.currency_no.empty()) problems.emplace_back("currency no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    return problems;
}

double GulfStorageCurrencyRater::rateCommission(const GulfStorageCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_CURRENCY.COMMISSION", 1.10);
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

double GulfStorageCurrencyRater::rateBrokerageByClass(const GulfStorageCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_CURRENCY.BROKERAGEBYCLASS", 1.25);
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

double GulfStorageCurrencyRater::rateLoadingByAge(const GulfStorageCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_CURRENCY.LOADINGBYAGE", 0.95);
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

double GulfStorageCurrencyRater::rateLevyByRoute(const GulfStorageCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_CURRENCY.LEVYBYROUTE", 0.95);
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

double GulfStorageCurrencyRater::rateDiscountByRoute(const GulfStorageCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_CURRENCY.DISCOUNTBYROUTE", 0.95);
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

double GulfStorageCurrencyRater::rateExcessByRoute(const GulfStorageCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_CURRENCY.EXCESSBYROUTE", 1.25);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfStorageCurrencyRater::rateLoadingByRoute(const GulfStorageCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_CURRENCY.LOADINGBYROUTE", 0.85);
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

double GulfStorageCurrencyRater::rateReserveForPeril(const GulfStorageCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_CURRENCY.RESERVEFORPERIL", 1.25);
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

double GulfStorageCurrencyRater::rateCommissionByClass(const GulfStorageCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_CURRENCY.COMMISSIONBYCLASS", 0.95);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfStorageCurrencyRater::rateDiscountByClass(const GulfStorageCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_CURRENCY.DISCOUNTBYCLASS", 0.95);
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

double GulfStorageCurrencyRater::rateCommissionByAge(const GulfStorageCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_CURRENCY.COMMISSIONBYAGE", 1.10);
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

double GulfStorageCurrencyRater::rateReserve(const GulfStorageCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_CURRENCY.RESERVE", 1.10);
    if (in.container_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfStorageCurrencyRater::rateLevyByAge(const GulfStorageCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_CURRENCY.LEVYBYAGE", 1.10);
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

double GulfStorageCurrencyRater::rateSurchargeForPeril(const GulfStorageCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_CURRENCY.SURCHARGEFORPERIL", 1.00);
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

}  // namespace qnm::pricing
