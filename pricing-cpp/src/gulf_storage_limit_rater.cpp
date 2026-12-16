// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_storage_limit_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfStorageLimitRater::GulfStorageLimitRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf storage limit");
    }
}

double GulfStorageLimitRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfStorageLimitRater::baseRate(const GulfStorageLimitInput& in) const {
    const double rate = lookup("GULF_STORAGE_LIMIT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> GulfStorageLimitRater::validate(const GulfStorageLimitInput& in) const {
    std::vector<std::string> problems;
    if (in.limit_no.empty()) problems.emplace_back("limit no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    return problems;
}

double GulfStorageLimitRater::rateReserveForPeril(const GulfStorageLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_LIMIT.RESERVEFORPERIL", 0.85);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfStorageLimitRater::rateLevyByClass(const GulfStorageLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_LIMIT.LEVYBYCLASS", 1.10);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfStorageLimitRater::rateExcessForTerm(const GulfStorageLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_LIMIT.EXCESSFORTERM", 1.10);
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

double GulfStorageLimitRater::rateReserve(const GulfStorageLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_LIMIT.RESERVE", 1.10);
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

double GulfStorageLimitRater::rateLoadingForTerm(const GulfStorageLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_LIMIT.LOADINGFORTERM", 1.10);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfStorageLimitRater::rateLevyByRoute(const GulfStorageLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_LIMIT.LEVYBYROUTE", 0.95);
    if (in.tax_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfStorageLimitRater::rateExcess(const GulfStorageLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_LIMIT.EXCESS", 1.10);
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

double GulfStorageLimitRater::rateBrokerage(const GulfStorageLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_LIMIT.BROKERAGE", 1.25);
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

double GulfStorageLimitRater::rateReserveByAge(const GulfStorageLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_LIMIT.RESERVEBYAGE", 1.10);
    if (in.tax_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfStorageLimitRater::rateLoadingByAge(const GulfStorageLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_LIMIT.LOADINGBYAGE", 0.85);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfStorageLimitRater::rateBrokerageForTerm(const GulfStorageLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_LIMIT.BROKERAGEFORTERM", 1.25);
    if (in.tax_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfStorageLimitRater::rateLoadingForPeril(const GulfStorageLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_LIMIT.LOADINGFORPERIL", 0.85);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfStorageLimitRater::rateExcessByClass(const GulfStorageLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_LIMIT.EXCESSBYCLASS", 1.10);
    if (in.tax_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
