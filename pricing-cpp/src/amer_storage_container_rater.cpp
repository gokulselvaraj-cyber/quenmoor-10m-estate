// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_storage_container_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerStorageContainerRater::AmerStorageContainerRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer storage container");
    }
}

double AmerStorageContainerRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerStorageContainerRater::baseRate(const AmerStorageContainerInput& in) const {
    const double rate = lookup("AMER_STORAGE_CONTAINER.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> AmerStorageContainerRater::validate(const AmerStorageContainerInput& in) const {
    std::vector<std::string> problems;
    if (in.container_no.empty()) problems.emplace_back("container no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    return problems;
}

double AmerStorageContainerRater::rateLevyForTerm(const AmerStorageContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_CONTAINER.LEVYFORTERM", 1.25);
    if (in.priority > 1000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageContainerRater::rateSurchargeByAge(const AmerStorageContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_CONTAINER.SURCHARGEBYAGE", 1.25);
    if (in.priority > 1000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageContainerRater::rateReserveByClass(const AmerStorageContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_CONTAINER.RESERVEBYCLASS", 1.10);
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

double AmerStorageContainerRater::rateBrokerageByClass(const AmerStorageContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_CONTAINER.BROKERAGEBYCLASS", 1.25);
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

double AmerStorageContainerRater::rateReserveForTerm(const AmerStorageContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_CONTAINER.RESERVEFORTERM", 1.00);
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

double AmerStorageContainerRater::rateBrokerageForPeril(const AmerStorageContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_CONTAINER.BROKERAGEFORPERIL", 1.10);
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

}  // namespace qnm::pricing
