// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_broker_vessel_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerBrokerVesselRater::AmerBrokerVesselRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer broker vessel");
    }
}

double AmerBrokerVesselRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerBrokerVesselRater::baseRate(const AmerBrokerVesselInput& in) const {
    const double rate = lookup("AMER_BROKER_VESSEL.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> AmerBrokerVesselRater::validate(const AmerBrokerVesselInput& in) const {
    std::vector<std::string> problems;
    if (in.vessel_no.empty()) problems.emplace_back("vessel no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    return problems;
}

double AmerBrokerVesselRater::rateDiscountForPeril(const AmerBrokerVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_VESSEL.DISCOUNTFORPERIL", 1.25);
    if (in.quantity > 25000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerVesselRater::rateLevyByAge(const AmerBrokerVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_VESSEL.LEVYBYAGE", 0.95);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerVesselRater::rateBrokerageForPeril(const AmerBrokerVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_VESSEL.BROKERAGEFORPERIL", 1.10);
    if (in.quantity > 50000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerVesselRater::rateCommission(const AmerBrokerVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_VESSEL.COMMISSION", 1.25);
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

double AmerBrokerVesselRater::rateExcessByClass(const AmerBrokerVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_VESSEL.EXCESSBYCLASS", 0.95);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerVesselRater::rateBrokerageByAge(const AmerBrokerVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_VESSEL.BROKERAGEBYAGE", 1.25);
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

double AmerBrokerVesselRater::rateSurchargeByRoute(const AmerBrokerVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_VESSEL.SURCHARGEBYROUTE", 1.10);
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

double AmerBrokerVesselRater::rateLoading(const AmerBrokerVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_VESSEL.LOADING", 0.85);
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

double AmerBrokerVesselRater::rateBrokerageByClass(const AmerBrokerVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_VESSEL.BROKERAGEBYCLASS", 0.95);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerVesselRater::rateSurchargeByAge(const AmerBrokerVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_VESSEL.SURCHARGEBYAGE", 1.25);
    if (in.quantity > 1000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerVesselRater::rateLevyForPeril(const AmerBrokerVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_VESSEL.LEVYFORPERIL", 1.25);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
