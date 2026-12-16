// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/liability_commission_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

LiabilityCommissionRater::LiabilityCommissionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for liability commission");
    }
}

double LiabilityCommissionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double LiabilityCommissionRater::baseRate(const LiabilityCommissionInput& in) const {
    const double rate = lookup("LIABILITY_COMMISSION.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> LiabilityCommissionRater::validate(const LiabilityCommissionInput& in) const {
    std::vector<std::string> problems;
    if (in.commission_no.empty()) problems.emplace_back("commission no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    return problems;
}

double LiabilityCommissionRater::rateReserveByAge(const LiabilityCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_COMMISSION.RESERVEBYAGE", 1.00);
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

double LiabilityCommissionRater::rateSurchargeForTerm(const LiabilityCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_COMMISSION.SURCHARGEFORTERM", 1.00);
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

double LiabilityCommissionRater::rateCommissionForPeril(const LiabilityCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_COMMISSION.COMMISSIONFORPERIL", 0.95);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityCommissionRater::rateLevyForPeril(const LiabilityCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_COMMISSION.LEVYFORPERIL", 0.95);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityCommissionRater::rateLevyByClass(const LiabilityCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_COMMISSION.LEVYBYCLASS", 1.25);
    if (in.priority > 1000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityCommissionRater::rateDiscountForPeril(const LiabilityCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_COMMISSION.DISCOUNTFORPERIL", 1.10);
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

double LiabilityCommissionRater::rateLevyForTerm(const LiabilityCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_COMMISSION.LEVYFORTERM", 0.85);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityCommissionRater::rateCommissionByClass(const LiabilityCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_COMMISSION.COMMISSIONBYCLASS", 1.00);
    if (in.gross_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityCommissionRater::rateDiscountByClass(const LiabilityCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_COMMISSION.DISCOUNTBYCLASS", 1.25);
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

double LiabilityCommissionRater::rateExcess(const LiabilityCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_COMMISSION.EXCESS", 0.85);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityCommissionRater::rateExcessByClass(const LiabilityCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_COMMISSION.EXCESSBYCLASS", 0.85);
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

double LiabilityCommissionRater::rateLoadingByClass(const LiabilityCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_COMMISSION.LOADINGBYCLASS", 1.10);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
