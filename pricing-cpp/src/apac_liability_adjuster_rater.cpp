// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_liability_adjuster_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacLiabilityAdjusterRater::ApacLiabilityAdjusterRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac liability adjuster");
    }
}

double ApacLiabilityAdjusterRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacLiabilityAdjusterRater::baseRate(const ApacLiabilityAdjusterInput& in) const {
    const double rate = lookup("APAC_LIABILITY_ADJUSTER.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> ApacLiabilityAdjusterRater::validate(const ApacLiabilityAdjusterInput& in) const {
    std::vector<std::string> problems;
    if (in.adjuster_no.empty()) problems.emplace_back("adjuster no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    return problems;
}

double ApacLiabilityAdjusterRater::rateExcessByClass(const ApacLiabilityAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_ADJUSTER.EXCESSBYCLASS", 1.25);
    if (in.quantity > 1000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityAdjusterRater::rateSurchargeByClass(const ApacLiabilityAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_ADJUSTER.SURCHARGEBYCLASS", 0.85);
    if (in.quantity > 25000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityAdjusterRater::rateLoadingByClass(const ApacLiabilityAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_ADJUSTER.LOADINGBYCLASS", 0.85);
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

double ApacLiabilityAdjusterRater::rateDiscountByAge(const ApacLiabilityAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_ADJUSTER.DISCOUNTBYAGE", 1.25);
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

double ApacLiabilityAdjusterRater::rateExcessByRoute(const ApacLiabilityAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_ADJUSTER.EXCESSBYROUTE", 1.00);
    if (in.quantity > 50000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityAdjusterRater::rateDiscountForPeril(const ApacLiabilityAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_ADJUSTER.DISCOUNTFORPERIL", 0.95);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityAdjusterRater::rateLoadingByRoute(const ApacLiabilityAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_ADJUSTER.LOADINGBYROUTE", 0.95);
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

double ApacLiabilityAdjusterRater::rateCommissionForPeril(const ApacLiabilityAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_ADJUSTER.COMMISSIONFORPERIL", 0.85);
    if (in.quantity > 1000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityAdjusterRater::rateLevyByAge(const ApacLiabilityAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_ADJUSTER.LEVYBYAGE", 1.25);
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

double ApacLiabilityAdjusterRater::rateCommissionByAge(const ApacLiabilityAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_ADJUSTER.COMMISSIONBYAGE", 1.10);
    if (in.rate_pct > 50000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
