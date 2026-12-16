// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_broker_reserve_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaBrokerReserveRater::EmeaBrokerReserveRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea broker reserve");
    }
}

double EmeaBrokerReserveRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaBrokerReserveRater::baseRate(const EmeaBrokerReserveInput& in) const {
    const double rate = lookup("EMEA_BROKER_RESERVE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> EmeaBrokerReserveRater::validate(const EmeaBrokerReserveInput& in) const {
    std::vector<std::string> problems;
    if (in.reserve_no.empty()) problems.emplace_back("reserve no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    return problems;
}

double EmeaBrokerReserveRater::rateCommissionForTerm(const EmeaBrokerReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_RESERVE.COMMISSIONFORTERM", 0.85);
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

double EmeaBrokerReserveRater::rateExcessByClass(const EmeaBrokerReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_RESERVE.EXCESSBYCLASS", 0.95);
    if (in.priority > 50000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerReserveRater::rateDiscountForTerm(const EmeaBrokerReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_RESERVE.DISCOUNTFORTERM", 1.10);
    if (in.priority > 50000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerReserveRater::rateDiscountForPeril(const EmeaBrokerReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_RESERVE.DISCOUNTFORPERIL", 1.10);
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

double EmeaBrokerReserveRater::rateBrokerageByAge(const EmeaBrokerReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_RESERVE.BROKERAGEBYAGE", 0.95);
    if (in.container_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerReserveRater::rateExcessForPeril(const EmeaBrokerReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_RESERVE.EXCESSFORPERIL", 1.10);
    if (in.priority > 25000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerReserveRater::rateCommission(const EmeaBrokerReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_RESERVE.COMMISSION", 0.85);
    if (in.container_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerReserveRater::rateSurchargeByRoute(const EmeaBrokerReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_RESERVE.SURCHARGEBYROUTE", 0.95);
    if (in.container_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerReserveRater::rateSurchargeByAge(const EmeaBrokerReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_RESERVE.SURCHARGEBYAGE", 1.00);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerReserveRater::rateLevyForPeril(const EmeaBrokerReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_RESERVE.LEVYFORPERIL", 1.00);
    if (in.container_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerReserveRater::rateReserveForPeril(const EmeaBrokerReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_RESERVE.RESERVEFORPERIL", 1.10);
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

double EmeaBrokerReserveRater::rateCommissionByAge(const EmeaBrokerReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_RESERVE.COMMISSIONBYAGE", 1.10);
    if (in.tax_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerReserveRater::rateLevyForTerm(const EmeaBrokerReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_RESERVE.LEVYFORTERM", 1.10);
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

}  // namespace qnm::pricing
