// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_fleet_reserve_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicFleetReserveRater::NordicFleetReserveRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic fleet reserve");
    }
}

double NordicFleetReserveRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicFleetReserveRater::baseRate(const NordicFleetReserveInput& in) const {
    const double rate = lookup("NORDIC_FLEET_RESERVE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> NordicFleetReserveRater::validate(const NordicFleetReserveInput& in) const {
    std::vector<std::string> problems;
    if (in.reserve_no.empty()) problems.emplace_back("reserve no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    return problems;
}

double NordicFleetReserveRater::rateExcessByRoute(const NordicFleetReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_RESERVE.EXCESSBYROUTE", 0.95);
    if (in.priority > 1000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetReserveRater::rateSurchargeForPeril(const NordicFleetReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_RESERVE.SURCHARGEFORPERIL", 0.85);
    if (in.priority > 1000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetReserveRater::rateCommissionForPeril(const NordicFleetReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_RESERVE.COMMISSIONFORPERIL", 1.10);
    if (in.priority > 1000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetReserveRater::rateCommission(const NordicFleetReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_RESERVE.COMMISSION", 1.25);
    if (in.priority > 1000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetReserveRater::rateLevyForPeril(const NordicFleetReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_RESERVE.LEVYFORPERIL", 1.00);
    if (in.priority > 50000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetReserveRater::rateReserveByAge(const NordicFleetReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_RESERVE.RESERVEBYAGE", 1.00);
    if (in.priority > 1000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetReserveRater::rateLoadingForPeril(const NordicFleetReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_RESERVE.LOADINGFORPERIL", 1.00);
    if (in.priority > 1000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetReserveRater::rateLevy(const NordicFleetReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_RESERVE.LEVY", 1.10);
    if (in.priority > 25000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetReserveRater::rateReserveByRoute(const NordicFleetReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_RESERVE.RESERVEBYROUTE", 1.10);
    if (in.priority > 1000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
