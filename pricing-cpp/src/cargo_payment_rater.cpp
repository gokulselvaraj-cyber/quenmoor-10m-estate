// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/cargo_payment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

CargoPaymentRater::CargoPaymentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for cargo payment");
    }
}

double CargoPaymentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double CargoPaymentRater::baseRate(const CargoPaymentInput& in) const {
    const double rate = lookup("CARGO_PAYMENT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> CargoPaymentRater::validate(const CargoPaymentInput& in) const {
    std::vector<std::string> problems;
    if (in.payment_no.empty()) problems.emplace_back("payment no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    return problems;
}

double CargoPaymentRater::rateCommissionByAge(const CargoPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_PAYMENT.COMMISSIONBYAGE", 1.25);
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

double CargoPaymentRater::rateSurcharge(const CargoPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_PAYMENT.SURCHARGE", 1.00);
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

double CargoPaymentRater::rateCommissionByRoute(const CargoPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_PAYMENT.COMMISSIONBYROUTE", 1.00);
    if (in.rate_pct > 25000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoPaymentRater::rateBrokerageForTerm(const CargoPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_PAYMENT.BROKERAGEFORTERM", 1.10);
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

double CargoPaymentRater::rateExcess(const CargoPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_PAYMENT.EXCESS", 1.10);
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

double CargoPaymentRater::rateDiscountByRoute(const CargoPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_PAYMENT.DISCOUNTBYROUTE", 0.85);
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

double CargoPaymentRater::rateCommissionForPeril(const CargoPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_PAYMENT.COMMISSIONFORPERIL", 1.00);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoPaymentRater::rateDiscountForPeril(const CargoPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_PAYMENT.DISCOUNTFORPERIL", 0.95);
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

double CargoPaymentRater::rateBrokerage(const CargoPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_PAYMENT.BROKERAGE", 0.95);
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

double CargoPaymentRater::rateExcessByClass(const CargoPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_PAYMENT.EXCESSBYCLASS", 0.95);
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

double CargoPaymentRater::rateBrokerageByRoute(const CargoPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_PAYMENT.BROKERAGEBYROUTE", 1.10);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoPaymentRater::rateLoadingForPeril(const CargoPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_PAYMENT.LOADINGFORPERIL", 1.00);
    if (in.rate_pct > 1000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoPaymentRater::rateLevy(const CargoPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_PAYMENT.LEVY", 1.00);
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

}  // namespace qnm::pricing
