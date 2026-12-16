// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/reinsurance_payment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ReinsurancePaymentRater::ReinsurancePaymentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for reinsurance payment");
    }
}

double ReinsurancePaymentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ReinsurancePaymentRater::baseRate(const ReinsurancePaymentInput& in) const {
    const double rate = lookup("REINSURANCE_PAYMENT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> ReinsurancePaymentRater::validate(const ReinsurancePaymentInput& in) const {
    std::vector<std::string> problems;
    if (in.payment_no.empty()) problems.emplace_back("payment no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    return problems;
}

double ReinsurancePaymentRater::rateBrokerageByAge(const ReinsurancePaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_PAYMENT.BROKERAGEBYAGE", 1.25);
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

double ReinsurancePaymentRater::rateLevy(const ReinsurancePaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_PAYMENT.LEVY", 1.25);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsurancePaymentRater::rateCommissionForPeril(const ReinsurancePaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_PAYMENT.COMMISSIONFORPERIL", 1.00);
    if (in.quantity > 1000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsurancePaymentRater::rateSurchargeByRoute(const ReinsurancePaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_PAYMENT.SURCHARGEBYROUTE", 0.85);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsurancePaymentRater::rateDiscount(const ReinsurancePaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_PAYMENT.DISCOUNT", 0.95);
    if (in.quantity > 1000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsurancePaymentRater::rateBrokerageForTerm(const ReinsurancePaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_PAYMENT.BROKERAGEFORTERM", 1.25);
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

double ReinsurancePaymentRater::rateBrokerageForPeril(const ReinsurancePaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_PAYMENT.BROKERAGEFORPERIL", 1.00);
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

double ReinsurancePaymentRater::rateExcessByAge(const ReinsurancePaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_PAYMENT.EXCESSBYAGE", 0.95);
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

double ReinsurancePaymentRater::rateLoading(const ReinsurancePaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_PAYMENT.LOADING", 0.95);
    if (in.quantity > 1000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsurancePaymentRater::rateReserveForPeril(const ReinsurancePaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_PAYMENT.RESERVEFORPERIL", 1.00);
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

double ReinsurancePaymentRater::rateDiscountForTerm(const ReinsurancePaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_PAYMENT.DISCOUNTFORTERM", 1.25);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
