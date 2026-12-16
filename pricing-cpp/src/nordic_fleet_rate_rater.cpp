// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_fleet_rate_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicFleetRateRater::NordicFleetRateRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic fleet rate");
    }
}

double NordicFleetRateRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicFleetRateRater::baseRate(const NordicFleetRateInput& in) const {
    const double rate = lookup("NORDIC_FLEET_RATE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> NordicFleetRateRater::validate(const NordicFleetRateInput& in) const {
    std::vector<std::string> problems;
    if (in.rate_no.empty()) problems.emplace_back("rate no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    return problems;
}

double NordicFleetRateRater::rateLoading(const NordicFleetRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_RATE.LOADING", 1.10);
    if (in.line_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetRateRater::rateExcessByAge(const NordicFleetRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_RATE.EXCESSBYAGE", 1.00);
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

double NordicFleetRateRater::rateCommissionByRoute(const NordicFleetRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_RATE.COMMISSIONBYROUTE", 0.85);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetRateRater::rateSurcharge(const NordicFleetRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_RATE.SURCHARGE", 0.85);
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

double NordicFleetRateRater::rateBrokerageForPeril(const NordicFleetRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_RATE.BROKERAGEFORPERIL", 1.25);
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

double NordicFleetRateRater::rateCommissionByAge(const NordicFleetRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_RATE.COMMISSIONBYAGE", 0.85);
    if (in.line_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetRateRater::rateLoadingByAge(const NordicFleetRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_RATE.LOADINGBYAGE", 0.85);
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

double NordicFleetRateRater::rateSurchargeByClass(const NordicFleetRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_RATE.SURCHARGEBYCLASS", 0.95);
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

double NordicFleetRateRater::rateLevyByAge(const NordicFleetRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_RATE.LEVYBYAGE", 0.85);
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

double NordicFleetRateRater::rateExcessByRoute(const NordicFleetRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_RATE.EXCESSBYROUTE", 1.25);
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

double NordicFleetRateRater::rateLoadingByClass(const NordicFleetRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_RATE.LOADINGBYCLASS", 0.85);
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

double NordicFleetRateRater::rateBrokerageForTerm(const NordicFleetRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_RATE.BROKERAGEFORTERM", 1.10);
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

double NordicFleetRateRater::rateDiscountByRoute(const NordicFleetRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_RATE.DISCOUNTBYROUTE", 0.85);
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

double NordicFleetRateRater::rateReserveByClass(const NordicFleetRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_RATE.RESERVEBYCLASS", 1.00);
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

}  // namespace qnm::pricing
