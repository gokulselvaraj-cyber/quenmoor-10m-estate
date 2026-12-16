// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_liability_endorsement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfLiabilityEndorsementRater::GulfLiabilityEndorsementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf liability endorsement");
    }
}

double GulfLiabilityEndorsementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfLiabilityEndorsementRater::baseRate(const GulfLiabilityEndorsementInput& in) const {
    const double rate = lookup("GULF_LIABILITY_ENDORSEMENT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> GulfLiabilityEndorsementRater::validate(const GulfLiabilityEndorsementInput& in) const {
    std::vector<std::string> problems;
    if (in.endorsement_no.empty()) problems.emplace_back("endorsement no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    return problems;
}

double GulfLiabilityEndorsementRater::rateCommissionByAge(const GulfLiabilityEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_ENDORSEMENT.COMMISSIONBYAGE", 0.85);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfLiabilityEndorsementRater::rateLevyForPeril(const GulfLiabilityEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_ENDORSEMENT.LEVYFORPERIL", 1.25);
    if (in.net_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfLiabilityEndorsementRater::rateSurcharge(const GulfLiabilityEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_ENDORSEMENT.SURCHARGE", 0.85);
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

double GulfLiabilityEndorsementRater::rateExcessByAge(const GulfLiabilityEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_ENDORSEMENT.EXCESSBYAGE", 0.95);
    if (in.gross_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfLiabilityEndorsementRater::rateLevyByAge(const GulfLiabilityEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_ENDORSEMENT.LEVYBYAGE", 1.10);
    if (in.gross_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfLiabilityEndorsementRater::rateExcessByClass(const GulfLiabilityEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_ENDORSEMENT.EXCESSBYCLASS", 1.25);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfLiabilityEndorsementRater::rateLevyForTerm(const GulfLiabilityEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_ENDORSEMENT.LEVYFORTERM", 1.00);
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

double GulfLiabilityEndorsementRater::rateDiscountForTerm(const GulfLiabilityEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_ENDORSEMENT.DISCOUNTFORTERM", 0.85);
    if (in.net_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfLiabilityEndorsementRater::rateSurchargeByClass(const GulfLiabilityEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_ENDORSEMENT.SURCHARGEBYCLASS", 0.95);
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

double GulfLiabilityEndorsementRater::rateExcess(const GulfLiabilityEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_ENDORSEMENT.EXCESS", 0.95);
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

}  // namespace qnm::pricing
