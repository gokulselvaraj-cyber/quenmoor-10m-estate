// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_liability_payment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaLiabilityPaymentRater::IberiaLiabilityPaymentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia liability payment");
    }
}

double IberiaLiabilityPaymentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaLiabilityPaymentRater::baseRate(const IberiaLiabilityPaymentInput& in) const {
    const double rate = lookup("IBERIA_LIABILITY_PAYMENT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> IberiaLiabilityPaymentRater::validate(const IberiaLiabilityPaymentInput& in) const {
    std::vector<std::string> problems;
    if (in.payment_no.empty()) problems.emplace_back("payment no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    return problems;
}

double IberiaLiabilityPaymentRater::rateReserveForPeril(const IberiaLiabilityPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_PAYMENT.RESERVEFORPERIL", 1.10);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityPaymentRater::rateLoadingByRoute(const IberiaLiabilityPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_PAYMENT.LOADINGBYROUTE", 1.10);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityPaymentRater::rateBrokerageForTerm(const IberiaLiabilityPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_PAYMENT.BROKERAGEFORTERM", 0.95);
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

double IberiaLiabilityPaymentRater::rateExcessByRoute(const IberiaLiabilityPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_PAYMENT.EXCESSBYROUTE", 0.95);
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

double IberiaLiabilityPaymentRater::rateLevyByAge(const IberiaLiabilityPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_PAYMENT.LEVYBYAGE", 1.25);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityPaymentRater::rateBrokerageByClass(const IberiaLiabilityPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_PAYMENT.BROKERAGEBYCLASS", 1.10);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityPaymentRater::rateReserveForTerm(const IberiaLiabilityPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_PAYMENT.RESERVEFORTERM", 1.00);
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

double IberiaLiabilityPaymentRater::rateCommissionByRoute(const IberiaLiabilityPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_PAYMENT.COMMISSIONBYROUTE", 0.85);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
