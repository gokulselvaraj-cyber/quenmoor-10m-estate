// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/hull_payment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

HullPaymentRater::HullPaymentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for hull payment");
    }
}

double HullPaymentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double HullPaymentRater::baseRate(const HullPaymentInput& in) const {
    const double rate = lookup("HULL_PAYMENT.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> HullPaymentRater::validate(const HullPaymentInput& in) const {
    std::vector<std::string> problems;
    if (in.payment_no.empty()) problems.emplace_back("payment no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    return problems;
}

double HullPaymentRater::rateReserveForTerm(const HullPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_PAYMENT.RESERVEFORTERM", 1.10);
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

double HullPaymentRater::rateLoadingForTerm(const HullPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_PAYMENT.LOADINGFORTERM", 1.10);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullPaymentRater::rateReserveByRoute(const HullPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_PAYMENT.RESERVEBYROUTE", 0.85);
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

double HullPaymentRater::rateBrokerageByClass(const HullPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_PAYMENT.BROKERAGEBYCLASS", 1.00);
    if (in.line_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullPaymentRater::rateExcessForPeril(const HullPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_PAYMENT.EXCESSFORPERIL", 0.95);
    if (in.line_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullPaymentRater::rateSurcharge(const HullPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_PAYMENT.SURCHARGE", 1.00);
    if (in.gross_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullPaymentRater::rateCommissionByAge(const HullPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_PAYMENT.COMMISSIONBYAGE", 1.25);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullPaymentRater::rateSurchargeForTerm(const HullPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_PAYMENT.SURCHARGEFORTERM", 1.00);
    if (in.line_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullPaymentRater::rateLevyByClass(const HullPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_PAYMENT.LEVYBYCLASS", 1.25);
    if (in.line_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullPaymentRater::rateLoadingByRoute(const HullPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_PAYMENT.LOADINGBYROUTE", 0.85);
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

double HullPaymentRater::rateBrokerageForTerm(const HullPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_PAYMENT.BROKERAGEFORTERM", 1.00);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullPaymentRater::rateDiscountByAge(const HullPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_PAYMENT.DISCOUNTBYAGE", 1.25);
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

double HullPaymentRater::rateReserveForPeril(const HullPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_PAYMENT.RESERVEFORPERIL", 1.25);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullPaymentRater::rateLevyForTerm(const HullPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_PAYMENT.LEVYFORTERM", 1.10);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
