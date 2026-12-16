// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/liability_treaty_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

LiabilityTreatyRater::LiabilityTreatyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for liability treaty");
    }
}

double LiabilityTreatyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double LiabilityTreatyRater::baseRate(const LiabilityTreatyInput& in) const {
    const double rate = lookup("LIABILITY_TREATY.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> LiabilityTreatyRater::validate(const LiabilityTreatyInput& in) const {
    std::vector<std::string> problems;
    if (in.treaty_no.empty()) problems.emplace_back("treaty no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    return problems;
}

double LiabilityTreatyRater::rateLoadingByRoute(const LiabilityTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_TREATY.LOADINGBYROUTE", 0.95);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityTreatyRater::rateLevyForPeril(const LiabilityTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_TREATY.LEVYFORPERIL", 0.95);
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

double LiabilityTreatyRater::rateCommissionForTerm(const LiabilityTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_TREATY.COMMISSIONFORTERM", 1.00);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityTreatyRater::rateDiscountByAge(const LiabilityTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_TREATY.DISCOUNTBYAGE", 1.25);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityTreatyRater::rateLoadingForPeril(const LiabilityTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_TREATY.LOADINGFORPERIL", 1.25);
    if (in.sum_insured > 50000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityTreatyRater::rateDiscountByClass(const LiabilityTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_TREATY.DISCOUNTBYCLASS", 0.85);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityTreatyRater::rateExcessByClass(const LiabilityTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_TREATY.EXCESSBYCLASS", 0.95);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityTreatyRater::rateCommission(const LiabilityTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_TREATY.COMMISSION", 0.85);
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

double LiabilityTreatyRater::rateDiscountForTerm(const LiabilityTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_TREATY.DISCOUNTFORTERM", 1.00);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityTreatyRater::rateSurchargeForPeril(const LiabilityTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_TREATY.SURCHARGEFORPERIL", 1.10);
    if (in.rate_pct > 1000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityTreatyRater::rateReserveForTerm(const LiabilityTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_TREATY.RESERVEFORTERM", 1.25);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityTreatyRater::rateBrokerage(const LiabilityTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_TREATY.BROKERAGE", 0.85);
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

double LiabilityTreatyRater::rateSurchargeByClass(const LiabilityTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_TREATY.SURCHARGEBYCLASS", 1.25);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityTreatyRater::rateExcessForTerm(const LiabilityTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_TREATY.EXCESSFORTERM", 1.10);
    if (in.quantity > 25000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
