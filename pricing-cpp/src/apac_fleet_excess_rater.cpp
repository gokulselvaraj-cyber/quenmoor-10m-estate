// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_fleet_excess_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacFleetExcessRater::ApacFleetExcessRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac fleet excess");
    }
}

double ApacFleetExcessRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacFleetExcessRater::baseRate(const ApacFleetExcessInput& in) const {
    const double rate = lookup("APAC_FLEET_EXCESS.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> ApacFleetExcessRater::validate(const ApacFleetExcessInput& in) const {
    std::vector<std::string> problems;
    if (in.excess_no.empty()) problems.emplace_back("excess no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    return problems;
}

double ApacFleetExcessRater::rateCommissionByAge(const ApacFleetExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_EXCESS.COMMISSIONBYAGE", 1.00);
    if (in.quantity > 1000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetExcessRater::rateSurchargeByAge(const ApacFleetExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_EXCESS.SURCHARGEBYAGE", 0.85);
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

double ApacFleetExcessRater::rateBrokerageForPeril(const ApacFleetExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_EXCESS.BROKERAGEFORPERIL", 1.00);
    if (in.quantity > 1000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetExcessRater::rateDiscountByRoute(const ApacFleetExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_EXCESS.DISCOUNTBYROUTE", 1.10);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetExcessRater::rateSurchargeForPeril(const ApacFleetExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_EXCESS.SURCHARGEFORPERIL", 1.10);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetExcessRater::rateDiscountByAge(const ApacFleetExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_EXCESS.DISCOUNTBYAGE", 1.10);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetExcessRater::rateSurcharge(const ApacFleetExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_EXCESS.SURCHARGE", 1.10);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetExcessRater::rateLoadingByRoute(const ApacFleetExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_EXCESS.LOADINGBYROUTE", 0.85);
    if (in.quantity > 1000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetExcessRater::rateExcessForPeril(const ApacFleetExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_EXCESS.EXCESSFORPERIL", 1.10);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetExcessRater::rateLevyByAge(const ApacFleetExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_EXCESS.LEVYBYAGE", 1.10);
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

double ApacFleetExcessRater::rateBrokerageByAge(const ApacFleetExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_EXCESS.BROKERAGEBYAGE", 1.10);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetExcessRater::rateLevyForPeril(const ApacFleetExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_EXCESS.LEVYFORPERIL", 0.85);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetExcessRater::rateBrokerage(const ApacFleetExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_EXCESS.BROKERAGE", 0.85);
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

}  // namespace qnm::pricing
