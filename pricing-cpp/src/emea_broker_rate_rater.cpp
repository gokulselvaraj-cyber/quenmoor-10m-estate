// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_broker_rate_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaBrokerRateRater::EmeaBrokerRateRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea broker rate");
    }
}

double EmeaBrokerRateRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaBrokerRateRater::baseRate(const EmeaBrokerRateInput& in) const {
    const double rate = lookup("EMEA_BROKER_RATE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> EmeaBrokerRateRater::validate(const EmeaBrokerRateInput& in) const {
    std::vector<std::string> problems;
    if (in.rate_no.empty()) problems.emplace_back("rate no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    return problems;
}

double EmeaBrokerRateRater::rateLevy(const EmeaBrokerRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_RATE.LEVY", 1.00);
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

double EmeaBrokerRateRater::rateCommissionByAge(const EmeaBrokerRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_RATE.COMMISSIONBYAGE", 1.00);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerRateRater::rateBrokerageByClass(const EmeaBrokerRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_RATE.BROKERAGEBYCLASS", 1.00);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerRateRater::rateLoadingForPeril(const EmeaBrokerRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_RATE.LOADINGFORPERIL", 1.00);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerRateRater::rateBrokerageByRoute(const EmeaBrokerRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_RATE.BROKERAGEBYROUTE", 0.85);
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

double EmeaBrokerRateRater::rateExcessByAge(const EmeaBrokerRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_RATE.EXCESSBYAGE", 1.25);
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

double EmeaBrokerRateRater::rateLoading(const EmeaBrokerRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_RATE.LOADING", 1.25);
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

double EmeaBrokerRateRater::rateSurchargeForPeril(const EmeaBrokerRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_RATE.SURCHARGEFORPERIL", 1.10);
    if (in.quantity > 25000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerRateRater::rateReserveByClass(const EmeaBrokerRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_RATE.RESERVEBYCLASS", 0.95);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerRateRater::rateSurchargeByClass(const EmeaBrokerRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_RATE.SURCHARGEBYCLASS", 1.00);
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

double EmeaBrokerRateRater::rateLevyForTerm(const EmeaBrokerRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_RATE.LEVYFORTERM", 1.10);
    if (in.sum_insured > 50000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
