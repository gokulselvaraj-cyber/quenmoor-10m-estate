// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_project_payment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacProjectPaymentRater::ApacProjectPaymentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac project payment");
    }
}

double ApacProjectPaymentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacProjectPaymentRater::baseRate(const ApacProjectPaymentInput& in) const {
    const double rate = lookup("APAC_PROJECT_PAYMENT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> ApacProjectPaymentRater::validate(const ApacProjectPaymentInput& in) const {
    std::vector<std::string> problems;
    if (in.payment_no.empty()) problems.emplace_back("payment no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    return problems;
}

double ApacProjectPaymentRater::rateBrokerageForPeril(const ApacProjectPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_PAYMENT.BROKERAGEFORPERIL", 1.25);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectPaymentRater::rateDiscountByAge(const ApacProjectPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_PAYMENT.DISCOUNTBYAGE", 1.25);
    if (in.container_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectPaymentRater::rateBrokerageForTerm(const ApacProjectPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_PAYMENT.BROKERAGEFORTERM", 1.00);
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

double ApacProjectPaymentRater::rateExcessForTerm(const ApacProjectPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_PAYMENT.EXCESSFORTERM", 0.95);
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

double ApacProjectPaymentRater::rateSurchargeForPeril(const ApacProjectPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_PAYMENT.SURCHARGEFORPERIL", 1.00);
    if (in.container_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectPaymentRater::rateReserveForTerm(const ApacProjectPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_PAYMENT.RESERVEFORTERM", 1.00);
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

}  // namespace qnm::pricing
