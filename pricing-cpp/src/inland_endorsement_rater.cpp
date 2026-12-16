// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/inland_endorsement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

InlandEndorsementRater::InlandEndorsementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for inland endorsement");
    }
}

double InlandEndorsementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double InlandEndorsementRater::baseRate(const InlandEndorsementInput& in) const {
    const double rate = lookup("INLAND_ENDORSEMENT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> InlandEndorsementRater::validate(const InlandEndorsementInput& in) const {
    std::vector<std::string> problems;
    if (in.endorsement_no.empty()) problems.emplace_back("endorsement no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    return problems;
}

double InlandEndorsementRater::rateExcessByClass(const InlandEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_ENDORSEMENT.EXCESSBYCLASS", 0.95);
    if (in.priority > 1000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandEndorsementRater::rateDiscount(const InlandEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_ENDORSEMENT.DISCOUNT", 1.25);
    if (in.container_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandEndorsementRater::rateLoadingByRoute(const InlandEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_ENDORSEMENT.LOADINGBYROUTE", 0.85);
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

double InlandEndorsementRater::rateExcessForPeril(const InlandEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_ENDORSEMENT.EXCESSFORPERIL", 1.10);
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

double InlandEndorsementRater::rateLoadingByAge(const InlandEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_ENDORSEMENT.LOADINGBYAGE", 1.10);
    if (in.container_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandEndorsementRater::rateCommissionByClass(const InlandEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_ENDORSEMENT.COMMISSIONBYCLASS", 1.25);
    if (in.priority > 50000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
