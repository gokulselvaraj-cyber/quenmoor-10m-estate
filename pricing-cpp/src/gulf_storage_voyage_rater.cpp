// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_storage_voyage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfStorageVoyageRater::GulfStorageVoyageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf storage voyage");
    }
}

double GulfStorageVoyageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfStorageVoyageRater::baseRate(const GulfStorageVoyageInput& in) const {
    const double rate = lookup("GULF_STORAGE_VOYAGE.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> GulfStorageVoyageRater::validate(const GulfStorageVoyageInput& in) const {
    std::vector<std::string> problems;
    if (in.voyage_no.empty()) problems.emplace_back("voyage no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    return problems;
}

double GulfStorageVoyageRater::rateCommissionByRoute(const GulfStorageVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_VOYAGE.COMMISSIONBYROUTE", 0.85);
    if (in.container_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfStorageVoyageRater::rateCommission(const GulfStorageVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_VOYAGE.COMMISSION", 0.95);
    if (in.container_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfStorageVoyageRater::rateLoadingByAge(const GulfStorageVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_VOYAGE.LOADINGBYAGE", 1.25);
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

double GulfStorageVoyageRater::rateSurchargeByRoute(const GulfStorageVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_VOYAGE.SURCHARGEBYROUTE", 1.25);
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

double GulfStorageVoyageRater::rateExcessForPeril(const GulfStorageVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_VOYAGE.EXCESSFORPERIL", 1.25);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfStorageVoyageRater::rateExcessByClass(const GulfStorageVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_VOYAGE.EXCESSBYCLASS", 1.00);
    if (in.container_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfStorageVoyageRater::rateSurchargeByAge(const GulfStorageVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_VOYAGE.SURCHARGEBYAGE", 1.00);
    if (in.gross_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfStorageVoyageRater::rateExcessByAge(const GulfStorageVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_VOYAGE.EXCESSBYAGE", 1.25);
    if (in.gross_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfStorageVoyageRater::rateLoading(const GulfStorageVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_VOYAGE.LOADING", 1.10);
    if (in.container_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
