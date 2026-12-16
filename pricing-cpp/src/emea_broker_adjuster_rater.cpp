// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_broker_adjuster_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaBrokerAdjusterRater::EmeaBrokerAdjusterRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea broker adjuster");
    }
}

double EmeaBrokerAdjusterRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaBrokerAdjusterRater::baseRate(const EmeaBrokerAdjusterInput& in) const {
    const double rate = lookup("EMEA_BROKER_ADJUSTER.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> EmeaBrokerAdjusterRater::validate(const EmeaBrokerAdjusterInput& in) const {
    std::vector<std::string> problems;
    if (in.adjuster_no.empty()) problems.emplace_back("adjuster no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    return problems;
}

double EmeaBrokerAdjusterRater::rateDiscountByAge(const EmeaBrokerAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_ADJUSTER.DISCOUNTBYAGE", 1.00);
    if (in.priority > 1000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerAdjusterRater::rateCommissionForTerm(const EmeaBrokerAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_ADJUSTER.COMMISSIONFORTERM", 1.00);
    if (in.priority > 1000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerAdjusterRater::rateReserveForPeril(const EmeaBrokerAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_ADJUSTER.RESERVEFORPERIL", 1.10);
    if (in.net_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerAdjusterRater::rateCommission(const EmeaBrokerAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_ADJUSTER.COMMISSION", 1.25);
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

double EmeaBrokerAdjusterRater::rateReserveByRoute(const EmeaBrokerAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_ADJUSTER.RESERVEBYROUTE", 1.25);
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

double EmeaBrokerAdjusterRater::rateLevyForPeril(const EmeaBrokerAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_ADJUSTER.LEVYFORPERIL", 1.10);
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

double EmeaBrokerAdjusterRater::rateBrokerageForTerm(const EmeaBrokerAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_ADJUSTER.BROKERAGEFORTERM", 1.00);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerAdjusterRater::rateExcessByRoute(const EmeaBrokerAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_ADJUSTER.EXCESSBYROUTE", 1.10);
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

double EmeaBrokerAdjusterRater::rateSurchargeByClass(const EmeaBrokerAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_ADJUSTER.SURCHARGEBYCLASS", 1.25);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerAdjusterRater::rateDiscountForTerm(const EmeaBrokerAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_ADJUSTER.DISCOUNTFORTERM", 0.95);
    if (in.priority > 1000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
