// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_fleet_retrocession_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfFleetRetrocessionRater::GulfFleetRetrocessionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf fleet retrocession");
    }
}

double GulfFleetRetrocessionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfFleetRetrocessionRater::baseRate(const GulfFleetRetrocessionInput& in) const {
    const double rate = lookup("GULF_FLEET_RETROCESSION.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> GulfFleetRetrocessionRater::validate(const GulfFleetRetrocessionInput& in) const {
    std::vector<std::string> problems;
    if (in.retrocession_no.empty()) problems.emplace_back("retrocession no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    return problems;
}

double GulfFleetRetrocessionRater::rateExcess(const GulfFleetRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_RETROCESSION.EXCESS", 0.95);
    if (in.sum_insured > 1000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfFleetRetrocessionRater::rateDiscountForPeril(const GulfFleetRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_RETROCESSION.DISCOUNTFORPERIL", 1.10);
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

double GulfFleetRetrocessionRater::rateCommissionByClass(const GulfFleetRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_RETROCESSION.COMMISSIONBYCLASS", 1.00);
    if (in.line_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfFleetRetrocessionRater::rateLoading(const GulfFleetRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_RETROCESSION.LOADING", 1.10);
    if (in.line_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfFleetRetrocessionRater::rateCommissionByRoute(const GulfFleetRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_RETROCESSION.COMMISSIONBYROUTE", 1.00);
    if (in.priority > 50000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfFleetRetrocessionRater::rateDiscount(const GulfFleetRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_RETROCESSION.DISCOUNT", 1.00);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfFleetRetrocessionRater::rateLoadingByAge(const GulfFleetRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_RETROCESSION.LOADINGBYAGE", 0.85);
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

double GulfFleetRetrocessionRater::rateBrokerageByAge(const GulfFleetRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_RETROCESSION.BROKERAGEBYAGE", 1.25);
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

double GulfFleetRetrocessionRater::rateCommission(const GulfFleetRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_RETROCESSION.COMMISSION", 1.25);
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

double GulfFleetRetrocessionRater::rateReserveForPeril(const GulfFleetRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_RETROCESSION.RESERVEFORPERIL", 1.10);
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

double GulfFleetRetrocessionRater::rateDiscountByAge(const GulfFleetRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_RETROCESSION.DISCOUNTBYAGE", 0.85);
    if (in.line_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfFleetRetrocessionRater::rateDiscountByRoute(const GulfFleetRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_RETROCESSION.DISCOUNTBYROUTE", 0.85);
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

double GulfFleetRetrocessionRater::rateReserve(const GulfFleetRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_RETROCESSION.RESERVE", 1.10);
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

}  // namespace qnm::pricing
