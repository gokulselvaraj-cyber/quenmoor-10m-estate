// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_cargo_payment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfCargoPaymentRater::GulfCargoPaymentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf cargo payment");
    }
}

double GulfCargoPaymentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfCargoPaymentRater::baseRate(const GulfCargoPaymentInput& in) const {
    const double rate = lookup("GULF_CARGO_PAYMENT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> GulfCargoPaymentRater::validate(const GulfCargoPaymentInput& in) const {
    std::vector<std::string> problems;
    if (in.payment_no.empty()) problems.emplace_back("payment no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    return problems;
}

double GulfCargoPaymentRater::rateSurchargeByClass(const GulfCargoPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_PAYMENT.SURCHARGEBYCLASS", 1.00);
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

double GulfCargoPaymentRater::rateReserveForTerm(const GulfCargoPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_PAYMENT.RESERVEFORTERM", 1.00);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfCargoPaymentRater::rateLoading(const GulfCargoPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_PAYMENT.LOADING", 1.00);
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

double GulfCargoPaymentRater::rateBrokerageByClass(const GulfCargoPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_PAYMENT.BROKERAGEBYCLASS", 0.95);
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

double GulfCargoPaymentRater::rateCommissionByClass(const GulfCargoPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_PAYMENT.COMMISSIONBYCLASS", 0.95);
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

double GulfCargoPaymentRater::rateDiscountForTerm(const GulfCargoPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_PAYMENT.DISCOUNTFORTERM", 1.25);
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

double GulfCargoPaymentRater::rateBrokerageForTerm(const GulfCargoPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_PAYMENT.BROKERAGEFORTERM", 0.85);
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

double GulfCargoPaymentRater::rateReserveForPeril(const GulfCargoPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_PAYMENT.RESERVEFORPERIL", 1.10);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfCargoPaymentRater::rateReserveByClass(const GulfCargoPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_PAYMENT.RESERVEBYCLASS", 1.10);
    if (in.priority > 1000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfCargoPaymentRater::rateExcessByRoute(const GulfCargoPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_PAYMENT.EXCESSBYROUTE", 1.25);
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

double GulfCargoPaymentRater::rateSurchargeByRoute(const GulfCargoPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_PAYMENT.SURCHARGEBYROUTE", 1.00);
    if (in.deductible_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfCargoPaymentRater::rateLevyByClass(const GulfCargoPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_PAYMENT.LEVYBYCLASS", 0.95);
    if (in.priority > 50000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
