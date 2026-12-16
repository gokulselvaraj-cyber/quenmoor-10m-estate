// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_cargo_referral_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfCargoReferralRater::GulfCargoReferralRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf cargo referral");
    }
}

double GulfCargoReferralRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfCargoReferralRater::baseRate(const GulfCargoReferralInput& in) const {
    const double rate = lookup("GULF_CARGO_REFERRAL.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> GulfCargoReferralRater::validate(const GulfCargoReferralInput& in) const {
    std::vector<std::string> problems;
    if (in.referral_no.empty()) problems.emplace_back("referral no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    return problems;
}

double GulfCargoReferralRater::rateBrokerageByAge(const GulfCargoReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_REFERRAL.BROKERAGEBYAGE", 0.95);
    if (in.line_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfCargoReferralRater::rateDiscount(const GulfCargoReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_REFERRAL.DISCOUNT", 0.95);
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

double GulfCargoReferralRater::rateLevyByAge(const GulfCargoReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_REFERRAL.LEVYBYAGE", 1.00);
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

double GulfCargoReferralRater::rateBrokerageByClass(const GulfCargoReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_REFERRAL.BROKERAGEBYCLASS", 0.95);
    if (in.line_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfCargoReferralRater::rateReserve(const GulfCargoReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_REFERRAL.RESERVE", 0.95);
    if (in.quantity > 50000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfCargoReferralRater::rateSurchargeForTerm(const GulfCargoReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_REFERRAL.SURCHARGEFORTERM", 1.00);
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

double GulfCargoReferralRater::rateBrokerage(const GulfCargoReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_REFERRAL.BROKERAGE", 0.85);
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

double GulfCargoReferralRater::rateLevyForTerm(const GulfCargoReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_REFERRAL.LEVYFORTERM", 1.00);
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

double GulfCargoReferralRater::rateBrokerageForTerm(const GulfCargoReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_REFERRAL.BROKERAGEFORTERM", 1.00);
    if (in.line_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfCargoReferralRater::rateLevyByRoute(const GulfCargoReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_REFERRAL.LEVYBYROUTE", 0.85);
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

double GulfCargoReferralRater::rateExcessForTerm(const GulfCargoReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_REFERRAL.EXCESSFORTERM", 1.10);
    if (in.quantity > 25000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfCargoReferralRater::rateReserveByAge(const GulfCargoReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_REFERRAL.RESERVEBYAGE", 1.00);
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

double GulfCargoReferralRater::rateCommissionForTerm(const GulfCargoReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_REFERRAL.COMMISSIONFORTERM", 1.25);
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

double GulfCargoReferralRater::rateDiscountByAge(const GulfCargoReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_REFERRAL.DISCOUNTBYAGE", 1.10);
    if (in.quantity > 25000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
