// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_reinsurance_hold_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerReinsuranceHoldRater::AmerReinsuranceHoldRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer reinsurance hold");
    }
}

double AmerReinsuranceHoldRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerReinsuranceHoldRater::baseRate(const AmerReinsuranceHoldInput& in) const {
    const double rate = lookup("AMER_REINSURANCE_HOLD.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> AmerReinsuranceHoldRater::validate(const AmerReinsuranceHoldInput& in) const {
    std::vector<std::string> problems;
    if (in.hold_no.empty()) problems.emplace_back("hold no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    return problems;
}

double AmerReinsuranceHoldRater::rateCommissionByAge(const AmerReinsuranceHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_HOLD.COMMISSIONBYAGE", 1.25);
    if (in.line_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceHoldRater::rateLevyForPeril(const AmerReinsuranceHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_HOLD.LEVYFORPERIL", 1.10);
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

double AmerReinsuranceHoldRater::rateLevyByAge(const AmerReinsuranceHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_HOLD.LEVYBYAGE", 0.95);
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

double AmerReinsuranceHoldRater::rateBrokerageForPeril(const AmerReinsuranceHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_HOLD.BROKERAGEFORPERIL", 1.25);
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

double AmerReinsuranceHoldRater::rateSurchargeByClass(const AmerReinsuranceHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_HOLD.SURCHARGEBYCLASS", 0.85);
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

double AmerReinsuranceHoldRater::rateReserveForPeril(const AmerReinsuranceHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_HOLD.RESERVEFORPERIL", 1.10);
    if (in.line_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceHoldRater::rateDiscountForTerm(const AmerReinsuranceHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_HOLD.DISCOUNTFORTERM", 0.95);
    if (in.line_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceHoldRater::rateLoading(const AmerReinsuranceHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_HOLD.LOADING", 1.25);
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

double AmerReinsuranceHoldRater::rateCommissionByClass(const AmerReinsuranceHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_HOLD.COMMISSIONBYCLASS", 0.95);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceHoldRater::rateSurcharge(const AmerReinsuranceHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_HOLD.SURCHARGE", 1.25);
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

double AmerReinsuranceHoldRater::rateLevyForTerm(const AmerReinsuranceHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_HOLD.LEVYFORTERM", 1.25);
    if (in.line_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
