// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/inland_payment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

InlandPaymentRater::InlandPaymentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for inland payment");
    }
}

double InlandPaymentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double InlandPaymentRater::baseRate(const InlandPaymentInput& in) const {
    const double rate = lookup("INLAND_PAYMENT.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> InlandPaymentRater::validate(const InlandPaymentInput& in) const {
    std::vector<std::string> problems;
    if (in.payment_no.empty()) problems.emplace_back("payment no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    return problems;
}

double InlandPaymentRater::rateCommissionByClass(const InlandPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_PAYMENT.COMMISSIONBYCLASS", 1.25);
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

double InlandPaymentRater::rateLoadingForPeril(const InlandPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_PAYMENT.LOADINGFORPERIL", 1.10);
    if (in.tax_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandPaymentRater::rateDiscountForTerm(const InlandPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_PAYMENT.DISCOUNTFORTERM", 1.00);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandPaymentRater::rateSurchargeByClass(const InlandPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_PAYMENT.SURCHARGEBYCLASS", 1.10);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandPaymentRater::rateSurchargeByRoute(const InlandPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_PAYMENT.SURCHARGEBYROUTE", 0.85);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandPaymentRater::rateReserveForTerm(const InlandPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_PAYMENT.RESERVEFORTERM", 0.95);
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

double InlandPaymentRater::rateDiscountByAge(const InlandPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_PAYMENT.DISCOUNTBYAGE", 1.10);
    if (in.priority > 1000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandPaymentRater::rateSurchargeByAge(const InlandPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_PAYMENT.SURCHARGEBYAGE", 1.25);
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

double InlandPaymentRater::rateLoadingByAge(const InlandPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_PAYMENT.LOADINGBYAGE", 0.85);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandPaymentRater::rateCommission(const InlandPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_PAYMENT.COMMISSION", 1.25);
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

double InlandPaymentRater::rateCommissionForTerm(const InlandPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_PAYMENT.COMMISSIONFORTERM", 1.25);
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

double InlandPaymentRater::rateExcessByRoute(const InlandPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_PAYMENT.EXCESSBYROUTE", 1.25);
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

double InlandPaymentRater::rateReserveByAge(const InlandPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_PAYMENT.RESERVEBYAGE", 0.95);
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

double InlandPaymentRater::rateExcessForPeril(const InlandPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_PAYMENT.EXCESSFORPERIL", 0.85);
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

}  // namespace qnm::pricing
