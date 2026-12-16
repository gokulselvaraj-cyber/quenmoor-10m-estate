// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/storage_limit_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

StorageLimitRater::StorageLimitRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for storage limit");
    }
}

double StorageLimitRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double StorageLimitRater::baseRate(const StorageLimitInput& in) const {
    const double rate = lookup("STORAGE_LIMIT.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> StorageLimitRater::validate(const StorageLimitInput& in) const {
    std::vector<std::string> problems;
    if (in.limit_no.empty()) problems.emplace_back("limit no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    return problems;
}

double StorageLimitRater::rateLevyByRoute(const StorageLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_LIMIT.LEVYBYROUTE", 1.25);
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

double StorageLimitRater::rateCommissionForTerm(const StorageLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_LIMIT.COMMISSIONFORTERM", 1.10);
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

double StorageLimitRater::rateExcessByAge(const StorageLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_LIMIT.EXCESSBYAGE", 1.25);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageLimitRater::rateBrokerageByAge(const StorageLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_LIMIT.BROKERAGEBYAGE", 1.25);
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

double StorageLimitRater::rateLoadingByClass(const StorageLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_LIMIT.LOADINGBYCLASS", 0.95);
    if (in.sum_insured > 25000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageLimitRater::rateReserveByRoute(const StorageLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_LIMIT.RESERVEBYROUTE", 0.95);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
