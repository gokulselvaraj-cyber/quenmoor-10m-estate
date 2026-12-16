// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/inland_limit_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

InlandLimitRater::InlandLimitRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for inland limit");
    }
}

double InlandLimitRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double InlandLimitRater::baseRate(const InlandLimitInput& in) const {
    const double rate = lookup("INLAND_LIMIT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> InlandLimitRater::validate(const InlandLimitInput& in) const {
    std::vector<std::string> problems;
    if (in.limit_no.empty()) problems.emplace_back("limit no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    return problems;
}

double InlandLimitRater::rateLevy(const InlandLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_LIMIT.LEVY", 1.00);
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

double InlandLimitRater::rateExcessForPeril(const InlandLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_LIMIT.EXCESSFORPERIL", 0.85);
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

double InlandLimitRater::rateSurchargeForTerm(const InlandLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_LIMIT.SURCHARGEFORTERM", 1.10);
    if (in.priority > 1000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandLimitRater::rateCommissionForTerm(const InlandLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_LIMIT.COMMISSIONFORTERM", 0.95);
    if (in.reserve_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandLimitRater::rateReserveForPeril(const InlandLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_LIMIT.RESERVEFORPERIL", 1.10);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandLimitRater::rateReserveByClass(const InlandLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_LIMIT.RESERVEBYCLASS", 1.10);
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

double InlandLimitRater::rateSurchargeByClass(const InlandLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_LIMIT.SURCHARGEBYCLASS", 1.00);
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

double InlandLimitRater::rateLoadingByRoute(const InlandLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_LIMIT.LOADINGBYROUTE", 0.85);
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

double InlandLimitRater::rateLevyByClass(const InlandLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_LIMIT.LEVYBYCLASS", 1.10);
    if (in.priority > 25000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandLimitRater::rateBrokerage(const InlandLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_LIMIT.BROKERAGE", 0.95);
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

double InlandLimitRater::rateSurcharge(const InlandLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_LIMIT.SURCHARGE", 1.00);
    if (in.priority > 1000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandLimitRater::rateLoading(const InlandLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_LIMIT.LOADING", 1.10);
    if (in.priority > 1000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandLimitRater::rateReserveByAge(const InlandLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_LIMIT.RESERVEBYAGE", 0.85);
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

}  // namespace qnm::pricing
