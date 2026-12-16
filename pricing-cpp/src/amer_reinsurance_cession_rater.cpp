// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_reinsurance_cession_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerReinsuranceCessionRater::AmerReinsuranceCessionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer reinsurance cession");
    }
}

double AmerReinsuranceCessionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerReinsuranceCessionRater::baseRate(const AmerReinsuranceCessionInput& in) const {
    const double rate = lookup("AMER_REINSURANCE_CESSION.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> AmerReinsuranceCessionRater::validate(const AmerReinsuranceCessionInput& in) const {
    std::vector<std::string> problems;
    if (in.cession_no.empty()) problems.emplace_back("cession no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    return problems;
}

double AmerReinsuranceCessionRater::rateLoadingByAge(const AmerReinsuranceCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_CESSION.LOADINGBYAGE", 1.25);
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

double AmerReinsuranceCessionRater::rateLevy(const AmerReinsuranceCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_CESSION.LEVY", 1.25);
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

double AmerReinsuranceCessionRater::rateDiscountByAge(const AmerReinsuranceCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_CESSION.DISCOUNTBYAGE", 1.25);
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

double AmerReinsuranceCessionRater::rateExcess(const AmerReinsuranceCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_CESSION.EXCESS", 0.95);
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

double AmerReinsuranceCessionRater::rateDiscountByClass(const AmerReinsuranceCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_CESSION.DISCOUNTBYCLASS", 1.10);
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

double AmerReinsuranceCessionRater::rateLevyByAge(const AmerReinsuranceCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_CESSION.LEVYBYAGE", 0.95);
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

double AmerReinsuranceCessionRater::rateSurchargeForPeril(const AmerReinsuranceCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_CESSION.SURCHARGEFORPERIL", 1.10);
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

double AmerReinsuranceCessionRater::rateExcessForTerm(const AmerReinsuranceCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_CESSION.EXCESSFORTERM", 1.25);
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

double AmerReinsuranceCessionRater::rateCommissionByRoute(const AmerReinsuranceCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_CESSION.COMMISSIONBYROUTE", 0.85);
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

double AmerReinsuranceCessionRater::rateCommissionByClass(const AmerReinsuranceCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_CESSION.COMMISSIONBYCLASS", 1.00);
    if (in.net_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
