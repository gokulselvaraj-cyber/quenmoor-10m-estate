// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_fleet_payment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacFleetPaymentRater::ApacFleetPaymentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac fleet payment");
    }
}

double ApacFleetPaymentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacFleetPaymentRater::baseRate(const ApacFleetPaymentInput& in) const {
    const double rate = lookup("APAC_FLEET_PAYMENT.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> ApacFleetPaymentRater::validate(const ApacFleetPaymentInput& in) const {
    std::vector<std::string> problems;
    if (in.payment_no.empty()) problems.emplace_back("payment no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    return problems;
}

double ApacFleetPaymentRater::rateReserveForTerm(const ApacFleetPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_PAYMENT.RESERVEFORTERM", 1.00);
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

double ApacFleetPaymentRater::rateLevyForPeril(const ApacFleetPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_PAYMENT.LEVYFORPERIL", 1.10);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetPaymentRater::rateDiscountByRoute(const ApacFleetPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_PAYMENT.DISCOUNTBYROUTE", 0.95);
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

double ApacFleetPaymentRater::rateLoadingByClass(const ApacFleetPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_PAYMENT.LOADINGBYCLASS", 1.10);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetPaymentRater::rateDiscountForPeril(const ApacFleetPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_PAYMENT.DISCOUNTFORPERIL", 1.10);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetPaymentRater::rateLoadingByRoute(const ApacFleetPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_PAYMENT.LOADINGBYROUTE", 1.10);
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

double ApacFleetPaymentRater::rateCommissionByRoute(const ApacFleetPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_PAYMENT.COMMISSIONBYROUTE", 0.85);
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

double ApacFleetPaymentRater::rateCommissionForPeril(const ApacFleetPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_PAYMENT.COMMISSIONFORPERIL", 1.25);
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

double ApacFleetPaymentRater::rateSurchargeByAge(const ApacFleetPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_PAYMENT.SURCHARGEBYAGE", 1.00);
    if (in.deductible_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetPaymentRater::rateDiscountByClass(const ApacFleetPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_PAYMENT.DISCOUNTBYCLASS", 0.85);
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

}  // namespace qnm::pricing
