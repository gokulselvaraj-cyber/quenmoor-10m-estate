// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_liability_peril_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicLiabilityPerilRater::NordicLiabilityPerilRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic liability peril");
    }
}

double NordicLiabilityPerilRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicLiabilityPerilRater::baseRate(const NordicLiabilityPerilInput& in) const {
    const double rate = lookup("NORDIC_LIABILITY_PERIL.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> NordicLiabilityPerilRater::validate(const NordicLiabilityPerilInput& in) const {
    std::vector<std::string> problems;
    if (in.peril_no.empty()) problems.emplace_back("peril no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    return problems;
}

double NordicLiabilityPerilRater::rateCommissionByAge(const NordicLiabilityPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_PERIL.COMMISSIONBYAGE", 1.00);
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

double NordicLiabilityPerilRater::rateSurchargeByAge(const NordicLiabilityPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_PERIL.SURCHARGEBYAGE", 1.10);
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

double NordicLiabilityPerilRater::rateExcessForPeril(const NordicLiabilityPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_PERIL.EXCESSFORPERIL", 1.00);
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

double NordicLiabilityPerilRater::rateReserveByClass(const NordicLiabilityPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_PERIL.RESERVEBYCLASS", 0.95);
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

}  // namespace qnm::pricing
