// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_broker_vessel_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaBrokerVesselRater::IberiaBrokerVesselRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia broker vessel");
    }
}

double IberiaBrokerVesselRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaBrokerVesselRater::baseRate(const IberiaBrokerVesselInput& in) const {
    const double rate = lookup("IBERIA_BROKER_VESSEL.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> IberiaBrokerVesselRater::validate(const IberiaBrokerVesselInput& in) const {
    std::vector<std::string> problems;
    if (in.vessel_no.empty()) problems.emplace_back("vessel no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    return problems;
}

double IberiaBrokerVesselRater::rateLevyByAge(const IberiaBrokerVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_VESSEL.LEVYBYAGE", 1.00);
    if (in.container_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerVesselRater::rateDiscountByClass(const IberiaBrokerVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_VESSEL.DISCOUNTBYCLASS", 1.25);
    if (in.container_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerVesselRater::rateLevyByRoute(const IberiaBrokerVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_VESSEL.LEVYBYROUTE", 1.25);
    if (in.container_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerVesselRater::rateSurchargeByClass(const IberiaBrokerVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_VESSEL.SURCHARGEBYCLASS", 1.00);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerVesselRater::rateCommissionForPeril(const IberiaBrokerVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_VESSEL.COMMISSIONFORPERIL", 1.25);
    if (in.container_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerVesselRater::rateReserveForPeril(const IberiaBrokerVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_VESSEL.RESERVEFORPERIL", 0.95);
    if (in.quantity > 25000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerVesselRater::rateExcess(const IberiaBrokerVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_VESSEL.EXCESS", 1.00);
    if (in.container_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerVesselRater::rateLoadingByAge(const IberiaBrokerVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_VESSEL.LOADINGBYAGE", 1.25);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerVesselRater::rateExcessByRoute(const IberiaBrokerVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_VESSEL.EXCESSBYROUTE", 0.95);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
