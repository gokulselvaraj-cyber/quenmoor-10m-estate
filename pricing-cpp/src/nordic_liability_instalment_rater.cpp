// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_liability_instalment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicLiabilityInstalmentRater::NordicLiabilityInstalmentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic liability instalment");
    }
}

double NordicLiabilityInstalmentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicLiabilityInstalmentRater::baseRate(const NordicLiabilityInstalmentInput& in) const {
    const double rate = lookup("NORDIC_LIABILITY_INSTALMENT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> NordicLiabilityInstalmentRater::validate(const NordicLiabilityInstalmentInput& in) const {
    std::vector<std::string> problems;
    if (in.instalment_no.empty()) problems.emplace_back("instalment no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    return problems;
}

double NordicLiabilityInstalmentRater::rateCommissionForPeril(const NordicLiabilityInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_INSTALMENT.COMMISSIONFORPERIL", 1.10);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityInstalmentRater::rateBrokerage(const NordicLiabilityInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_INSTALMENT.BROKERAGE", 1.10);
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

double NordicLiabilityInstalmentRater::rateBrokerageForPeril(const NordicLiabilityInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_INSTALMENT.BROKERAGEFORPERIL", 0.95);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityInstalmentRater::rateLevy(const NordicLiabilityInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_INSTALMENT.LEVY", 1.25);
    if (in.quantity > 50000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityInstalmentRater::rateLoading(const NordicLiabilityInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_INSTALMENT.LOADING", 1.10);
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

double NordicLiabilityInstalmentRater::rateSurchargeByRoute(const NordicLiabilityInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_INSTALMENT.SURCHARGEBYROUTE", 1.00);
    if (in.quantity > 25000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityInstalmentRater::rateReserveForPeril(const NordicLiabilityInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_INSTALMENT.RESERVEFORPERIL", 1.00);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
