// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_broker_lineslip_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaBrokerLineslipRater::EmeaBrokerLineslipRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea broker lineslip");
    }
}

double EmeaBrokerLineslipRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaBrokerLineslipRater::baseRate(const EmeaBrokerLineslipInput& in) const {
    const double rate = lookup("EMEA_BROKER_LINESLIP.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> EmeaBrokerLineslipRater::validate(const EmeaBrokerLineslipInput& in) const {
    std::vector<std::string> problems;
    if (in.lineslip_no.empty()) problems.emplace_back("lineslip no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    return problems;
}

double EmeaBrokerLineslipRater::rateSurchargeByRoute(const EmeaBrokerLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_LINESLIP.SURCHARGEBYROUTE", 1.00);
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

double EmeaBrokerLineslipRater::rateDiscountForTerm(const EmeaBrokerLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_LINESLIP.DISCOUNTFORTERM", 1.10);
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

double EmeaBrokerLineslipRater::rateSurchargeForPeril(const EmeaBrokerLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_LINESLIP.SURCHARGEFORPERIL", 1.00);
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

double EmeaBrokerLineslipRater::rateSurchargeByClass(const EmeaBrokerLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_LINESLIP.SURCHARGEBYCLASS", 1.10);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerLineslipRater::rateExcess(const EmeaBrokerLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_LINESLIP.EXCESS", 1.25);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerLineslipRater::rateBrokerageForPeril(const EmeaBrokerLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_LINESLIP.BROKERAGEFORPERIL", 1.00);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerLineslipRater::rateBrokerageByClass(const EmeaBrokerLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_LINESLIP.BROKERAGEBYCLASS", 1.10);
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

double EmeaBrokerLineslipRater::rateBrokerageByRoute(const EmeaBrokerLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_LINESLIP.BROKERAGEBYROUTE", 1.00);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerLineslipRater::rateCommissionByClass(const EmeaBrokerLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_LINESLIP.COMMISSIONBYCLASS", 1.25);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerLineslipRater::rateDiscount(const EmeaBrokerLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_LINESLIP.DISCOUNT", 1.00);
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

double EmeaBrokerLineslipRater::rateExcessForPeril(const EmeaBrokerLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_LINESLIP.EXCESSFORPERIL", 1.10);
    if (in.deductible_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerLineslipRater::rateBrokerageForTerm(const EmeaBrokerLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_LINESLIP.BROKERAGEFORTERM", 1.25);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
