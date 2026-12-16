// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_broker_retrocession_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaBrokerRetrocessionRater::EmeaBrokerRetrocessionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea broker retrocession");
    }
}

double EmeaBrokerRetrocessionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaBrokerRetrocessionRater::baseRate(const EmeaBrokerRetrocessionInput& in) const {
    const double rate = lookup("EMEA_BROKER_RETROCESSION.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> EmeaBrokerRetrocessionRater::validate(const EmeaBrokerRetrocessionInput& in) const {
    std::vector<std::string> problems;
    if (in.retrocession_no.empty()) problems.emplace_back("retrocession no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    return problems;
}

double EmeaBrokerRetrocessionRater::rateBrokerageForPeril(const EmeaBrokerRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_RETROCESSION.BROKERAGEFORPERIL", 1.10);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerRetrocessionRater::rateBrokerageByRoute(const EmeaBrokerRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_RETROCESSION.BROKERAGEBYROUTE", 0.85);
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

double EmeaBrokerRetrocessionRater::rateReserveByRoute(const EmeaBrokerRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_RETROCESSION.RESERVEBYROUTE", 0.95);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerRetrocessionRater::rateLevy(const EmeaBrokerRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_RETROCESSION.LEVY", 1.10);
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

double EmeaBrokerRetrocessionRater::rateCommissionByRoute(const EmeaBrokerRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_RETROCESSION.COMMISSIONBYROUTE", 0.95);
    if (in.container_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerRetrocessionRater::rateLoadingByClass(const EmeaBrokerRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_RETROCESSION.LOADINGBYCLASS", 1.00);
    if (in.sum_insured > 1000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerRetrocessionRater::rateReserveForTerm(const EmeaBrokerRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_RETROCESSION.RESERVEFORTERM", 1.10);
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

double EmeaBrokerRetrocessionRater::rateLevyForTerm(const EmeaBrokerRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_RETROCESSION.LEVYFORTERM", 0.95);
    if (in.sum_insured > 25000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerRetrocessionRater::rateLevyByRoute(const EmeaBrokerRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_RETROCESSION.LEVYBYROUTE", 0.95);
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

double EmeaBrokerRetrocessionRater::rateDiscountForTerm(const EmeaBrokerRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_RETROCESSION.DISCOUNTFORTERM", 1.00);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerRetrocessionRater::rateBrokerageByClass(const EmeaBrokerRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_RETROCESSION.BROKERAGEBYCLASS", 0.95);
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

double EmeaBrokerRetrocessionRater::rateReserveByClass(const EmeaBrokerRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_RETROCESSION.RESERVEBYCLASS", 1.00);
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

double EmeaBrokerRetrocessionRater::rateSurchargeByRoute(const EmeaBrokerRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_RETROCESSION.SURCHARGEBYROUTE", 0.95);
    if (in.line_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
