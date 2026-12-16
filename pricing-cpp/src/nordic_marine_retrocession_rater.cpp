// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_marine_retrocession_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicMarineRetrocessionRater::NordicMarineRetrocessionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic marine retrocession");
    }
}

double NordicMarineRetrocessionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicMarineRetrocessionRater::baseRate(const NordicMarineRetrocessionInput& in) const {
    const double rate = lookup("NORDIC_MARINE_RETROCESSION.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> NordicMarineRetrocessionRater::validate(const NordicMarineRetrocessionInput& in) const {
    std::vector<std::string> problems;
    if (in.retrocession_no.empty()) problems.emplace_back("retrocession no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    return problems;
}

double NordicMarineRetrocessionRater::rateCommissionForPeril(const NordicMarineRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_RETROCESSION.COMMISSIONFORPERIL", 0.95);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineRetrocessionRater::rateLoadingByRoute(const NordicMarineRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_RETROCESSION.LOADINGBYROUTE", 0.95);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineRetrocessionRater::rateExcessByClass(const NordicMarineRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_RETROCESSION.EXCESSBYCLASS", 0.95);
    if (in.reserve_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineRetrocessionRater::rateExcessByAge(const NordicMarineRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_RETROCESSION.EXCESSBYAGE", 0.95);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineRetrocessionRater::rateCommissionByRoute(const NordicMarineRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_RETROCESSION.COMMISSIONBYROUTE", 0.95);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineRetrocessionRater::rateLevyByRoute(const NordicMarineRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_RETROCESSION.LEVYBYROUTE", 1.25);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineRetrocessionRater::rateReserveForPeril(const NordicMarineRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_RETROCESSION.RESERVEFORPERIL", 0.85);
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

double NordicMarineRetrocessionRater::rateLoading(const NordicMarineRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_RETROCESSION.LOADING", 0.95);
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

}  // namespace qnm::pricing
