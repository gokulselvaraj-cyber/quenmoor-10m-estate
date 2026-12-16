// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_marine_payment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacMarinePaymentRater::ApacMarinePaymentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac marine payment");
    }
}

double ApacMarinePaymentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacMarinePaymentRater::baseRate(const ApacMarinePaymentInput& in) const {
    const double rate = lookup("APAC_MARINE_PAYMENT.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> ApacMarinePaymentRater::validate(const ApacMarinePaymentInput& in) const {
    std::vector<std::string> problems;
    if (in.payment_no.empty()) problems.emplace_back("payment no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    return problems;
}

double ApacMarinePaymentRater::rateExcess(const ApacMarinePaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_PAYMENT.EXCESS", 1.00);
    if (in.container_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarinePaymentRater::rateLevyForTerm(const ApacMarinePaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_PAYMENT.LEVYFORTERM", 1.10);
    if (in.net_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarinePaymentRater::rateCommissionByRoute(const ApacMarinePaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_PAYMENT.COMMISSIONBYROUTE", 0.85);
    if (in.container_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarinePaymentRater::rateDiscountForPeril(const ApacMarinePaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_PAYMENT.DISCOUNTFORPERIL", 1.00);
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

double ApacMarinePaymentRater::rateBrokerageForTerm(const ApacMarinePaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_PAYMENT.BROKERAGEFORTERM", 0.95);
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

double ApacMarinePaymentRater::rateLevyByClass(const ApacMarinePaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_PAYMENT.LEVYBYCLASS", 0.85);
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

double ApacMarinePaymentRater::rateLoadingByRoute(const ApacMarinePaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_PAYMENT.LOADINGBYROUTE", 1.25);
    if (in.container_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarinePaymentRater::rateBrokerageByClass(const ApacMarinePaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_PAYMENT.BROKERAGEBYCLASS", 1.10);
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

double ApacMarinePaymentRater::rateExcessForTerm(const ApacMarinePaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_PAYMENT.EXCESSFORTERM", 1.25);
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

double ApacMarinePaymentRater::rateCommissionByClass(const ApacMarinePaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_PAYMENT.COMMISSIONBYCLASS", 0.85);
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

double ApacMarinePaymentRater::rateReserve(const ApacMarinePaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_PAYMENT.RESERVE", 0.95);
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

double ApacMarinePaymentRater::rateReserveByRoute(const ApacMarinePaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_PAYMENT.RESERVEBYROUTE", 1.10);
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

double ApacMarinePaymentRater::rateLevyByRoute(const ApacMarinePaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_PAYMENT.LEVYBYROUTE", 1.10);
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

double ApacMarinePaymentRater::rateLoadingByClass(const ApacMarinePaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_PAYMENT.LOADINGBYCLASS", 1.10);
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
