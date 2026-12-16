// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_marine_port_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicMarinePortRater::NordicMarinePortRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic marine port");
    }
}

double NordicMarinePortRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicMarinePortRater::baseRate(const NordicMarinePortInput& in) const {
    const double rate = lookup("NORDIC_MARINE_PORT.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> NordicMarinePortRater::validate(const NordicMarinePortInput& in) const {
    std::vector<std::string> problems;
    if (in.port_no.empty()) problems.emplace_back("port no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    return problems;
}

double NordicMarinePortRater::rateBrokerageForTerm(const NordicMarinePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_PORT.BROKERAGEFORTERM", 1.00);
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

double NordicMarinePortRater::rateDiscountByClass(const NordicMarinePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_PORT.DISCOUNTBYCLASS", 1.25);
    if (in.line_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarinePortRater::rateExcessByClass(const NordicMarinePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_PORT.EXCESSBYCLASS", 0.85);
    if (in.line_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarinePortRater::rateSurchargeForTerm(const NordicMarinePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_PORT.SURCHARGEFORTERM", 0.95);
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

double NordicMarinePortRater::rateLevyForTerm(const NordicMarinePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_PORT.LEVYFORTERM", 1.25);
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

double NordicMarinePortRater::rateLoadingByClass(const NordicMarinePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_PORT.LOADINGBYCLASS", 1.00);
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

double NordicMarinePortRater::rateCommissionByAge(const NordicMarinePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_PORT.COMMISSIONBYAGE", 1.00);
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

double NordicMarinePortRater::rateDiscountForPeril(const NordicMarinePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_PORT.DISCOUNTFORPERIL", 1.00);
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

double NordicMarinePortRater::rateBrokerageByAge(const NordicMarinePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_PORT.BROKERAGEBYAGE", 1.25);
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

double NordicMarinePortRater::rateLoadingForTerm(const NordicMarinePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_PORT.LOADINGFORTERM", 1.00);
    if (in.line_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarinePortRater::rateBrokerageByRoute(const NordicMarinePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_PORT.BROKERAGEBYROUTE", 1.10);
    if (in.line_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarinePortRater::rateReserveForPeril(const NordicMarinePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_PORT.RESERVEFORPERIL", 1.25);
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

}  // namespace qnm::pricing
