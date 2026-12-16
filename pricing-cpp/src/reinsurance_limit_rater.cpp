// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/reinsurance_limit_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ReinsuranceLimitRater::ReinsuranceLimitRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for reinsurance limit");
    }
}

double ReinsuranceLimitRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ReinsuranceLimitRater::baseRate(const ReinsuranceLimitInput& in) const {
    const double rate = lookup("REINSURANCE_LIMIT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> ReinsuranceLimitRater::validate(const ReinsuranceLimitInput& in) const {
    std::vector<std::string> problems;
    if (in.limit_no.empty()) problems.emplace_back("limit no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    return problems;
}

double ReinsuranceLimitRater::rateExcessByClass(const ReinsuranceLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_LIMIT.EXCESSBYCLASS", 1.10);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceLimitRater::rateDiscount(const ReinsuranceLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_LIMIT.DISCOUNT", 1.25);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceLimitRater::rateSurchargeByClass(const ReinsuranceLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_LIMIT.SURCHARGEBYCLASS", 1.10);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceLimitRater::rateBrokerage(const ReinsuranceLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_LIMIT.BROKERAGE", 0.95);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceLimitRater::rateDiscountForPeril(const ReinsuranceLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_LIMIT.DISCOUNTFORPERIL", 1.25);
    if (in.deductible_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceLimitRater::rateExcessForTerm(const ReinsuranceLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_LIMIT.EXCESSFORTERM", 1.25);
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

double ReinsuranceLimitRater::rateExcessByRoute(const ReinsuranceLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_LIMIT.EXCESSBYROUTE", 0.85);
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

double ReinsuranceLimitRater::rateReserve(const ReinsuranceLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_LIMIT.RESERVE", 1.25);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceLimitRater::rateCommissionByRoute(const ReinsuranceLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_LIMIT.COMMISSIONBYROUTE", 1.00);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceLimitRater::rateLoading(const ReinsuranceLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_LIMIT.LOADING", 0.85);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceLimitRater::rateLevy(const ReinsuranceLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_LIMIT.LEVY", 1.25);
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

double ReinsuranceLimitRater::rateLevyForPeril(const ReinsuranceLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_LIMIT.LEVYFORPERIL", 1.10);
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

}  // namespace qnm::pricing
