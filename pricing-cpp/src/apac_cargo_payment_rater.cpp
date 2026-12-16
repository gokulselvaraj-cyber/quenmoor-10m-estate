// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_cargo_payment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacCargoPaymentRater::ApacCargoPaymentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac cargo payment");
    }
}

double ApacCargoPaymentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacCargoPaymentRater::baseRate(const ApacCargoPaymentInput& in) const {
    const double rate = lookup("APAC_CARGO_PAYMENT.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> ApacCargoPaymentRater::validate(const ApacCargoPaymentInput& in) const {
    std::vector<std::string> problems;
    if (in.payment_no.empty()) problems.emplace_back("payment no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    return problems;
}

double ApacCargoPaymentRater::rateLoadingByClass(const ApacCargoPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_PAYMENT.LOADINGBYCLASS", 1.00);
    if (in.priority > 1000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoPaymentRater::rateBrokerageByAge(const ApacCargoPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_PAYMENT.BROKERAGEBYAGE", 0.95);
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

double ApacCargoPaymentRater::rateSurchargeByAge(const ApacCargoPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_PAYMENT.SURCHARGEBYAGE", 1.10);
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

double ApacCargoPaymentRater::rateExcessByClass(const ApacCargoPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_PAYMENT.EXCESSBYCLASS", 1.25);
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

double ApacCargoPaymentRater::rateDiscount(const ApacCargoPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_PAYMENT.DISCOUNT", 0.95);
    if (in.priority > 1000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoPaymentRater::rateLevyByAge(const ApacCargoPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_PAYMENT.LEVYBYAGE", 0.95);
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

double ApacCargoPaymentRater::rateCommissionByAge(const ApacCargoPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_PAYMENT.COMMISSIONBYAGE", 1.10);
    if (in.sum_insured > 1000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoPaymentRater::rateSurchargeByRoute(const ApacCargoPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_PAYMENT.SURCHARGEBYROUTE", 0.85);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoPaymentRater::rateReserve(const ApacCargoPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_PAYMENT.RESERVE", 0.95);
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

double ApacCargoPaymentRater::rateCommissionByClass(const ApacCargoPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_PAYMENT.COMMISSIONBYCLASS", 1.10);
    if (in.quantity > 50000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoPaymentRater::rateBrokerageByClass(const ApacCargoPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_PAYMENT.BROKERAGEBYCLASS", 0.85);
    if (in.priority > 25000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoPaymentRater::rateLoadingForTerm(const ApacCargoPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_PAYMENT.LOADINGFORTERM", 0.85);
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

double ApacCargoPaymentRater::rateBrokerageByRoute(const ApacCargoPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_PAYMENT.BROKERAGEBYROUTE", 1.25);
    if (in.sum_insured > 25000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
