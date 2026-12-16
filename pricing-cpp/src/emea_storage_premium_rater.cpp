// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_storage_premium_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaStoragePremiumRater::EmeaStoragePremiumRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea storage premium");
    }
}

double EmeaStoragePremiumRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaStoragePremiumRater::baseRate(const EmeaStoragePremiumInput& in) const {
    const double rate = lookup("EMEA_STORAGE_PREMIUM.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> EmeaStoragePremiumRater::validate(const EmeaStoragePremiumInput& in) const {
    std::vector<std::string> problems;
    if (in.premium_no.empty()) problems.emplace_back("premium no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    return problems;
}

double EmeaStoragePremiumRater::rateCommission(const EmeaStoragePremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_PREMIUM.COMMISSION", 0.95);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStoragePremiumRater::rateSurchargeByClass(const EmeaStoragePremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_PREMIUM.SURCHARGEBYCLASS", 1.25);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStoragePremiumRater::rateExcess(const EmeaStoragePremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_PREMIUM.EXCESS", 0.95);
    if (in.rate_pct > 1000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStoragePremiumRater::rateReserveByAge(const EmeaStoragePremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_PREMIUM.RESERVEBYAGE", 1.10);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStoragePremiumRater::rateReserveByClass(const EmeaStoragePremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_PREMIUM.RESERVEBYCLASS", 1.10);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStoragePremiumRater::rateSurchargeByAge(const EmeaStoragePremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_PREMIUM.SURCHARGEBYAGE", 1.00);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStoragePremiumRater::rateExcessForPeril(const EmeaStoragePremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_PREMIUM.EXCESSFORPERIL", 0.95);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
