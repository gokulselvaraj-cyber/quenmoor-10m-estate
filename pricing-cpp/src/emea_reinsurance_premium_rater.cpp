// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_reinsurance_premium_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaReinsurancePremiumRater::EmeaReinsurancePremiumRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea reinsurance premium");
    }
}

double EmeaReinsurancePremiumRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaReinsurancePremiumRater::baseRate(const EmeaReinsurancePremiumInput& in) const {
    const double rate = lookup("EMEA_REINSURANCE_PREMIUM.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> EmeaReinsurancePremiumRater::validate(const EmeaReinsurancePremiumInput& in) const {
    std::vector<std::string> problems;
    if (in.premium_no.empty()) problems.emplace_back("premium no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    return problems;
}

double EmeaReinsurancePremiumRater::rateCommissionByAge(const EmeaReinsurancePremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_PREMIUM.COMMISSIONBYAGE", 0.85);
    if (in.deductible_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsurancePremiumRater::rateCommissionForPeril(const EmeaReinsurancePremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_PREMIUM.COMMISSIONFORPERIL", 1.10);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsurancePremiumRater::rateDiscountByClass(const EmeaReinsurancePremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_PREMIUM.DISCOUNTBYCLASS", 1.00);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsurancePremiumRater::rateCommission(const EmeaReinsurancePremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_PREMIUM.COMMISSION", 0.95);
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

double EmeaReinsurancePremiumRater::rateReserveByRoute(const EmeaReinsurancePremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_PREMIUM.RESERVEBYROUTE", 1.10);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsurancePremiumRater::rateLevyForPeril(const EmeaReinsurancePremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_PREMIUM.LEVYFORPERIL", 1.25);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsurancePremiumRater::rateReserveByClass(const EmeaReinsurancePremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_PREMIUM.RESERVEBYCLASS", 0.85);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
