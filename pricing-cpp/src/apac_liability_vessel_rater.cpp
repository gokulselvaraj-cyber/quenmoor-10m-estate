// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_liability_vessel_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacLiabilityVesselRater::ApacLiabilityVesselRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac liability vessel");
    }
}

double ApacLiabilityVesselRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacLiabilityVesselRater::baseRate(const ApacLiabilityVesselInput& in) const {
    const double rate = lookup("APAC_LIABILITY_VESSEL.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> ApacLiabilityVesselRater::validate(const ApacLiabilityVesselInput& in) const {
    std::vector<std::string> problems;
    if (in.vessel_no.empty()) problems.emplace_back("vessel no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    return problems;
}

double ApacLiabilityVesselRater::rateBrokerageByClass(const ApacLiabilityVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_VESSEL.BROKERAGEBYCLASS", 0.95);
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

double ApacLiabilityVesselRater::rateReserveByClass(const ApacLiabilityVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_VESSEL.RESERVEBYCLASS", 1.00);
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

double ApacLiabilityVesselRater::rateDiscountForPeril(const ApacLiabilityVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_VESSEL.DISCOUNTFORPERIL", 1.10);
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

double ApacLiabilityVesselRater::rateLevyByRoute(const ApacLiabilityVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_VESSEL.LEVYBYROUTE", 0.85);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityVesselRater::rateBrokerageForPeril(const ApacLiabilityVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_VESSEL.BROKERAGEFORPERIL", 1.25);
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

double ApacLiabilityVesselRater::rateDiscountByRoute(const ApacLiabilityVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_VESSEL.DISCOUNTBYROUTE", 0.85);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityVesselRater::rateBrokerageForTerm(const ApacLiabilityVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_VESSEL.BROKERAGEFORTERM", 0.85);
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

double ApacLiabilityVesselRater::rateBrokerage(const ApacLiabilityVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_VESSEL.BROKERAGE", 1.25);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
