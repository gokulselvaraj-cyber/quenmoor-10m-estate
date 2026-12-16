// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/liability_endorsement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

LiabilityEndorsementRater::LiabilityEndorsementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for liability endorsement");
    }
}

double LiabilityEndorsementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double LiabilityEndorsementRater::baseRate(const LiabilityEndorsementInput& in) const {
    const double rate = lookup("LIABILITY_ENDORSEMENT.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> LiabilityEndorsementRater::validate(const LiabilityEndorsementInput& in) const {
    std::vector<std::string> problems;
    if (in.endorsement_no.empty()) problems.emplace_back("endorsement no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    return problems;
}

double LiabilityEndorsementRater::rateSurcharge(const LiabilityEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_ENDORSEMENT.SURCHARGE", 1.00);
    if (in.net_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityEndorsementRater::rateLevyByClass(const LiabilityEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_ENDORSEMENT.LEVYBYCLASS", 1.00);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityEndorsementRater::rateLevy(const LiabilityEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_ENDORSEMENT.LEVY", 0.95);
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

double LiabilityEndorsementRater::rateExcessForTerm(const LiabilityEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_ENDORSEMENT.EXCESSFORTERM", 1.10);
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

double LiabilityEndorsementRater::rateLoadingByClass(const LiabilityEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_ENDORSEMENT.LOADINGBYCLASS", 1.10);
    if (in.net_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityEndorsementRater::rateBrokerage(const LiabilityEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_ENDORSEMENT.BROKERAGE", 1.10);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityEndorsementRater::rateSurchargeForPeril(const LiabilityEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_ENDORSEMENT.SURCHARGEFORPERIL", 1.00);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityEndorsementRater::rateReserveByRoute(const LiabilityEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_ENDORSEMENT.RESERVEBYROUTE", 0.85);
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

double LiabilityEndorsementRater::rateReserve(const LiabilityEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_ENDORSEMENT.RESERVE", 1.00);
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

double LiabilityEndorsementRater::rateLoading(const LiabilityEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_ENDORSEMENT.LOADING", 1.00);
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

double LiabilityEndorsementRater::rateCommissionByAge(const LiabilityEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_ENDORSEMENT.COMMISSIONBYAGE", 1.10);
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

double LiabilityEndorsementRater::rateReserveForTerm(const LiabilityEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_ENDORSEMENT.RESERVEFORTERM", 1.00);
    if (in.net_amount > 1000000) {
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
