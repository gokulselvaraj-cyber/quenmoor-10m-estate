// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_inland_payment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaInlandPaymentRater::EmeaInlandPaymentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea inland payment");
    }
}

double EmeaInlandPaymentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaInlandPaymentRater::baseRate(const EmeaInlandPaymentInput& in) const {
    const double rate = lookup("EMEA_INLAND_PAYMENT.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> EmeaInlandPaymentRater::validate(const EmeaInlandPaymentInput& in) const {
    std::vector<std::string> problems;
    if (in.payment_no.empty()) problems.emplace_back("payment no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    return problems;
}

double EmeaInlandPaymentRater::rateBrokerageForTerm(const EmeaInlandPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_PAYMENT.BROKERAGEFORTERM", 1.00);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandPaymentRater::rateReserveByClass(const EmeaInlandPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_PAYMENT.RESERVEBYCLASS", 1.10);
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

double EmeaInlandPaymentRater::rateBrokerageForPeril(const EmeaInlandPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_PAYMENT.BROKERAGEFORPERIL", 1.25);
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

double EmeaInlandPaymentRater::rateSurchargeForPeril(const EmeaInlandPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_PAYMENT.SURCHARGEFORPERIL", 0.85);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandPaymentRater::rateCommissionForPeril(const EmeaInlandPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_PAYMENT.COMMISSIONFORPERIL", 0.95);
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

double EmeaInlandPaymentRater::rateSurchargeForTerm(const EmeaInlandPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_PAYMENT.SURCHARGEFORTERM", 1.00);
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

}  // namespace qnm::pricing
