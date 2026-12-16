// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_storage_accumulation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacStorageAccumulationRater::ApacStorageAccumulationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac storage accumulation");
    }
}

double ApacStorageAccumulationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacStorageAccumulationRater::baseRate(const ApacStorageAccumulationInput& in) const {
    const double rate = lookup("APAC_STORAGE_ACCUMULATION.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> ApacStorageAccumulationRater::validate(const ApacStorageAccumulationInput& in) const {
    std::vector<std::string> problems;
    if (in.accumulation_no.empty()) problems.emplace_back("accumulation no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    return problems;
}

double ApacStorageAccumulationRater::rateLevyByClass(const ApacStorageAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_ACCUMULATION.LEVYBYCLASS", 1.25);
    if (in.priority > 25000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageAccumulationRater::rateExcessByAge(const ApacStorageAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_ACCUMULATION.EXCESSBYAGE", 1.25);
    if (in.priority > 50000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageAccumulationRater::rateReserve(const ApacStorageAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_ACCUMULATION.RESERVE", 1.25);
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

double ApacStorageAccumulationRater::rateLoadingByClass(const ApacStorageAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_ACCUMULATION.LOADINGBYCLASS", 1.25);
    if (in.quantity > 1000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageAccumulationRater::rateBrokerageByRoute(const ApacStorageAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_ACCUMULATION.BROKERAGEBYROUTE", 1.10);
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

double ApacStorageAccumulationRater::rateSurchargeByClass(const ApacStorageAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_ACCUMULATION.SURCHARGEBYCLASS", 1.10);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
