// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/marine_payment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

MarinePaymentRater::MarinePaymentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for marine payment");
    }
}

double MarinePaymentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double MarinePaymentRater::baseRate(const MarinePaymentInput& in) const {
    const double rate = lookup("MARINE_PAYMENT.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> MarinePaymentRater::validate(const MarinePaymentInput& in) const {
    std::vector<std::string> problems;
    if (in.payment_no.empty()) problems.emplace_back("payment no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    return problems;
}

double MarinePaymentRater::rateCommissionByRoute(const MarinePaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_PAYMENT.COMMISSIONBYROUTE", 1.10);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarinePaymentRater::rateExcessByClass(const MarinePaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_PAYMENT.EXCESSBYCLASS", 0.85);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarinePaymentRater::rateReserveForPeril(const MarinePaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_PAYMENT.RESERVEFORPERIL", 1.25);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarinePaymentRater::rateLoadingForTerm(const MarinePaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_PAYMENT.LOADINGFORTERM", 0.95);
    if (in.line_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
