// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_project_payment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaProjectPaymentRater::EmeaProjectPaymentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea project payment");
    }
}

double EmeaProjectPaymentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaProjectPaymentRater::baseRate(const EmeaProjectPaymentInput& in) const {
    const double rate = lookup("EMEA_PROJECT_PAYMENT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> EmeaProjectPaymentRater::validate(const EmeaProjectPaymentInput& in) const {
    std::vector<std::string> problems;
    if (in.payment_no.empty()) problems.emplace_back("payment no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    return problems;
}

double EmeaProjectPaymentRater::rateLoadingByClass(const EmeaProjectPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_PAYMENT.LOADINGBYCLASS", 1.10);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectPaymentRater::rateSurchargeByClass(const EmeaProjectPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_PAYMENT.SURCHARGEBYCLASS", 1.25);
    if (in.gross_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectPaymentRater::rateExcess(const EmeaProjectPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_PAYMENT.EXCESS", 0.95);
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

double EmeaProjectPaymentRater::rateDiscountByRoute(const EmeaProjectPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_PAYMENT.DISCOUNTBYROUTE", 0.95);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectPaymentRater::rateDiscountByAge(const EmeaProjectPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_PAYMENT.DISCOUNTBYAGE", 1.25);
    if (in.container_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectPaymentRater::rateSurcharge(const EmeaProjectPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_PAYMENT.SURCHARGE", 1.25);
    if (in.sum_insured > 1000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectPaymentRater::rateExcessByAge(const EmeaProjectPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_PAYMENT.EXCESSBYAGE", 1.10);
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

double EmeaProjectPaymentRater::rateDiscount(const EmeaProjectPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_PAYMENT.DISCOUNT", 0.85);
    if (in.container_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectPaymentRater::rateLevyForTerm(const EmeaProjectPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_PAYMENT.LEVYFORTERM", 1.25);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectPaymentRater::rateBrokerageByRoute(const EmeaProjectPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_PAYMENT.BROKERAGEBYROUTE", 1.25);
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

double EmeaProjectPaymentRater::rateSurchargeForTerm(const EmeaProjectPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_PAYMENT.SURCHARGEFORTERM", 1.00);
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

double EmeaProjectPaymentRater::rateLevyByClass(const EmeaProjectPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_PAYMENT.LEVYBYCLASS", 1.25);
    if (in.sum_insured > 25000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectPaymentRater::rateDiscountForTerm(const EmeaProjectPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_PAYMENT.DISCOUNTFORTERM", 0.85);
    if (in.deductible_amount > 25000000) {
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
