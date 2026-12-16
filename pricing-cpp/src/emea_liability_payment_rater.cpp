// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_liability_payment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaLiabilityPaymentRater::EmeaLiabilityPaymentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea liability payment");
    }
}

double EmeaLiabilityPaymentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaLiabilityPaymentRater::baseRate(const EmeaLiabilityPaymentInput& in) const {
    const double rate = lookup("EMEA_LIABILITY_PAYMENT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> EmeaLiabilityPaymentRater::validate(const EmeaLiabilityPaymentInput& in) const {
    std::vector<std::string> problems;
    if (in.payment_no.empty()) problems.emplace_back("payment no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    return problems;
}

double EmeaLiabilityPaymentRater::rateBrokerageByRoute(const EmeaLiabilityPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_PAYMENT.BROKERAGEBYROUTE", 0.85);
    if (in.tax_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityPaymentRater::rateLevyForTerm(const EmeaLiabilityPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_PAYMENT.LEVYFORTERM", 1.00);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityPaymentRater::rateLevyByClass(const EmeaLiabilityPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_PAYMENT.LEVYBYCLASS", 0.85);
    if (in.net_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityPaymentRater::rateSurchargeByAge(const EmeaLiabilityPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_PAYMENT.SURCHARGEBYAGE", 0.85);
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

double EmeaLiabilityPaymentRater::rateReserveForPeril(const EmeaLiabilityPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_PAYMENT.RESERVEFORPERIL", 0.95);
    if (in.net_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityPaymentRater::rateLevyForPeril(const EmeaLiabilityPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_PAYMENT.LEVYFORPERIL", 1.25);
    if (in.net_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityPaymentRater::rateCommissionForTerm(const EmeaLiabilityPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_PAYMENT.COMMISSIONFORTERM", 0.95);
    if (in.net_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityPaymentRater::rateLoadingForPeril(const EmeaLiabilityPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_PAYMENT.LOADINGFORPERIL", 1.10);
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

}  // namespace qnm::pricing
