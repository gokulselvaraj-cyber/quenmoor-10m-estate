// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_broker_binder_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaBrokerBinderRater::EmeaBrokerBinderRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea broker binder");
    }
}

double EmeaBrokerBinderRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaBrokerBinderRater::baseRate(const EmeaBrokerBinderInput& in) const {
    const double rate = lookup("EMEA_BROKER_BINDER.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> EmeaBrokerBinderRater::validate(const EmeaBrokerBinderInput& in) const {
    std::vector<std::string> problems;
    if (in.binder_no.empty()) problems.emplace_back("binder no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    return problems;
}

double EmeaBrokerBinderRater::rateExcessForTerm(const EmeaBrokerBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_BINDER.EXCESSFORTERM", 0.85);
    if (in.net_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerBinderRater::rateExcessByClass(const EmeaBrokerBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_BINDER.EXCESSBYCLASS", 1.25);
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

double EmeaBrokerBinderRater::rateLevyForTerm(const EmeaBrokerBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_BINDER.LEVYFORTERM", 0.85);
    if (in.net_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerBinderRater::rateCommissionByAge(const EmeaBrokerBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_BINDER.COMMISSIONBYAGE", 1.00);
    if (in.net_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerBinderRater::rateReserveForTerm(const EmeaBrokerBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_BINDER.RESERVEFORTERM", 1.10);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerBinderRater::rateDiscountByRoute(const EmeaBrokerBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_BINDER.DISCOUNTBYROUTE", 0.85);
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

double EmeaBrokerBinderRater::rateBrokerageByRoute(const EmeaBrokerBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_BINDER.BROKERAGEBYROUTE", 0.85);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerBinderRater::rateExcessForPeril(const EmeaBrokerBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_BINDER.EXCESSFORPERIL", 1.00);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerBinderRater::rateSurchargeByRoute(const EmeaBrokerBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_BINDER.SURCHARGEBYROUTE", 0.95);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerBinderRater::rateReserveByAge(const EmeaBrokerBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_BINDER.RESERVEBYAGE", 1.25);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerBinderRater::rateLoadingByClass(const EmeaBrokerBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_BINDER.LOADINGBYCLASS", 1.00);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
