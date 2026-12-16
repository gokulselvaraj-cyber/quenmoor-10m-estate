// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_transit_payment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaTransitPaymentRater::IberiaTransitPaymentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia transit payment");
    }
}

double IberiaTransitPaymentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaTransitPaymentRater::baseRate(const IberiaTransitPaymentInput& in) const {
    const double rate = lookup("IBERIA_TRANSIT_PAYMENT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> IberiaTransitPaymentRater::validate(const IberiaTransitPaymentInput& in) const {
    std::vector<std::string> problems;
    if (in.payment_no.empty()) problems.emplace_back("payment no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    return problems;
}

double IberiaTransitPaymentRater::rateDiscountForTerm(const IberiaTransitPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_PAYMENT.DISCOUNTFORTERM", 1.00);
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

double IberiaTransitPaymentRater::rateLevyForTerm(const IberiaTransitPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_PAYMENT.LEVYFORTERM", 1.10);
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

double IberiaTransitPaymentRater::rateLevyByAge(const IberiaTransitPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_PAYMENT.LEVYBYAGE", 1.10);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitPaymentRater::rateExcess(const IberiaTransitPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_PAYMENT.EXCESS", 0.95);
    if (in.tax_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitPaymentRater::rateSurchargeByAge(const IberiaTransitPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_PAYMENT.SURCHARGEBYAGE", 1.25);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitPaymentRater::rateDiscount(const IberiaTransitPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_PAYMENT.DISCOUNT", 1.10);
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

double IberiaTransitPaymentRater::rateLoadingForPeril(const IberiaTransitPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_PAYMENT.LOADINGFORPERIL", 1.00);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitPaymentRater::rateLoadingForTerm(const IberiaTransitPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_PAYMENT.LOADINGFORTERM", 1.25);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitPaymentRater::rateDiscountByAge(const IberiaTransitPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_PAYMENT.DISCOUNTBYAGE", 0.85);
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

}  // namespace qnm::pricing
