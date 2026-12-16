// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_marine_port_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacMarinePortRater::ApacMarinePortRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac marine port");
    }
}

double ApacMarinePortRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacMarinePortRater::baseRate(const ApacMarinePortInput& in) const {
    const double rate = lookup("APAC_MARINE_PORT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.exposure_amount)) * rate;
}

std::vector<std::string> ApacMarinePortRater::validate(const ApacMarinePortInput& in) const {
    std::vector<std::string> problems;
    if (in.port_no.empty()) problems.emplace_back("port no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    return problems;
}

double ApacMarinePortRater::rateDiscountByClass(const ApacMarinePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_PORT.DISCOUNTBYCLASS", 1.10);
    if (in.exposure_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarinePortRater::rateBrokerageForTerm(const ApacMarinePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_PORT.BROKERAGEFORTERM", 0.85);
    if (in.exposure_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarinePortRater::rateBrokerageForPeril(const ApacMarinePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_PORT.BROKERAGEFORPERIL", 1.25);
    if (in.exposure_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarinePortRater::rateDiscountByRoute(const ApacMarinePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_PORT.DISCOUNTBYROUTE", 1.00);
    if (in.exposure_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarinePortRater::rateBrokerage(const ApacMarinePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_PORT.BROKERAGE", 1.00);
    if (in.exposure_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarinePortRater::rateSurchargeByClass(const ApacMarinePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_PORT.SURCHARGEBYCLASS", 1.00);
    if (in.exposure_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarinePortRater::rateDiscountForTerm(const ApacMarinePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_PORT.DISCOUNTFORTERM", 1.00);
    if (in.exposure_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarinePortRater::rateExcessByRoute(const ApacMarinePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_PORT.EXCESSBYROUTE", 0.95);
    if (in.exposure_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarinePortRater::rateExcessForTerm(const ApacMarinePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_PORT.EXCESSFORTERM", 1.10);
    if (in.exposure_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
