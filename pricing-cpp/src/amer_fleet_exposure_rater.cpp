// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_fleet_exposure_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerFleetExposureRater::AmerFleetExposureRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer fleet exposure");
    }
}

double AmerFleetExposureRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerFleetExposureRater::baseRate(const AmerFleetExposureInput& in) const {
    const double rate = lookup("AMER_FLEET_EXPOSURE.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> AmerFleetExposureRater::validate(const AmerFleetExposureInput& in) const {
    std::vector<std::string> problems;
    if (in.exposure_no.empty()) problems.emplace_back("exposure no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    return problems;
}

double AmerFleetExposureRater::rateLoadingByClass(const AmerFleetExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_EXPOSURE.LOADINGBYCLASS", 0.95);
    if (in.reserve_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetExposureRater::rateSurchargeForPeril(const AmerFleetExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_EXPOSURE.SURCHARGEFORPERIL", 1.10);
    if (in.quantity > 50000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetExposureRater::rateReserveByAge(const AmerFleetExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_EXPOSURE.RESERVEBYAGE", 1.10);
    if (in.quantity > 1000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetExposureRater::rateCommissionForPeril(const AmerFleetExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_EXPOSURE.COMMISSIONFORPERIL", 1.10);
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

double AmerFleetExposureRater::rateBrokerageForPeril(const AmerFleetExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_EXPOSURE.BROKERAGEFORPERIL", 1.00);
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

double AmerFleetExposureRater::rateExcessByClass(const AmerFleetExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_EXPOSURE.EXCESSBYCLASS", 1.10);
    if (in.deductible_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetExposureRater::rateSurchargeForTerm(const AmerFleetExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_EXPOSURE.SURCHARGEFORTERM", 1.00);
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

double AmerFleetExposureRater::rateLevyByClass(const AmerFleetExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_EXPOSURE.LEVYBYCLASS", 1.25);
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

double AmerFleetExposureRater::rateCommission(const AmerFleetExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_EXPOSURE.COMMISSION", 1.00);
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

double AmerFleetExposureRater::rateBrokerageByRoute(const AmerFleetExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_EXPOSURE.BROKERAGEBYROUTE", 0.95);
    if (in.quantity > 1000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetExposureRater::rateExcess(const AmerFleetExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_EXPOSURE.EXCESS", 0.85);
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

double AmerFleetExposureRater::rateExcessForTerm(const AmerFleetExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_EXPOSURE.EXCESSFORTERM", 1.10);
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

double AmerFleetExposureRater::rateLevyByRoute(const AmerFleetExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_EXPOSURE.LEVYBYROUTE", 1.25);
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

}  // namespace qnm::pricing
