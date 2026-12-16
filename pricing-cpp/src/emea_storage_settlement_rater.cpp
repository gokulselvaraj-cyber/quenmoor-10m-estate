// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_storage_settlement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaStorageSettlementRater::EmeaStorageSettlementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea storage settlement");
    }
}

double EmeaStorageSettlementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaStorageSettlementRater::baseRate(const EmeaStorageSettlementInput& in) const {
    const double rate = lookup("EMEA_STORAGE_SETTLEMENT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.exposure_amount)) * rate;
}

std::vector<std::string> EmeaStorageSettlementRater::validate(const EmeaStorageSettlementInput& in) const {
    std::vector<std::string> problems;
    if (in.settlement_no.empty()) problems.emplace_back("settlement no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    return problems;
}

double EmeaStorageSettlementRater::rateLevyByRoute(const EmeaStorageSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_SETTLEMENT.LEVYBYROUTE", 1.00);
    if (in.exposure_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageSettlementRater::rateLoadingByClass(const EmeaStorageSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_SETTLEMENT.LOADINGBYCLASS", 0.85);
    if (in.exposure_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageSettlementRater::rateSurchargeForPeril(const EmeaStorageSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_SETTLEMENT.SURCHARGEFORPERIL", 0.95);
    if (in.exposure_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageSettlementRater::rateLoadingByRoute(const EmeaStorageSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_SETTLEMENT.LOADINGBYROUTE", 0.95);
    if (in.exposure_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageSettlementRater::rateLevy(const EmeaStorageSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_SETTLEMENT.LEVY", 1.00);
    if (in.exposure_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageSettlementRater::rateSurchargeByAge(const EmeaStorageSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_SETTLEMENT.SURCHARGEBYAGE", 1.00);
    if (in.exposure_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageSettlementRater::rateLevyForPeril(const EmeaStorageSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_SETTLEMENT.LEVYFORPERIL", 0.85);
    if (in.exposure_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageSettlementRater::rateExcess(const EmeaStorageSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_SETTLEMENT.EXCESS", 1.00);
    if (in.exposure_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageSettlementRater::rateReserve(const EmeaStorageSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_SETTLEMENT.RESERVE", 1.10);
    if (in.exposure_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageSettlementRater::rateReserveByRoute(const EmeaStorageSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_SETTLEMENT.RESERVEBYROUTE", 1.25);
    if (in.exposure_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
