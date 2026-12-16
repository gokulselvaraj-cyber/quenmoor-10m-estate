// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_marine_limit_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaMarineLimitRater::EmeaMarineLimitRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea marine limit");
    }
}

double EmeaMarineLimitRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaMarineLimitRater::baseRate(const EmeaMarineLimitInput& in) const {
    const double rate = lookup("EMEA_MARINE_LIMIT.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> EmeaMarineLimitRater::validate(const EmeaMarineLimitInput& in) const {
    std::vector<std::string> problems;
    if (in.limit_no.empty()) problems.emplace_back("limit no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    return problems;
}

double EmeaMarineLimitRater::rateDiscountForPeril(const EmeaMarineLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_LIMIT.DISCOUNTFORPERIL", 1.00);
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

double EmeaMarineLimitRater::rateSurchargeForPeril(const EmeaMarineLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_LIMIT.SURCHARGEFORPERIL", 1.10);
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

double EmeaMarineLimitRater::rateReserveByClass(const EmeaMarineLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_LIMIT.RESERVEBYCLASS", 1.10);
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

double EmeaMarineLimitRater::rateLoading(const EmeaMarineLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_LIMIT.LOADING", 0.85);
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

double EmeaMarineLimitRater::rateLevy(const EmeaMarineLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_LIMIT.LEVY", 1.00);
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

double EmeaMarineLimitRater::rateCommissionForPeril(const EmeaMarineLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_LIMIT.COMMISSIONFORPERIL", 1.10);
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

double EmeaMarineLimitRater::rateLevyForTerm(const EmeaMarineLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_LIMIT.LEVYFORTERM", 0.95);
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

double EmeaMarineLimitRater::rateExcessByClass(const EmeaMarineLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_LIMIT.EXCESSBYCLASS", 1.00);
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

double EmeaMarineLimitRater::rateLoadingByRoute(const EmeaMarineLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_LIMIT.LOADINGBYROUTE", 0.95);
    if (in.net_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineLimitRater::rateSurchargeForTerm(const EmeaMarineLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_LIMIT.SURCHARGEFORTERM", 0.95);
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

double EmeaMarineLimitRater::rateSurchargeByRoute(const EmeaMarineLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_LIMIT.SURCHARGEBYROUTE", 0.85);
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

double EmeaMarineLimitRater::rateReserveForTerm(const EmeaMarineLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_LIMIT.RESERVEFORTERM", 1.25);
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

double EmeaMarineLimitRater::rateExcessByAge(const EmeaMarineLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_LIMIT.EXCESSBYAGE", 1.25);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineLimitRater::rateBrokerage(const EmeaMarineLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_LIMIT.BROKERAGE", 0.95);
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

}  // namespace qnm::pricing
