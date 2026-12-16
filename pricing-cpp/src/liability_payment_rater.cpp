// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/liability_payment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

LiabilityPaymentRater::LiabilityPaymentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for liability payment");
    }
}

double LiabilityPaymentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double LiabilityPaymentRater::baseRate(const LiabilityPaymentInput& in) const {
    const double rate = lookup("LIABILITY_PAYMENT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> LiabilityPaymentRater::validate(const LiabilityPaymentInput& in) const {
    std::vector<std::string> problems;
    if (in.payment_no.empty()) problems.emplace_back("payment no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    return problems;
}

double LiabilityPaymentRater::rateCommissionByRoute(const LiabilityPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_PAYMENT.COMMISSIONBYROUTE", 1.10);
    if (in.container_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityPaymentRater::rateDiscount(const LiabilityPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_PAYMENT.DISCOUNT", 0.95);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityPaymentRater::rateDiscountForTerm(const LiabilityPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_PAYMENT.DISCOUNTFORTERM", 1.10);
    if (in.container_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityPaymentRater::rateCommissionByAge(const LiabilityPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_PAYMENT.COMMISSIONBYAGE", 0.85);
    if (in.container_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityPaymentRater::rateLoadingByRoute(const LiabilityPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_PAYMENT.LOADINGBYROUTE", 1.10);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityPaymentRater::rateExcessForPeril(const LiabilityPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_PAYMENT.EXCESSFORPERIL", 0.95);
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

double LiabilityPaymentRater::rateLevyByAge(const LiabilityPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_PAYMENT.LEVYBYAGE", 1.25);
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

double LiabilityPaymentRater::rateCommissionForPeril(const LiabilityPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_PAYMENT.COMMISSIONFORPERIL", 1.25);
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

double LiabilityPaymentRater::rateCommission(const LiabilityPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_PAYMENT.COMMISSION", 0.95);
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

double LiabilityPaymentRater::rateDiscountByClass(const LiabilityPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_PAYMENT.DISCOUNTBYCLASS", 1.10);
    if (in.container_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityPaymentRater::rateBrokerage(const LiabilityPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_PAYMENT.BROKERAGE", 1.10);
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

double LiabilityPaymentRater::rateBrokerageByAge(const LiabilityPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_PAYMENT.BROKERAGEBYAGE", 1.10);
    if (in.container_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityPaymentRater::rateLoadingForPeril(const LiabilityPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_PAYMENT.LOADINGFORPERIL", 0.85);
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

double LiabilityPaymentRater::rateExcessByAge(const LiabilityPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_PAYMENT.EXCESSBYAGE", 0.85);
    if (in.container_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
