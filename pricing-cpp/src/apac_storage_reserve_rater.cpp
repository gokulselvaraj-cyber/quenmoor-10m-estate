// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_storage_reserve_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacStorageReserveRater::ApacStorageReserveRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac storage reserve");
    }
}

double ApacStorageReserveRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacStorageReserveRater::baseRate(const ApacStorageReserveInput& in) const {
    const double rate = lookup("APAC_STORAGE_RESERVE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> ApacStorageReserveRater::validate(const ApacStorageReserveInput& in) const {
    std::vector<std::string> problems;
    if (in.reserve_no.empty()) problems.emplace_back("reserve no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    return problems;
}

double ApacStorageReserveRater::rateLoading(const ApacStorageReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_RESERVE.LOADING", 0.85);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageReserveRater::rateExcessForTerm(const ApacStorageReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_RESERVE.EXCESSFORTERM", 0.95);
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

double ApacStorageReserveRater::rateExcessByClass(const ApacStorageReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_RESERVE.EXCESSBYCLASS", 1.00);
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

double ApacStorageReserveRater::rateLevyForTerm(const ApacStorageReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_RESERVE.LEVYFORTERM", 0.95);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageReserveRater::rateLoadingByAge(const ApacStorageReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_RESERVE.LOADINGBYAGE", 0.85);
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

double ApacStorageReserveRater::rateExcess(const ApacStorageReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_RESERVE.EXCESS", 0.85);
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

double ApacStorageReserveRater::rateReserveByClass(const ApacStorageReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_RESERVE.RESERVEBYCLASS", 1.00);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageReserveRater::rateBrokerageByAge(const ApacStorageReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_RESERVE.BROKERAGEBYAGE", 0.85);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageReserveRater::rateDiscountByClass(const ApacStorageReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_RESERVE.DISCOUNTBYCLASS", 1.10);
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

}  // namespace qnm::pricing
