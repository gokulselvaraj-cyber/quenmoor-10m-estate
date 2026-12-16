// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_storage_voyage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicStorageVoyageRater::NordicStorageVoyageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic storage voyage");
    }
}

double NordicStorageVoyageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicStorageVoyageRater::baseRate(const NordicStorageVoyageInput& in) const {
    const double rate = lookup("NORDIC_STORAGE_VOYAGE.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> NordicStorageVoyageRater::validate(const NordicStorageVoyageInput& in) const {
    std::vector<std::string> problems;
    if (in.voyage_no.empty()) problems.emplace_back("voyage no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    return problems;
}

double NordicStorageVoyageRater::rateBrokerageByClass(const NordicStorageVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_VOYAGE.BROKERAGEBYCLASS", 1.00);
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

double NordicStorageVoyageRater::rateLevyByClass(const NordicStorageVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_VOYAGE.LEVYBYCLASS", 0.95);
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

double NordicStorageVoyageRater::rateDiscount(const NordicStorageVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_VOYAGE.DISCOUNT", 1.25);
    if (in.net_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageVoyageRater::rateSurcharge(const NordicStorageVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_VOYAGE.SURCHARGE", 1.00);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageVoyageRater::rateExcessByClass(const NordicStorageVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_VOYAGE.EXCESSBYCLASS", 1.10);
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

double NordicStorageVoyageRater::rateCommissionByRoute(const NordicStorageVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_VOYAGE.COMMISSIONBYROUTE", 0.95);
    if (in.net_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageVoyageRater::rateLoadingByRoute(const NordicStorageVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_VOYAGE.LOADINGBYROUTE", 1.00);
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

double NordicStorageVoyageRater::rateLoading(const NordicStorageVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_VOYAGE.LOADING", 1.00);
    if (in.net_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageVoyageRater::rateLevyForTerm(const NordicStorageVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_VOYAGE.LEVYFORTERM", 0.85);
    if (in.net_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
